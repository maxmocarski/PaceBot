#pragma once
#include "Throttle.h"
#include "TrackWeb.h"
#include <esp_random.h>
Curve curve;
Sample sample;
Cruise drive;
bool webOK=false, escOK=false;
unsigned generation=1;
portMUX_TYPE rxLock=portMUX_INITIALIZER_UNLOCKED;
volatile uint32_t rise=0, received=0, period=0;
volatile int widthUs=0;
void IRAM_ATTR receiverEdge(){
  portENTER_CRITICAL_ISR(&rxLock);
  uint32_t t=micros();
  if(digitalRead(receiverPin)){period=t-rise;rise=t;}
  else {
    uint32_t w=t-rise;
    widthUs=(period>=15000 && period<=25000 && w>=900 && w<=2100)?int(w):0;
    received=t;
  }
  portEXIT_CRITICAL_ISR(&rxLock);
}
int receiver(){
  portENTER_CRITICAL(&rxLock);
  if(micros()-received>=65000)widthUs=0;
  int value=widthUs;
  portEXIT_CRITICAL(&rxLock);
  return value;
}
bool outputPulse(int us){
  return escOK && ledcWrite(escPin,(us*65535UL+10000)/20000);
}
void newSession(){generation=(esp_random()&0x3fffffff)+1;}
void setupDrive(){
  newSession();
  pinMode(receiverPin,INPUT);
  attachInterrupt(digitalPinToInterrupt(receiverPin),receiverEdge,CHANGE);
  if(enableDrive){
    escOK=ledcAttach(escPin,50,16);
    if(!outputPulse(neutralUs))escOK=false;
  }
  if(storageOK && settings.getBytesLength("curve")==sizeof curve)
    settings.getBytes("curve",&curve,sizeof curve);
  if(!curve.valid() || curve.wheelM!=wheel.circumference)curve=Curve{};
  webOK=startWeb(settings,storageOK);
  if(!webOK)Serial.println("Web startup failed. Drive locked.");
}
void saveCurve(Curve candidate){
  if(!storageOK || settings.putBytes("curve",&candidate,sizeof candidate)!=sizeof candidate){
    drive.reason="Save failed";return;
  }
  curve=candidate;sample.n=0;drive.reason="Calibration saved";
}
void driveFrame(const Wheel &w,bool visible,uint32_t now,uint32_t dt){
  if(!webOK)return;
  int rx=receiver();
  bool fresh=w.active && !w.stale;
  float speed=fresh?w.speed():0;
  bool stableWheel=wheelCalibrated && !rolling && !rolls.first;
  if(!stableWheel || dt>50 || (w.active && (!fresh || w.used<4)))sample.n=0;
  else sample.add(rx,speed);
  if(curve.wheelM!=w.circumference)curve=Curve{};
  bool wasActive=drive.phase!=Cruise::OFF;
  Request r{};
  for(int i=0;i<8 && xQueueReceive(commands,&r,0);i++){
    if(r.op=='x'){drive.stop("Stopped");idle();newSession();break;}
    if(r.id!=generation || int32_t(now-r.at)>350)continue;
    if(r.op=='h'){
      if(drive.phase!=Cruise::OFF && now-drive.lastBeat<600)drive.lastBeat=now;
      continue;
    }
    if(drive.phase!=Cruise::OFF)continue;
    if(r.op=='a'){
      float v=r.lap>=53 && r.lap<=223?400.f/r.lap:0;
      if(!enableDrive || !escOK || !stableWheel || !armed || !visible || watch.fault ||
         w.active || sample.n<40 || !rx || abs(rx-neutralUs)>20 ||
         curve.zero!=neutralUs || curve.sign()!=directionSign || curve.feed(v)<0 ||
         abs(curve.pulse[curve.count-1]-neutralUs)>spanUs){
        drive.reason="Check drive setup, steering, neutral and curve";continue;
      }
      drive.steadyPace=true;
      drive.arm(v,now);continue;
    }
    if(enableDrive || !stableWheel){drive.reason="Use monitor mode and calibrate wheel first";continue;}
    if(r.op=='z' && !w.active && sample.n>=40 && !curve.count){
      Curve next;next.zero=sample.width();next.wheelM=w.circumference;
      if(next.valid())saveCurve(next);else drive.reason="Invalid neutral";
    }else if(r.op=='p' && fresh && sample.n>=40){
      Curve next=curve;
      if(next.append(sample.width(),sample.mean()))saveCurve(next);
      else drive.reason="Increase forward pulse offset and speed";
    }else if(r.op=='c' && !w.active)saveCurve(Curve{});
    else drive.reason="Check neutral, motion and steady reading";
  }
  int cap=curve.valid() && curve.count?abs(curve.pulse[curve.count-1]-curve.zero):0;
  drive.tick(curve,cap,now,dt,rx,visible && armed && !watch.fault && stableWheel,!w.active,fresh,speed,w.count);
  if(enableDrive && escOK && !outputPulse(neutralUs+directionSign*lroundf(drive.offset))){
    drive.stop("PWM failure");outputPulse(neutralUs);ledcDetach(escPin);escOK=false;
  }
  if(wasActive && drive.phase==Cruise::OFF){idle();newSession();}
  static uint32_t sent=0;
  if(now-sent<100)return;
  sent=now;
  char points[240]={};int n=0;
  for(int i=0;i<curve.count;++i)n+=snprintf(points+n,sizeof(points)-n,"%s[%d,%.3f]",i?",":"",curve.pulse[i],curve.speed[i]);
  Status s{};
  snprintf(s.data,sizeof s.data,R"({"id":%u,"mode":%d,"phase":%d,"why":"%s","rx":%d,"v":%.3f,"dist":%.2f,"wheel":%d,"line":%d,"armed":%d,"steady":%d,"zero":%d,"out":%d,"points":[%s]})",
    generation,enableDrive?1:0,int(drive.phase),drive.reason,rx,speed,drive.distance,int(stableWheel),int(visible),int(armed),
    int(sample.n>=40),curve.zero,escOK?int(neutralUs+directionSign*lroundf(drive.offset)):0,points);
  xQueueOverwrite(reports,&s);
}
