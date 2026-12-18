static unsigned enc;
#include "engine.inc"
#include <esp_freertos_hooks.h>
static volatile unsigned idle[2],load;
static bool id0(){idle[0]++;return false;}
static bool id1(){idle[1]++;return false;}
static unsigned startUs,firstUs,samples,late,waitUs,mode,checksum;
static bool sink(const int16_t* x,int n){
 unsigned now=micros();
 if(!samples)firstUs=now-startUs;
 checksum=checksum*31+x[n/2];
 if(mode){
 int lag=int(now-startUs-firstUs)-int(samples*1000ULL/24);
 if(lag>32000)late++;
 if(lag<0){delay((-lag)/1000);waitUs+=micros()-now;}
 }
 samples+=n;return true;
}
static void worker(void*){
 while(true){
 if(load){unsigned t=micros();while(micros()-t<2000)asm volatile("nop");delay(6);}
 else delay(10);
 }}
void setup(){
 Serial.begin(115200);delay(1800);
 esp_register_freertos_idle_hook_for_cpu(id0,0);
 esp_register_freertos_idle_hook_for_cpu(id1,1);
 xTaskCreatePinnedToCore(worker,"load",3072,nullptr,3,nullptr,1);
}
void loop(){
 if(Serial.read()!='g'){delay(10);return;}
 Serial.printf("INFO MHz=%u core=%d psram=%u heap=%u tick=%u\n",getCpuFrequencyMhz(),xPortGetCoreID(),ESP.getPsramSize(),ESP.getFreeHeap(),configTICK_RATE_HZ);
 delay(100);
 unsigned a=idle[0],b=idle[1],t=micros();delay(1500);
 Serial.printf("CAL %u %u %u\n",idle[0]-a,idle[1]-b,micros()-t);
 Serial.println("mode,rep,id,phones,samples,us,first,encode,frames,wait,idle0,idle1,late,free,minfree,stackfree,hash");
 for(mode=0;mode<3;mode++){
 load=mode==2;
 for(int r=0;r<(mode?1:4);r++)for(int i=0;i<7;i++){
 delay(60); auto e=koyori::example(i);
 samples=late=waitUs=ptime=checksum=0;
 a=idle[0];b=idle[1];startUs=micros();
 bool ok=koyori::render(e,sink);
 unsigned dt=micros()-startUs,u=idle[0]-a,v=idle[1]-b;
 if(!ok){load=0;Serial.println("ERROR");return;}
 Serial.printf("%u,%d,%d,%d,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u\n",mode,r,i,e.n,samples,dt,firstUs,enc,ptime,waitUs,u,v,late,ESP.getFreeHeap(),ESP.getMinFreeHeap(),uxTaskGetStackHighWaterMark(nullptr),checksum);
 }}
 load=0;Serial.println("DONE");
}
