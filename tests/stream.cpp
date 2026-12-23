#include "KoyoriNanoM5.h"
#include <numeric>
int main(){
  KoyoriNanoM5 output;
  std::atomic<bool> cancelled{false};
  assert(output.begin());
  std::vector<int16_t> x(1024*11+128);
  std::iota(x.begin(),x.end(),1);
  for(size_t i=0;i<x.size();i+=128) assert(output.write(x.data()+i,128));
  assert(output.finish(cancelled));
  assert(M5.Speaker.played==x);
  M5.Speaker.played.clear();
  assert(output.write(x.data(),1024+128));
  cancelled=true;
  assert(!output.finish(cancelled));
  assert(M5.Speaker.played.empty());
  cancelled=false;
  M5.Speaker.accept=false;
  assert(!output.write(x.data(),1024));
  assert(!output.finish(cancelled));
  M5.Speaker.accept=true;
  assert(output.write(x.data(),128));
  assert(output.finish(cancelled));
  assert(M5.Speaker.played==std::vector<int16_t>(x.begin(),x.begin()+128));
}
