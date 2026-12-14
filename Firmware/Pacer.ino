// LaTrax Rally, classic ESP32-WROOM-32. Arduino-ESP32 3.x.
// Install QTRSensors 4.x by Pololu. See Hardware.h before connecting anything.
#include <Arduino.h>
#include "PacePreview.h"
PacePreview preview;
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

constexpr int hallPin=21; // proposed GPIO, verify against final wiring
Wheel wheel;
portMUX_TYPE wheelLock=portMUX_INITIALIZER_UNLOCKED;
bool rolling=false;

void IRAM_ATTR hallEdge() {
  portENTER_CRITICAL_ISR(&wheelLock);
  wheel.pulse(micros());
  portEXIT_CRITICAL_ISR(&wheelLock);
}

Wheel readWheel() {
  portENTER_CRITICAL(&wheelLock);
  wheel.expire(micros());
  Wheel copy=wheel;
  portEXIT_CRITICAL(&wheelLock);
  return copy;
}

RollCheck rolls;
MotionWatch watch;
bool wheelCalibrated=false;
bool enteringDistance=false;
unsigned inputMeters=0;

void wheelCommand(char key) {
  if (armed || watch.enabled) { Serial.println("Disarm steering and turn m off first."); return; }
  if (key=='d') {
    if (rolling || rolls.first) { Serial.println("Cancel with r first."); return; }
    enteringDistance=true;
    inputMeters=0;
    Serial.println("Enter whole meters (5-400) and newline.");
    return;
  }
  if (key=='c') {
    if (!rolling) { Serial.println("Start a roll with b or u."); return; }
    Wheel trial=readWheel();
    if (trial.active) { Serial.println("Stop for half a second, then retry c."); return; }
    RollCheck pending=rolls;
    auto status=pending.submit(trial);
    portENTER_CRITICAL(&wheelLock);
    bool changed=wheel.count!=trial.count;
    if (!changed && status==RollCheck::ACCEPT) {
      wheel.configure(pending.result);
      wheel.reset();
    }
    portEXIT_CRITICAL(&wheelLock);
    if (changed) { Serial.println("Wheel moved. Retry c when stationary."); return; }
    rolls=pending;
    rolling=false;
    switch(status) {
      case RollCheck::INVALID: Serial.println("Invalid count or noisy pulses. Restart both rolls."); return;
      case RollCheck::REPEAT:
        Serial.printf("First %.3f mm. Repeat with %c then c.\n",rolls.first*1000,rolls.wear?'u':'b'); return;
      case RollCheck::MISMATCH: Serial.println("Rolls differ by over 1%. Restart both."); return;
      case RollCheck::TOO_LARGE: Serial.println("Over 2% drift. Inspect wheel and recalibrate with b."); return;
      case RollCheck::ACCEPT: break;
    }
    wheelCalibrated=true;
    bool saved=storageOK && settings.putFloat("wheel_m",rolls.result)==sizeof(float);
    Serial.printf("Wheel %.3f mm (%s)\n",rolls.result*1000,saved?"saved":"RAM only");
    return;
  }
  if (key!='r') {
    if (rolling) { Serial.println("Finish with c or cancel with r."); return; }
    if (key=='u' && !wheelCalibrated) { Serial.println("Calibrate with b first."); return; }
    if (rolls.first && rolls.wear!=(key=='u')) { Serial.println("Repeat same mode or cancel with r."); return; }
    rolls.wear=key=='u';
  } else rolls.first=0;
  portENTER_CRITICAL(&wheelLock);
  wheel.reset();
  portEXIT_CRITICAL(&wheelLock);
  rolling=key!='r';
  if (rolling) Serial.printf("Roll forward %u m, stop for 0.5 s, then c.\n",rolls.distance);
  else Serial.println("Trip reset. Pending rolls cleared.");
}

void toggleWatch() {
  preview.reset();
  if (rolling || rolls.first) { Serial.println("Complete or cancel rolls first."); return; }
  if (watch.enabled) { watch=MotionWatch{}; Serial.println("Motion watch off."); }
  else {
    Wheel w=readWheel();
    watch.begin(micros(),w);
    Serial.println("Motion expected. Use m to turn off.");
  }
}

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
  if (rolling || rolls.first) { Serial.println("Finish calibration or cancel with r."); return; }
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
  Serial.println("Steering armed. Check drive mode.");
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

#include "Drive.h"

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
  float savedWheel=storageOK ? settings.getFloat("wheel_m",0) : 0;
  if (Wheel::valid(savedWheel)) { wheel.configure(savedWheel); wheelCalibrated=true; }
  else Serial.println("Using provisional 104 mm circumference. Calibrate before use.");
  pinMode(hallPin,INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(hallPin),hallEdge,FALLING);
  Serial.println("d20+newline=20 m (default 10) b=calibrate u=wear c=end roll r=reset/cancel m=motion watch");
  calibrated = storageOK && settings.getBytesLength("surfaces") == sizeof(cal) &&
               settings.getBytes("surfaces", &cal, sizeof(cal)) == sizeof(cal) && validCal(cal);
  Serial.println("p=paint t=track a=arm/disarm x=center v=telemetry m=motion watch 1/2/3=60/80/100s preview");
  setupDrive();
  Serial.println(calibrated ? "Saved calibration loaded." : "Calibration required.");
}

void loop() {
  if (Serial.available()) {
    char key=Serial.read();
    if (drive.phase!=Cruise::OFF) { if(key=='x') idle(); }
    else if (enteringDistance) {
      if (key>='0' && key<='9') {
        if (inputMeters<=400) inputMeters=inputMeters*10+(key-'0');
      } else {
        enteringDistance=false;
        if ((key=='\r' || key=='\n') && rolls.setDistance(inputMeters))
          Serial.printf("Reference %u m.\n",rolls.distance);
        else Serial.println("Invalid distance. Previous reference retained.");
        if (key=='x') idle();
      }
    } else switch (key) {
      case '1': case '2': case '3':
        preview.lap=60+20*(key-'1');
        preview.reset();
        Serial.printf("Preview %u s/400 m. Check drive mode.\n",preview.lap);
        break;
      case 'm': toggleWatch(); break;
      case 'd': case 'u':
      case 'b': case 'c': case 'r': wheelCommand(key); break;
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
  uint32_t elapsed=now-lastFrame;
  lastFrame = now;
  Wheel trip=readWheel();
  bool previousFault=watch.fault;
  watch.check(micros(),trip);
  preview.update(trip,watch,wheelCalibrated,elapsed);
  if (!previousFault && watch.fault) Serial.println("Missing wheel pulses. Check motion and sensor. Check drive mode.");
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
      Serial.println("Edge lost. Release trigger. Reposition and re-arm.");
    }
  }
  driveFrame(trip,visible,now,elapsed);
  digitalWrite(lightPin, armed || (lost && (now/125)%2));
  if (telemetry && now-lastPrint >= 200) {
    lastPrint = now;
    Serial.printf("lap=%us target=%.3f m/s ",preview.lap,preview.target());
    if (preview.ready) Serial.printf("preview=%+.2f pp ",preview.correction);
    else Serial.print("preview=inactive ");
    Serial.printf("watch=%s rejected=%lu raw=%.3f m/s ",watch.fault?"FAULT":watch.enabled?"on":"off",
                  (unsigned long)trip.rejected,trip.rawSpeed());
    Serial.printf("pulses=%lu rpm=%.1f speed=%.3f m/s trip=%.3f m | ",
                  (unsigned long)trip.count,trip.rpm(),trip.speed(),trip.meters());
    for (uint16_t value : raw) Serial.printf("%u ", unsigned(value));
    Serial.printf("| edge=%d offset=%.2f servo=%d armed=%d\n", visible,pos,steering,armed);
  }
}
