#pragma once
#include <cstdarg>
#include <cassert>
#include <cstdio>
#include <string>
unsigned millis(){static unsigned x;return ++x;}
unsigned micros(){return millis()*1000;}
void delay(int){}
namespace m5{enum board_t{board_M5AtomS3R};}
struct {
 std::string rx,tx;
 int available(){return !rx.empty();}
 int read(){int c=(unsigned char)rx.front();rx.erase(0,1);return c;}
 void printf(const char* fmt,...){char b[2048];va_list a;va_start(a,fmt);vsnprintf(b,sizeof b,fmt,a);va_end(a);tx+=b;}
 void println(const char* s){tx+=std::string(s)+"\n";}
 void setRxBufferSize(int){}
 void begin(int){}
} Serial;
struct {unsigned getFreeHeap(){return 0;}unsigned getFreePsram(){return 0;}} ESP;
struct {
 struct Config {int fallback_board; struct {bool atomic_spk,atomic_echo;}external_speaker; bool internal_mic;};
 Config config(){return {};}
 void begin(Config){}
 void update(){}
 struct {bool wasClicked(){return false;}} BtnA;
 struct {void setCursor(int,int){}void fillScreen(int){}void setTextSize(int){}void printf(const char*,...){} }Display;
 struct {
  int samples=0;
  bool fail=false;
  bool begin(){return true;}
  void setVolume(int){}
  int isPlaying(int){return 0;}
  bool playRaw(int16_t*,int n,int rate,bool stereo,int,int){
   assert(n<=4096&&rate==24000&&!stereo);
   if(fail)return false;
   samples+=n;return true;
  }
 }Speaker;
}M5;
