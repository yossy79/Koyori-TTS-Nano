#include "../src/koyori.h"
#include <vector>
#include <cmath>
#include <cstdio>
#include <cassert>

static std::vector<int16_t> pcm;
static bool collect(const int16_t* x, int n){
 pcm.insert(pcm.end(),x,x+n);
 return true;
}
int main(){
 using namespace koyori;
 assert(!render(example(-1),collect));
 assert(!render(example(7),collect));
 assert(!render(example(0),nullptr));
 assert(!render({example(0).x,65},collect));
 float invalid[18]={-1};
 assert(!render({invalid,1},collect));
 assert(!render(example(0),[](const int16_t*,int){return false;}));
#ifndef KOYORI_TONE
 const size_t lengths[]={23040,62720,92800,47104,61824,59520,55552};
#endif
 for(int i=0;i<exampleCount;i++){
  pcm.clear();
  assert(render(example(i),collect,false));
  auto reference=pcm;
  pcm.clear();
  assert(render(example(i),collect));
  assert(reference.size()==pcm.size());
#ifdef KOYORI_TONE
  assert(pcm.size()==92*128);
#else
  assert(pcm.size()==lengths[i]);
#endif
  double power=0,error=0;
  for(size_t j=0;j<pcm.size();j++){
   power+=double(pcm[j])*pcm[j];
   double diff=pcm[j]-reference[j];
   error+=diff*diff;
  }
  assert(power>0 && error<1e-6*power);
  printf("%d: %zu samples, relative RMS %.4g\n",i+1,pcm.size(),sqrt(error/power));
 }
}
