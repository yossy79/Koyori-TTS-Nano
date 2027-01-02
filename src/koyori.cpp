#include "koyori.h"
#include "fixed/target.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <cstdint>
#if defined(ARDUINO_ARCH_ESP32) && !defined(KOYORI_ESP_DSP)
#include <sdkconfig.h>
#if (defined(CONFIG_IDF_TARGET_ESP32) || defined(CONFIG_IDF_TARGET_ESP32S3) || defined(CONFIG_IDF_TARGET_ESP32P4)) && __has_include("dsps_fft2r.h")
#define KOYORI_ESP_DSP
#endif
#endif
#ifdef KOYORI_ESP_DSP
#include "../mcu/esp32s3/library/fft.h"
#else
static unsigned micros(){ return 0; }
template<class T> T constrain(T x,T lo,T hi){return std::max(lo,std::min(x,hi));}

#endif

namespace {
using std::max;
using std::min;
using Example=koyori::Input;
#ifdef KOYORI_FIXED
#include "fixed/math.h"
#include "fixed/a34.h"
#else
#include "a34.h"
#endif
#include "examples.inc"
#include "stats.inc"
constexpr float pi=3.141592653589793f,tau=2*pi;
#ifdef KOYORI_FIXED
#include "fixed/synth.h"
#else
alignas(16) static float fft[1024];
#include "ddsp/fft.h"
static float win[256],wind[512],mix[257],g[257],w[257],acc[768],row[270];
static int ix[257];
static bool synth(int frames,koyori::Sink sink,koyori::Controls opts){
 memset(acc,0,sizeof(acc));
 double phase=.5;
 uint32_t rng=2081;
 auto noise=[&](){rng=1664525u*rng+1013904223u;return (int32_t)rng*(1.f/2147483648.f);};
 for(int i=0;i<512;i++)wind[i]=noise();
 for(int j=0;j<frames+2;j++){
  if(j<frames){
   a34::control(j,frames,row);
   float hz=row[0]*opts.pitch;
   for(int k=0;k<=256;k++){
    int m=ix[k]+1;
    float a=row[m]+(row[m+1]-row[m])*w[k];
    mix[k]=a*row[13+k]/(512*sqrtf(hz));
    g[k]=(1-a)*row[13+k]/(512*sqrtf(24000.f));
   }
   double old=phase;
   phase+=double(hz)*128/24000;
   for(int cycle=int(old)+1;cycle<=int(phase);cycle++){
    double pos=(cycle-old)*24000/hz;
    int shift=int(nearbyint(pos));
    float theta=tau*(shift-pos)/512,c=cosf(theta),s=sinf(theta),r=1,b=0;
    for(int k=0;k<=256;k++){
     fft[2*k]=mix[k]*r;fft[2*k+1]=mix[k]*b;
     float t=r*c-b*s;b=b*c+r*s;r=t;
    }
    backward();
    for(int k=0;k<512;k++)acc[shift+k]+=fft[(k+256)&511];
   }
   forwardWind(wind);
   for(int k=0;k<=256;k++){fft[2*k]*=g[k];fft[2*k+1]*=g[k];}
   backward();
   for(int k=0;k<256;k++)acc[128+k]+=win[k]*fft[128+k];
   memmove(wind,wind+128,384*4);
   for(int k=384;k<512;k++)wind[k]=noise();
  }
  if(j>=2){
   int16_t pcm[128];
   for(int k=0;k<128;k++){
    if(!std::isfinite(acc[k]))return false;
    pcm[k]=int16_t(lrintf(constrain(acc[k]*45000.f*opts.gain,-32767.f,32767.f)));
   }
   if(!sink(pcm,128))return false;
  }
  memmove(acc,acc+128,640*4);memset(acc+640,0,512);
 }
 return true;
}
#endif

}
koyori::Input koyori::example(int i){
 return i>=0&&i<exampleCount?examples[i]:Input{nullptr,0};
}
namespace koyori {
static bool renderImpl(Input e,Sink sink,bool realFFT,bool raw,Controls opts={}){
 static bool busy=false,ready=false;
 if(!sink||busy||!e.x||e.n<1||e.n>maxPhones)return false;
 if(opts.frames){
  if(opts.frameCount!=e.n)return false;
  for(int i=0;i<e.n;i++)if(opts.frames[i]<0||opts.frames[i]>maxFrames)return false;
 }
 if(!ready){
#ifdef KOYORI_ESP_DSP
  if(dsps_fft2r_init_fc32(nullptr,512)!=0)return false;
#endif
#ifdef KOYORI_FIXED
  initTables();
#else
  initReal();
  for(int k=0;k<257;k++){ix[k]=a34::bandIndex[k];w[k]=a34::bandWeight[k];}
  for(int k=0;k<256;k++)win[k]=.5f-.5f*cosf(k*tau/256);
#endif
  ready=true;
 }
 for(int i=0;i<e.n;i++){
  const float* r=e.x+i*18;
  if(!(r[0]>=0&&r[0]<37&&r[0]==floorf(r[0])))return false;
  // A34 training uses i/u for both voiced and devoiced vowels.
  // Keep the public frontend IDs intact, including syllabic N (1).
  a34::input[i][0]=r[0]==0 ? 15 : (r[0]==2 ? 33 : r[0]);
  for(int j=1;j<18;j++){
   if(!std::isfinite(r[j]))return false;
   a34::input[i][j]=raw ? r[j] : r[j]*stdX[j-1]+meanX[j-1];
  }
 }
#ifdef KOYORI_FIXED
 (void)realFFT; // The integer transform is always the packed one.
#else
 packed=realFFT;
#endif
 busy=true;
 const int n=a34::encode(e.n,opts.speed,opts.frames);
 bool ok=n>0&&synth(n,sink,opts);
 busy=false;
 return ok;
}


bool renderControlled(Input e,Sink sink,Controls c){
 if(!(c.speed>=.5f&&c.speed<=4&&c.pitch>=.5f&&c.pitch<=2&&c.gain>=0&&c.gain<=1))return false;
 return renderImpl(e,sink,true,true,c);
}
bool render(Input e,Sink s,bool fft){return renderImpl(e,s,fft,false);}
bool renderRaw(Input e,Sink s,bool fft){return renderImpl(e,s,fft,true);}
}
