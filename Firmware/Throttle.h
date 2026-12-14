#pragma once
#include <stdint.h>
#include <math.h>
#include "Hardware.h"

struct Curve {
  int zero=0, count=0;
  int pulse[10]={};
  float speed[10]={};
  float wheelM=0;
  int sign() const {return pulse[0]>zero?1:-1;}
  bool valid() const {
    if(zero<1300 || zero>1700 || count<0 || count>10 ||
       !(wheelM>=.08f && wheelM<=.2f)) return false;
    for(int i=0;i<count;++i){
      if(pulse[i]<900 || pulse[i]>2100 || !(speed[i]>=.3f && speed[i]<=8.f) ||
         sign()*(pulse[i]-(i?pulse[i-1]:zero))<(i?8:30) ||
         (i && speed[i]-speed[i-1]<.1f)) return false;
    }
    return true;
  }
  bool append(int us,float v){
    if(count<0 || count>=10) return false;
    Curve next=*this;
    next.pulse[count]=us; next.speed[count]=v; ++next.count;
    if(!next.valid()) return false;
    *this=next; return true;
  }
  // Positive distance from neutral, independent of receiver direction.
  float feed(float v) const {
    if(!valid() || count<2 || v<speed[0]) return -1;
    for(int i=1;i<count;i++) if(v<=speed[i]){
      float f=(v-speed[i-1])/(speed[i]-speed[i-1]);
      return sign()*(pulse[i-1]-zero+f*(pulse[i]-pulse[i-1]));
    }
    return -1;
  }
};

struct Sample {
  int n=0, low=0, high=0, total=0;
  float lo=0, hi=0, sum=0;
  void add(int us,float v){
    if(!us || !isfinite(v)){n=0;return;}
    if(!n || n>=100 || us<high-16 || us>low+16 ||
        v<hi-.18f || v>lo+.18f){
      low=high=us;lo=hi=v;n=total=0;sum=0;
    }
    low=us<low?us:low; high=us>high?us:high;
    lo=fminf(lo,v); hi=fmaxf(hi,v); total+=us;sum+=v;++n;
    // Keep a stable reading available while conditions remain steady.
    if(n==100){total/=2;sum/=2;n=50;}
  }
  int width()const{return n?(total+n/2)/n:0;}
  float mean()const{return n?sum/n:0;}
};

struct Cruise {
  enum Phase {OFF,WAIT,RUN} phase=OFF;
  bool steadyPace=false;
  float target=0, offset=0, integral=0, distance=0;
  uint32_t start=0, base=0, lastBeat=0;
  const char *reason="Idle";
  void stop(const char *msg){phase=OFF; offset=integral=0; reason=msg;}
  void arm(float v,uint32_t now){
    target=v; distance=offset=integral=0; phase=WAIT;
    start=lastBeat=now; reason="Waiting for radio trigger";
  }
  void tick(const Curve &c,int cap,uint32_t now,uint32_t dt,int rx,bool line,
            bool stationary,bool fresh,float v,uint32_t pulses){
    if(phase==OFF)return;
    if(!line)return stop("Stripe or steering lost");
    if(!dt || dt>60)return stop("Control loop delayed");
    if(now-lastBeat>=600)return stop("Browser lost");
    if(!rx)return stop("Receiver lost");
    int held=(rx-c.zero)*c.sign();
    if(phase==WAIT){
      if(now-start>=10000 || !stationary)return stop("Start expired or car moved");
      if(held< -25)return stop("Reverse input");
      if(held<65)return;
      phase=RUN; start=now; base=pulses;reason="Pacing";
    }
    if(held<45)return stop("Trigger released");
    if(now-start>=240000)return stop("Time limit");
    distance=(pulses-base)*c.wheelM/4.f;
    if(distance>=400)return stop("400 m complete");
    if((!fresh && pulses!=base) || (now-start>=1000 && pulses-base<5))return stop("Wheel signal lost");
    if(v>target*1.25f+.15f)return stop("Overspeed");
    float ff=c.feed(target);
    if(ff<0 || ff>cap)return stop("Outside calibration");
    float reference=target;
    // Set one steady cruising speed. Budget for ramp-up once, without chasing splits.
    if(steadyPace){
      // Synthetic launch allowance plus half the ramp time, pending hardware measurements.
      float lagSeconds=.22f+(ff+30.f)/400.f;
      float lapSeconds=400.f/target;
      // Reserve up to 0.4 s when less than 15% speed headroom remains.
      float headroom=c.speed[c.count-1]/target-1.f;
      lagSeconds+=.4f*fminf(1.f,fmaxf(0.f,(.15f-headroom)/.05f));
      float ratio=fminf(1.025f,lapSeconds/(lapSeconds-lagSeconds));
      reference=fminf(c.speed[c.count-1],target*ratio);
      ff=c.feed(reference);
      if(ff<0 || ff>cap)return stop("Outside calibration");
    }
    float cmd=ff, seconds=dt*.001f;
    if(pulses-base>=5){
      float error=reference-v;
      float p=(steadyPace?40.f:12.f)*error;
      float next=fmaxf(-25,fminf(25,integral+(steadyPace?110.f:4.f)*error*seconds));
      if((error<0 || ff+p+next<=fminf(cap,offset+200*seconds)) &&
         (error>0 || ff+p+next>=0)) integral=next;
      cmd=ff+p+integral;
    }
    offset=fmaxf(0,fminf(offset+200*seconds,fminf(cap,cmd)));
  }
};
