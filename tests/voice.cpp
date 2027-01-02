#include "KoyoriVoice.h"
#include <algorithm>
#include <cassert>
#include <vector>
#include <cstdio>
#include <fstream>

static koyori::Voice voice;
static std::vector<int16_t> audio;
static bool push(const int16_t* p, int n) {
  assert(n > 0 && n <= 256);
  audio.insert(audio.end(),p,p+n);
  return true;
}
static bool cancel(const int16_t*, int) {
  assert(!voice.prepare("hello"));
  return false;
}
int main(int argc,char** argv) {
  std::ofstream save;
  if(argc==2) save.open(argv[1],std::ios::binary);
  const char pause[14400]={};
  assert(!voice.play(push));
  for(auto greeting:{"こんにちは","こんにちは。","コンニチワ"}){
    assert(voice.prepare(greeting) && voice.accent()=="コンニチワ↓");
  }
  assert(voice.prepare("{こんにちは:1}") && voice.accent()=="コ↓ンニチワ");
  assert(voice.prepare("こんにちは、オンセーゴーセーのデモです。"));
  assert(voice.phoneCount()==33);
  assert(!voice.play(cancel));
  assert(voice.play(push));
  auto first=audio;
  audio.clear();
  assert(voice.play(push) && audio==first);

  // Phone lengths. 0 keeps the model's own length, and speed leaves the rest alone.
  std::vector<int> frames(voice.phoneCount());
  koyori::Controls timed;
  timed.frames=frames.data();
  timed.frameCount=int(frames.size());
  audio.clear();
  assert(voice.play(push,timed) && audio==first);
  std::fill(frames.begin(),frames.end(),3);
  for(float speed:{1.f,4.f}){
    timed.speed=speed;
    audio.clear();
    assert(voice.play(push,timed) && audio.size()==frames.size()*3*128);
  }
  std::fill(frames.begin(),frames.end(),0);
  size_t sizes[2][2];
  for(int fast=0;fast<2;fast++)for(int i=0;i<2;i++){
    timed.speed=fast?4:1;
    frames.back()=i?koyori::maxFrames:1;
    audio.clear();
    assert(voice.play(push,timed));
    sizes[fast][i]=audio.size();
  }
  for(auto& s:sizes) assert(s[1]-s[0]==(koyori::maxFrames-1)*128u);
  assert(sizes[1][0]*3<sizes[0][0]);
  for(int wrong:{0,timed.frameCount-1,timed.frameCount+1}){
    koyori::Controls bad=timed;
    bad.frameCount=wrong;
    assert(!voice.play(push,bad));
  }
  for(int invalid:{-1,koyori::maxFrames+1}){
    frames[0]=invalid;
    assert(!voice.play(push,timed));
  }
  assert(!voice.prepare("今日は") && voice.phoneCount()==0);
  assert(!voice.play(push));
  std::string limit;
  for(int i=0;i<31;i++)limit+="か";
  assert(voice.prepare(limit) && voice.phoneCount()==64);
  audio.clear();
  assert(voice.play(push) && !audio.empty());
  assert(!voice.prepare(limit+"か") && voice.phoneCount()==0);
  assert(!voice.prepare(std::string(1025,'x')));
  assert(!voice.prepare("{あめ:3}"));
  std::vector<int16_t> previous;
  for(auto s:{"こんにちは、オンセーゴーセーのデモです。","ESP32は3.3Vです。","Hello World!","{あめが:1}ふる。","{あめが:2}ふる。"}) {
    audio.clear();
    assert(voice.say(s,push) && !audio.empty() && audio!=previous);
    assert(voice.error().empty());
    previous=audio;
    std::printf("%s %d %zu\n",s,voice.phoneCount(),audio.size());
    if (save.is_open()) { save.write((const char*)audio.data(), audio.size()*2); save.write(pause,sizeof pause); }
  }
}
