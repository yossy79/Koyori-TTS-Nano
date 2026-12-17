#include "koyori.h"
#include "../../library/speaker.h"
#include "../../library/voice_notice.h"
static int takeNo=0;
static bool ready;
constexpr uint16_t bgColor=0x0884,mint=0x66fb,coral=0xfba9;
static void face(int pose){
 auto &d=M5.Display;
 d.fillRect(51,66,26,19,bgColor);
 if(pose)d.fillEllipse(64,74,pose==2?5:9,pose==1?4:8,coral);
 else d.drawArc(64,68,10,8,15,165,mint);
}
static void slate(){
 auto &d=M5.Display;
 d.fillScreen(bgColor);
 d.setTextColor(0xffff);d.setTextSize(2);d.setCursor(29,9);d.print("Koyori");
 for(int x:{38,90}){
  d.fillRoundRect(x-5,44,11,19,5,mint);
  d.fillRoundRect(x-7,68,14,4,2,coral);
 }
 face(0);
 d.setTextSize(1);d.setTextColor(mint);d.setCursor(31,96);
 if(!ready)d.print("AUDIO ERROR");
 #ifdef KOYORI_TONE
 else d.print("TEST TONE");
#else
 else if(takeNo)d.printf("NANO   /  %d",takeNo);
 else d.print("NANO / AUTO");
#endif
 #ifndef KOYORI_TONE
 d.setCursor(4,30);d.print("Tsukuyomi-chan  ?USB");
 #endif
 for(int i=0;i<8;i++)d.fillCircle(22+i*12,115,2,i==takeNo?mint:0x31c9);
}
static bool speak(int i){
 at=used=slot=under=0;
 bool ok=koyori::render(koyori::example(i),playBlock)&&flushAudio();
 unsigned start=millis();
 while(M5.Speaker.isPlaying(0)){
  if(millis()-start>3500)return false;
  delay(2);
 }
 face(0);
 Serial.printf("take=%d ok=%d samples=%d gaps=%d\n",i+1,ok,at,under);
 return ok;
}
void setup(){
 auto cfg=M5.config();cfg.fallback_board=m5::board_t::board_M5AtomS3R;
 cfg.external_speaker.atomic_spk=false;cfg.external_speaker.atomic_echo=true;cfg.internal_mic=false;
 M5.begin(cfg);Serial.begin(115200);M5.Display.setBrightness(100);
 #ifndef KOYORI_TONE
 Serial.println(voiceNotice);
 #endif
 ready=M5.Speaker.begin();M5.Speaker.setVolume(70);



 slate();
}
void loop(){
 delay(5);M5.update();
 if(M5.BtnA.wasHold()){takeNo=(takeNo+1)%8;slate();}
 int key=Serial.read();
 #ifndef KOYORI_TONE
 if(key=='?') Serial.println(voiceNotice);
 #endif
 if(key>='0'&&key<='7'){takeNo=key-'0';slate();}
 if(ready&&(M5.BtnA.wasClicked()||key=='p')){
  delay(650);
  int end=takeNo?takeNo:4;
  for(int i=takeNo?takeNo-1:0;i<end;i++){
   if(!speak(i)){ready=false;slate();break;}
   if(i+1<end)delay(330);
  }
 }
}
