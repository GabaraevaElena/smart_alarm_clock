#pragma once
#include <stdint.h>
#include <math.h>
#include <algorithm>

// Local alarm key is the scheduled Moscow minute, even across midnight.
inline int64_t targetForWindow(int64_t utc, int minute) {
  const int64_t local = utc + 10800;
  int64_t target = local / 86400 * 86400 + minute * 60;
  if (local >= target + 60) target += 86400;
  return local >= target - 1800 ? target / 60 : -1;
}

class Activity {
  float history[3][3]{}, baseline[3]{}, calibration[250]{};
  unsigned index=0, samples=0, active=0, mask=0, count=0;
  bool primed=false;
public:
  float amplitude=0, threshold=0.035f;
  bool calibrated=false;
  void clearVotes() { samples=active=mask=0; }
  void resetFilter() { primed=false; clearVotes(); }
  void recalibrate() { calibrated=false; count=0; resetFilter(); }
  bool update(const float axes[3], bool eligible) {
    if (!primed) {
      for (int i=0;i<3;i++) {
        baseline[i]=axes[i];
        for (auto &v:history[i]) v=axes[i];
      }
      primed=true;
    }
    float energy=0;
    for (int i=0;i<3;i++) {
      auto &h=history[i]; h[index]=axes[i];
      float median=h[0]+h[1]+h[2]-std::min(h[0],std::min(h[1],h[2]))-std::max(h[0],std::max(h[1],h[2]));
      float dynamic=median-baseline[i]; baseline[i]+=0.12f*dynamic;
      energy+=dynamic*dynamic;
    }
    index=(index+1)%3; amplitude=sqrtf(energy);
    if (!calibrated) {
      calibration[count++]=amplitude;
      if (count==250) {
        std::sort(calibration,calibration+250);
        threshold=std::max(0.035f,3.0f*calibration[224]);
        calibrated=true;
      }
      return false;
    }
    if (!eligible) { clearVotes(); return false; }
    if (amplitude>threshold) active++;
    if (++samples<25) return false;
    bool thisSecond=active>=6;
    mask=((mask<<1)|unsigned(thisSecond)) & 15;
    active=samples=0;
    return thisSecond && (mask & (mask-1))!=0;
  }
};
