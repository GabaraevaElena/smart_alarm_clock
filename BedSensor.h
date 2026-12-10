#pragma once
#include <Wire.h>
#include "Activity.h"

class BedSensor {
  uint8_t address=0;
  uint32_t lastProbe=0,lastRead=0;
  bool probed=false;
  bool read(uint8_t reg,uint8_t* out,uint8_t n) {
    Wire.beginTransmission(address); Wire.write(reg);
    if (Wire.endTransmission(false)!=0 || Wire.requestFrom(address,n)!=n) return false;
    for(int i=0;i<n;++i) out[i]=Wire.read();
    return true;
  }
  bool write(uint8_t reg,uint8_t value) {
    Wire.beginTransmission(address); Wire.write(reg); Wire.write(value);
    return Wire.endTransmission()==0;
  }
  bool probe() {
    for (uint8_t candidate : {0x53,0x1D}) {
      address=candidate;
      uint8_t id;
      if (read(0,&id,1) && id==0xE5 && write(0x2D,0) && write(0x31,0x08) &&
          write(0x2C,0x09) && write(0x2D,0x08)) return true; // 50 Hz sensor, sample at 25 Hz
    }
    return false;
  }
public:
  Activity filter;
  bool online=false;
  bool poll(uint32_t now,bool eligible,bool vibration) {
    if (!online) {
      if (probed && now-lastProbe<3000) return false;
      lastProbe=now; probed=true; online=probe();
      filter.recalibrate(); lastRead=now; return false;
    }
    if(now-lastRead<40) return false;
    if(now-lastRead>140) filter.resetFilter();
    lastRead=now;
    uint8_t raw[6];
    if(!read(0x32,raw,6)) { online=false; filter.recalibrate(); return false; }
    if(vibration) { filter.resetFilter(); return false; }
    float axes[3];
    for(int i=0;i<3;i++) {
      int16_t sample=(int16_t)(raw[i*2] | (uint16_t(raw[i*2+1])<<8));
      axes[i]=sample*0.0039f;
    }
    return filter.update(axes,eligible);
  }
};
