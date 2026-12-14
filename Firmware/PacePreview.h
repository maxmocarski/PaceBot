#pragma once
#include "Wheel_calc.h"

// Diagnostic only. Signed percentage points relative to an unknown base throttle.
// Illustrative gains, not calibrated for an ESC.
struct PacePreview {
  unsigned lap=80;
  float integral=0, correction=0;
  bool ready=false;
  float target() const { return 400.f/lap; }
  void reset() { integral=correction=0; ready=false; }
  void update(const Wheel &w,const MotionWatch &watch,bool calibrated,uint32_t ms) {
    if (!calibrated || !watch.enabled || watch.fault || !w.active || w.stale ||
        w.used<Wheel::magnets || w.count-watch.baseline<5 || !ms || ms>100) {
      reset();
      return;
    }
    ready=true;
    float error=target()-w.speed();
    float p=6.f*error;
    float next=integral+2.f*error*(ms*.001f);
    if (!((p+next>20 && error>0) || (p+next< -20 && error<0)))
      integral=fmaxf(-20.f,fminf(20.f,next));
    correction=fmaxf(-20.f,fminf(20.f,p+integral));
  }
};
