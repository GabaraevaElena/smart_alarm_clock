#pragma once
#include <Arduino.h>
#include <esp_arduino_version.h>
struct Note {uint16_t hz,ms;};
constexpr unsigned NOTE_LIMIT=240;
struct Song { uint16_t count=0; Note notes[NOTE_LIMIT]{}; };
const Note birds[]={{1420,55},{1700,55},{2000,60},{2270,85},{0,120},{1900,60},{2200,55},{2500,70},{0,500}};
const Note bell[]={{1300,220},{0,130},{1300,220},{0,600}};
class Player {
  const Note* notes=nullptr;
  unsigned size=0,index=0;
  uint32_t started=0,limit=0,next=0;
  bool repeat=false;
  void toneHz(unsigned hz) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcWriteTone(BUZZ_PIN,hz);
#else
    ledcWriteTone(6,hz);
#endif
  }
public:
  bool ready=false;
  void begin() {
    pinMode(BUZZ_PIN,OUTPUT); digitalWrite(BUZZ_PIN,LOW);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ready=ledcAttachChannel(BUZZ_PIN,1300,10,6);
#else
    ready=ledcSetup(6,1300,10)>0;
    if(ready) ledcAttachPin(BUZZ_PIN,6);
#endif
    stop();
  }
  bool playing() const { return notes!=nullptr; }
  void stop() { if(ready) toneHz(0); notes=nullptr; }
  void start(const Note* data,unsigned n,bool loop,uint32_t now) {
    stop(); if(!ready || !n) return;
    notes=data; size=n; index=0; repeat=loop; started=next=now; limit=loop?120000:60000;
    tick(now);
  }
  void tick(uint32_t now) {
    if(!notes) return;
    if(now-started>=limit) {stop();return;}
    if((int32_t)(now-next)<0) return;
    if(index==size) {if(!repeat){stop();return;}index=0;}
    const Note note=notes[index++];toneHz(note.hz);next=now+note.ms;
  }
};
// On the wire: Hz,duration_ms pairs separated by spaces or newlines.
inline bool parseSong(const char* p, Song& song) {
  song.count=0; uint32_t total=0; bool audible=false;
  auto number=[&](unsigned& value) {
    value=0; if(*p<'0'||*p>'9') return false;
    while(*p>='0'&&*p<='9'){value=value*10+(*p++-'0'); if(value>9999)return false;}
    return true;
  };
  while(*p) {
    while(*p==' '||*p=='\t'||*p=='\n'||*p=='\r') ++p;
    if(!*p)break;
    unsigned hz,ms;
    if(song.count>=NOTE_LIMIT || !number(hz)||*p++!=','||!number(ms))return false;
    if((*p && *p!=' ' && *p!='\n' && *p!='\r' && *p!='\t') ||
       (hz!=0 && (hz<150 || hz>4500)) || ms<30 || ms>5000)return false;
    if((total+=ms)>60000)return false;
    song.notes[song.count++]={(uint16_t)hz,(uint16_t)ms}; audible|=hz!=0;
  }
  return audible;
}

struct SoundSettings {
  uint8_t mode=0;
  Song song;
  bool valid() const {
    if(mode>2 || song.count>NOTE_LIMIT)return false;
    bool audible=false;
    uint32_t total=0;
    for(unsigned i=0;i<song.count;i++){
      const Note n=song.notes[i];
      if(n.ms<30 || n.ms>5000 || (n.hz && (n.hz<150 || n.hz>4500)))return false;
      total+=n.ms; audible|=n.hz!=0;
    }
    return total<=60000 && (mode!=2 || audible);
  }
};
