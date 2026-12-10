#pragma once
#include <stdint.h>
#include <stdlib.h>

// Счётчик командных шагов. Он НЕ измеряет реальный угол и пропуски шагов.
class SunriseMotion {
public:
 enum class State { Idle, Rising, Holding, Returning, Jogging, Fault };
 State state=State::Idle;
 bool referenced=false;
 int position=0, travel=100;
 uint32_t riseSeconds=60, holdSeconds=60, returnSeconds=30;
 int maxRate=400;
 uint8_t maxLight=180;

 bool moving() const {return state==State::Rising || state==State::Returning || state==State::Jogging;}
 bool busy() const {return moving() || state==State::Holding;}
 bool ready() const {return referenced && state==State::Idle && position==0;}
 bool alarmActive() const {return state==State::Rising || state==State::Holding;}
 bool canConfigure() const {return !busy() && (!referenced || position==0);}
 bool configure(int count,uint32_t rise,uint32_t hold,uint32_t back,uint8_t light) {
   if(!canConfigure() || count<1 || rise<1 || back<1 || maxRate<1) return false;
   if(2.0*count/rise>maxRate) return false;
   travel=count;riseSeconds=rise;holdSeconds=hold;returnSeconds=back;maxLight=light;return true;
 }
 bool setZero() {if(busy())return false;position=0;referenced=true;state=State::Idle;return true;}
 void stop() {if(state!=State::Fault)state=State::Idle;litReturn=false;}
 void forgetZero() {stop();referenced=false;}
 bool start(uint64_t now) {
   if(!ready())return false;
   litReturn=false;leg(State::Rising,travel,now,(uint64_t)riseSeconds*1000000);return true;
 }
 bool returnToZero(uint64_t now) {
   if(!referenced || state!=State::Idle)return false;
   litReturn=false;
   if(position!=0)leg(State::Returning,0,now,(uint64_t)returnSeconds*1000000);
   return true;
 }
 bool jog(int delta,uint64_t now) {
   if(busy() || state==State::Fault || delta==0 || abs(delta)>100)return false;
   int next=position+delta;
   if(referenced && (next<0 || next>travel))return false;
   // При неизвестном нуле — только короткие команды под наблюдением пользователя.
   if(next < -100000 || next > 100000)return false;
   litReturn=false;leg(State::Jogging,next,now,500000);return true;
 }
 double progress() const {
   if(!referenced || travel<1)return 0;
   double x=(double)position/travel;return x<0?0:x>1?1:x;
 }
 uint8_t light() const {
   if(state==State::Holding)return maxLight;
   if(state==State::Rising || (state==State::Returning && litReturn)) {
     return (uint8_t)(maxLight*lightFraction*lightFraction+0.5);
   }
   return 0;
 }
 // Возвращает -1, 0 или +1: максимум один шаг, без ускоренного «догоняния».
 int tick(uint64_t now) {
   if(state==State::Holding) {
     if(now-holdStart >= (uint64_t)holdSeconds*1000000) {
       litReturn=true;leg(State::Returning,0,now,(uint64_t)returnSeconds*1000000);
     }
     return 0;
   }
   if(!moving())return 0;
   uint64_t elapsed=now-started;
   if(elapsed>duration*3+5000000ULL) {
     state=State::Fault;referenced=false;litReturn=false;return 0;
   }
   double t=elapsed>=duration?1.0:(double)elapsed/duration;
   double eased=t<0.5?2*t*t:1-2*(1-t)*(1-t);
   // Свет меняется непрерывно по времени, даже в режиме полного шага мотора.
   lightFraction=(origin+(target-origin)*eased)/travel;
   if(lightFraction<0)lightFraction=0;
   if(lightFraction>1)lightFraction=1;
   int wanted=t>=1.0?distance:(int)(distance*eased);
   if(abs(position-origin)>=wanted || now-lastPulse<1000000ULL/(uint64_t)maxRate)return 0;
   int direction=target>position?1:-1;position+=direction;lastPulse=now;
   if(position==target) {
     if(state==State::Rising){state=State::Holding;holdStart=now;}
     else {state=State::Idle;litReturn=false;}
   }
   return direction;
 }
private:
 int origin=0,target=0,distance=0;
 uint64_t started=0,duration=1,lastPulse=0,holdStart=0;
 bool litReturn=false;
 double lightFraction=0;
 void leg(State next,int end,uint64_t now,uint64_t requested) {
   origin=position;target=end;distance=abs(end-position);started=lastPulse=now;
   lightFraction=progress();
   uint64_t minimum=(uint64_t)distance*2000000ULL/(uint64_t)maxRate;
   duration=requested>minimum?requested:minimum;
   if(duration==0)duration=1;
   state=distance==0?State::Idle:next;
 }
};

inline int64_t moscowAlarmKey(int64_t utc,int minuteOfDay) {
 if(utc<1704067200LL || utc>=4102444800LL || minuteOfDay<0 || minuteOfDay>=1440)return -1;
 int64_t local=utc+10800;
 return (local%86400)/60==minuteOfDay?(local/86400)*1440+minuteOfDay:-1;
}
