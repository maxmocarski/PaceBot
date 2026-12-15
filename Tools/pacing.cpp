#include <cassert>
#include <initializer_list>
#include <cstring>
#include "Lap.h"
#include "PacePreview.h"
#include "Throttle.h"

int main() {
  assert(parseLap("53")==53 && parseLap("223")==223);
  for (auto s : {"52","224","80.5","80s","","-80","999999999999"})
    assert(!parseLap(s));

  Wheel wheel;
  uint32_t t=0xfffff000u;
  wheel.pulse(t);
  wheel.pulse(t+100);
  assert(wheel.rejected==1 && wheel.count==1);
  for(int i=0;i<4;i++) wheel.pulse(t+=5200);
  assert(fabsf(wheel.speed()-5.f)<.001f);
  MotionWatch watch;
  watch.begin(t,wheel);
  wheel.pulse(t+=5200);
  wheel.expire(t+100000);
  watch.check(t+100000,wheel);
  assert(watch.fault && wheel.stale);
  wheel.expire(t+500000);
  assert(!wheel.active && !wheel.speed());

  RollCheck rolls;
  wheel.reset();
  wheel.count=385;
  assert(rolls.submit(wheel)==RollCheck::REPEAT);
  wheel.count=384;
  assert(rolls.submit(wheel)==RollCheck::ACCEPT);
  assert(fabsf(rolls.result-.104f)<.001f);
  assert(rolls.submit(wheel)==RollCheck::REPEAT);
  wheel.count=350;
  assert(rolls.submit(wheel)==RollCheck::MISMATCH);

  for(int sign : {-1,1}) {
    Curve c;
    c.zero=1500;
    c.wheelM=.1f;
    assert(c.append(1500+sign*100,3));
    assert(c.append(1500+sign*200,7));
    assert(c.feed(5)==150 && c.feed(8)<0);
    int held=1500+sign*80;
    Cruise run;
    run.steadyPace=true;
    run.arm(5,0);
    run.tick(c,200,20,20,held,true,true,false,0,0);
    assert(run.phase==Cruise::RUN && fabsf(run.offset-4.f)<.00001f);
    auto checkStop=[&](int rx,bool line,bool fresh,unsigned now,unsigned count,const char *why){
      Cruise test=run;
      test.tick(c,200,now,20,rx,line,false,fresh,5,count);
      assert(test.phase==Cruise::OFF && test.offset==0 && !strcmp(test.reason,why));
    };
    checkStop(1500,true,true,40,1,"Trigger released");
    checkStop(0,true,true,40,1,"Receiver lost");
    checkStop(held,false,true,40,1,"Stripe or steering lost");
    checkStop(held,true,false,140,1,"Wheel signal lost");
    checkStop(held,true,true,600,5,"Browser lost");
    checkStop(held,true,true,40,16000,"400 m complete");
  }
}
