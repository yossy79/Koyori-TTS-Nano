#include <Arduino.h>
#include <M5Unified.h>
#include <KoyoriNano.h>
#include <KoyoriNanoM5.h>
static KoyoriNano voice;
static unsigned samples,first,last,queued;
static bool sink(const int16_t*,int n){
 if(!samples)first=micros();
 samples+=n;
 last=micros();
 return true;
}
struct Timed : KoyoriNanoM5 {
 bool write(const int16_t* p,size_t n) override {
  sink(p,n);
  bool ok=KoyoriNanoM5::write(p,n);
  if(samples==1024)queued=micros();
  return ok;
 }
};
static Timed speaker;
static bool ready;
void setup(){ready=speaker.begin();Serial.begin(115200);}
void loop(){
 delay(2);
 if(!Serial.available())return;
 int mode=Serial.read();
 if(mode=='?'){Serial.printf("READY %d %u %u\n",ready,getCpuFrequencyMhz(),ESP.getPsramSize());return;}
 if(mode!='B'&&mode!='S')return;
 const char* inputs[]={"コヨリです。","おはようございます。","これは、ほんです。","おげんきですか？","ESP32は3.3Vです。","こんにちは、オンセーゴーセーのデモです。","{あめが:1}ふる。","{あめが:2}ふる。"};
 if(mode=='S')voice.begin(speaker);else voice.begin(sink);
 for(int r=0;r<(mode=='S'?1:4);r++)for(int i=0;i<8;i++){
  samples=first=last=queued=0;
  unsigned t=micros();
  bool ok=voice.say(inputs[i]);
  unsigned elapsed=micros()-t;
  if(!ok){Serial.printf("FAIL %s\n",voice.error());return;}
  Serial.printf("%c %d %d %u %u %u %u %u %u\n",mode,r,i,samples,first-t,last-t,elapsed,queued?queued-t:0,ESP.getMinFreeHeap());
  delay(mode=='S'?230:20);
 }
 Serial.println("END");
}
