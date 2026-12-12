#pragma once
#include <stdint.h>
#include <math.h>

struct Wheel {
  static constexpr unsigned magnets=4;
  static constexpr float maxMps=10.f; // 22.4 mph, margin above 17 mph
  static constexpr uint32_t timeoutUs=500000, staleUs=100000;
  uint32_t count=0, last=0, rejected=0, gap[4]={}, minimumUs=2600;
  uint32_t sum=0, latest=0;
  unsigned slot=0, used=0;
  bool active=false, stale=false;
  float circumference=.104f;

  static bool valid(float m) { return m>=.08f && m<=.20f; }
  void configure(float m) {
    if (!valid(m)) return;
    circumference=m;
    minimumUs=uint32_t(m*1000000.f/(magnets*maxMps)+.5f);
  }
  void reset() {
    float saved=circumference;
    *this=Wheel{};
    configure(saved);
  }
  inline __attribute__((always_inline)) void clearSpeed() {
    sum=used=slot=latest=0;
  }
  // ISR path uses only bounded integer operations.
  inline __attribute__((always_inline)) void pulse(uint32_t now) {
    uint32_t dt=now-last;
    if (active && dt<minimumUs) { ++rejected; return; }
    if (!active || dt>=timeoutUs) clearSpeed();
    else {
      if (used==magnets) sum-=gap[slot]; else ++used;
      gap[slot]=latest=dt;
      sum+=dt;
      slot=(slot+1)&3;
    }
    last=now;
    active=true;
    stale=false;
    ++count;
  }
  void expire(uint32_t now) {
    if (!active) return;
    uint32_t age=now-last;
    stale=age>=staleUs;
    if (age>=timeoutUs) { active=false; clearSpeed(); }
  }
  float rpm() const { return sum ? 60000000.f*used/(magnets*sum) : 0; }
  float speed() const { return rpm()*circumference/60.f; }
  float rawSpeed() const { return latest ? circumference*250000.f/latest : 0; }
  float meters() const { return count*circumference/magnets; }
};

// Enable only when motion is expected. Loss is latched until explicitly cleared.
struct MotionWatch {
  bool enabled=false, fault=false;
  uint32_t start=0, baseline=0;
  void begin(uint32_t now,const Wheel &w) {
    enabled=true; fault=false; start=now; baseline=w.count;
  }
  void check(uint32_t now,const Wheel &w) {
    if (!enabled || fault) return;
    fault=w.count==baseline ? now-start>=1000000 : !w.active || w.stale;
  }
};

struct RollCheck {
  enum Result { INVALID, REPEAT, MISMATCH, TOO_LARGE, ACCEPT };
  unsigned distance=10;
  float first=0, result=0;
  bool wear=false;
  bool setDistance(unsigned d) {
    if (d<5 || d>400) return false;
    distance=d; first=0; return true;
  }
  Result submit(const Wheel &w) {
    float estimate=w.count ? float(distance)*Wheel::magnets/w.count : 0;
    if (!Wheel::valid(estimate) || w.rejected) { first=0; return INVALID; }
    if (!first) { first=estimate; return REPEAT; }
    float mean=(first+estimate)*.5f;
    float difference=fabsf(first-estimate);
    first=0;
    if (difference>mean*.01f) return MISMATCH;
    if (wear && fabsf(mean-w.circumference)>w.circumference*.02f) return TOO_LARGE;
    result=wear ? .75f*w.circumference+.25f*mean : mean;
    return ACCEPT;
  }
};
