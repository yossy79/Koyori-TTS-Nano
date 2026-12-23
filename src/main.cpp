#include <M5Unified.h>
#include "KoyoriVoice.h"
static koyori::Voice voice;
static int16_t *pcm;
static unsigned used,first;
static bool sink(const int16_t* p,int n){
 if(!used) first=micros();
 if(used+n>144000)return false;
 memcpy(pcm+used,p,2*n);used+=n;
 return true;
}
static bool ready;
void setup(){
 auto cfg=M5.config();cfg.fallback_board=m5::board_t::board_M5AtomS3R;
 cfg.external_speaker.atomic_spk=false;cfg.external_speaker.atomic_echo=true;cfg.internal_mic=false;
 M5.begin(cfg);Serial.begin(115200);Serial.setTimeout(500);
 ready=M5.Speaker.begin();M5.Speaker.setVolume(60);
 pcm=(int16_t*)ps_malloc(288000);
 M5.Display.setBrightness(65);M5.Display.setTextSize(2);
 M5.Display.println("G2P Nano");
}
void loop(){
 delay(2);
 if(!Serial.available())return;
 String text=Serial.readStringUntil('\n');text.trim();
 if(!text.length())return;
 if(text=="?"){Serial.printf("READY %d %d %u\n",ready,pcm!=nullptr,ESP.getFreeHeap());return;}
 if(text=="PCM"){Serial.write((const uint8_t*)pcm,used*2);return;}
 used=0;
 unsigned t=micros();
 if(!pcm||!voice.prepare(text.c_str())){Serial.printf("ERR %s\n",voice.error().c_str());return;}
 unsigned g=micros();
 if(!voice.play(sink)){Serial.println("ERR render");return;}
 unsigned dt=micros()-t;
 Serial.printf("RESULT %u %u %u %u %u %u %s\n",used,g-t,first-t,dt,ESP.getMinFreeHeap(),uxTaskGetStackHighWaterMark(nullptr),voice.phones().c_str());
 M5.Display.fillScreen(0);M5.Display.setCursor(0,0);M5.Display.printf("G2P Nano\n%.2fx\n",used*1e6/24000/dt);
 bool ok=M5.Speaker.playRaw(pcm,used,24000,false,1,0);
 delay(20);while(M5.Speaker.isPlaying(0))delay(2);
 Serial.printf("DONE %d\n",ok);
}
