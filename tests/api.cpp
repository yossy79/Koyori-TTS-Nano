#include "KoyoriNano.h"
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <vector>
static std::vector<int16_t> pcm;
static bool capture(const int16_t* x,int n){
  assert(n==128);
  pcm.insert(pcm.end(),x,x+n);
  return true;
}
struct Output : KoyoriOutput {
  std::atomic<bool> entered{false}, release{false};
  int drained=0, discarded=0;
  bool fail=false;
  bool write(const int16_t*,size_t) override {
    entered=true;
    while(!release) std::this_thread::yield();
    return !fail;
  }
  bool finish(const std::atomic<bool>& stop) override {
    if(stop) ++discarded; else ++drained;
    return !stop;
  }
};
int main(){
  Output out;
  KoyoriNano v,second;
  assert(!v.say("テスト"));
  assert(v.begin(capture) && !v.play());
  assert(!v.setSpeed(0) && !v.setSpeed(4.1f) && !v.setPitch(NAN) && !v.setVolume(101));
  assert(v.prepare("こんにちは、こよりです。"));
  assert(std::string(v.accent())=="コンニチワ↓、コヨリデス↓");
  assert(v.play());
  auto normal=pcm;
  pcm.clear();
  koyori::Voice original;
  assert(original.say("こんにちは、こよりです。",capture) && pcm==normal);
  pcm.clear();
  assert(v.setPitch(1.2f) && v.play() && pcm.size()==normal.size() && pcm!=normal);
  pcm.clear();
  assert(v.setPitch(1) && v.setSpeed(1.5f) && v.play());
  assert(pcm.size()<normal.size()*.75 && pcm.size()>normal.size()*.60);
  pcm.clear();
  assert(v.setSpeed(4) && v.play());
  assert(pcm.size()<normal.size()*.30 && pcm.size()>normal.size()*.20);
  pcm.clear();
  assert(v.setSpeed(1) && v.setVolume(0) && v.play());
  for(int x:pcm) assert(x==0);
  assert(!v.prepare("漢字") && !v.play());
  assert(v.begin(out) && second.begin(capture));
  assert(v.sayAsync(std::string("コヨリです。").c_str()));
  while(!out.entered) std::this_thread::yield();
  assert(v.isSpeaking() && !v.say("あ") && !second.say("い") && !v.setSpeed(1));
  v.stop(); out.release=true;
  assert(!v.wait() && !v.isSpeaking() && out.discarded==1);
  assert(v.sayAsync("こより") && v.wait() && out.drained==1);
  out.fail=true;
  assert(!v.say("あ") && out.discarded==2);
  assert(second.say("テスト"));
  puts("API PASS");
}
