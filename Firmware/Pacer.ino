// LaTrax Rally, classic ESP32-WROOM-32. Arduino-ESP32 3.x.
// Install QTRSensors 4.x by Pololu. ESC stays on stock radio channel 2.
#include <Arduino.h>
#include <Preferences.h>
#include <QTRSensors.h>
#include <algorithm>
#include <cmath>

constexpr int N = 7;
const uint8_t sensorPins[N] = {13, 14, 25, 26, 27, 32, 33}; // left to right, looking forward
constexpr int servoPin = 18, lightPin = 23, bootPin = 0;
constexpr int centerUs = 1500, limitUs = 180;
constexpr int rightSign = 1; // change to -1 if a right-hand edge shift steers left
constexpr unsigned frameMs = 20, graceMs = 80;
constexpr int timeoutUs = 2500, minContrastUs = 100;
constexpr float gainUs = 58; // pulse width change per sensor pitch (4 mm)


struct Calibration { uint16_t paint[N]; uint16_t track[N]; };
bool validCal(const Calibration &c);
Calibration cal{}, draft{};
QTRSensors sensors;
Preferences settings;
uint16_t raw[N];
bool calibrated = false, havePaint = false, haveTrack = false, telemetry = false;
bool pwmOK = false, storageOK = false, armed = false, lost = false;
unsigned long lastGood = 0, lastFrame = 0, lastPrint = 0;
int steering = centerUs;

bool validCal(const Calibration &c) {
  for (int i = 0; i < N; ++i)
    if (c.track[i] > timeoutUs || c.paint[i] > timeoutUs ||
        int(c.track[i]) - int(c.paint[i]) < minContrastUs) return false;
  return true;
}

void steer(int pulse) {
  steering = constrain(pulse, centerUs-limitUs, centerUs+limitUs);
  if (pwmOK) ledcWrite(servoPin, (steering * 65535UL + 10000) / 20000);
}

void idle() {
  armed = false;
  lost = false;
  steer(centerUs);
}

// Return the physical coordinate of a single paint/track boundary, in sensor pitches.
// Reject uniform surfaces and multiple strong transitions (junctions/noise).
bool edge(float &position) {
  if (!calibrated) return false;
  float white[N];
  for (int i = 0; i < N; ++i)
    white[i] = constrain((float(cal.track[i])-raw[i]) /
                         (int(cal.track[i])-int(cal.paint[i])), 0.0f, 1.0f);
  if (fabsf(white[0]-white[N-1]) < 0.60f) return false;
  int crossings = 0;
  for (int i = 0; i < N-1; ++i) {
    if ((white[i] >= 0.5f) == (white[i+1] >= 0.5f)) continue;
    position = i - 3.0f + (0.5f-white[i]) / (white[i+1]-white[i]);
    ++crossings;
  }
  return crossings == 1;
}

void capture(bool paint) {
  idle();
  uint16_t samples[N][31], frame[N];
  for (int j = 0; j < 31; ++j) {
    sensors.read(frame);
    for (int i = 0; i < N; ++i) samples[i][j] = frame[i];
    delay(4);
  }
  for (int i = 0; i < N; ++i) {
    std::sort(samples[i], samples[i]+31);
    (paint ? draft.paint : draft.track)[i] = samples[i][15];
  }
  if (paint) havePaint = true; else haveTrack = true;
  if (!(havePaint && haveTrack)) {
    Serial.println("Captured one surface. Capture the other before arming.");
    return;
  }
  if (!validCal(draft)) {
    Serial.println("Insufficient contrast. Check height/light/wiring and recapture.");
    return;
  }
  cal = draft;
  calibrated = true;
  havePaint = haveTrack = false;
  bool saved = storageOK && settings.putBytes("surfaces", &cal, sizeof(cal)) == sizeof(cal);
  Serial.println(saved ? "Calibration saved." : "Calibration valid for this boot only.");
}

void toggleArm() {
  if (armed) { idle(); return; }
  sensors.read(raw);
  float pos;
  if (!pwmOK || havePaint || haveTrack || !edge(pos)) {
    Serial.println("Cannot arm. Check calibration, stripe edge, and PWM.");
    return;
  }
  lost = false;
  armed = true;
  lastGood = millis();
  Serial.println("Steering armed. Radio controls throttle.");
}

void pollButton() {
  static bool previous = HIGH, stable = HIGH;
  static unsigned long changed = 0;
  bool now = digitalRead(bootPin);
  if (now != previous) { previous = now; changed = millis(); }
  if (now != stable && millis()-changed >= 40) {
    stable = now;
    if (stable == LOW) toggleArm();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(bootPin, INPUT_PULLUP);
  pinMode(lightPin, OUTPUT);
  digitalWrite(lightPin, LOW);
  sensors.setTypeRC();
  sensors.setSensorPins(sensorPins, N);
  sensors.setTimeout(timeoutUs);
  pwmOK = ledcAttach(servoPin, 50, 16);
  steer(centerUs);
  storageOK = settings.begin("rallypacer", false);
  calibrated = storageOK && settings.getBytesLength("surfaces") == sizeof(cal) &&
               settings.getBytes("surfaces", &cal, sizeof(cal)) == sizeof(cal) && validCal(cal);
  Serial.println("p=paint t=track a=arm/disarm x=center v=telemetry");
  Serial.println(calibrated ? "Saved calibration loaded." : "Calibration required.");
}

void loop() {
  if (Serial.available()) {
    switch (Serial.read()) {
      case 'p': capture(true); break;
      case 't': capture(false); break;
      case 'a': toggleArm(); break;
      case 'x': idle(); break;
      case 'v': telemetry = !telemetry; break;
    }
  }
  pollButton();
  unsigned long now = millis();
  if (now-lastFrame < frameMs) { delay(1); return; }
  lastFrame = now;
  sensors.read(raw);
  float pos = 0;
  bool visible = edge(pos);
  if (armed) {
    if (visible) {
      lastGood = now;
      steer(centerUs + rightSign * lroundf(gainUs * pos));
    } else if (now-lastGood >= graceMs) {
      idle();
      lost = true;
      Serial.println("Edge lost. Brake on the radio. Reposition and re-arm.");
    }
  }
  digitalWrite(lightPin, armed || (lost && (now/125)%2));
  if (telemetry && now-lastPrint >= 200) {
    lastPrint = now;
    for (uint16_t value : raw) Serial.printf("%u ", unsigned(value));
    Serial.printf("| edge=%d offset=%.2f servo=%d armed=%d\n", visible,pos,steering,armed);
  }
}
