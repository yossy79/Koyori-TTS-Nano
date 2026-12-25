static void transform(int size=512){
#ifdef KOYORI_ESP_DSP
#ifdef CONFIG_IDF_TARGET_ESP32P4
 // arp4 hardware loops can be corrupted by interrupts (espressif/esp-dsp#119).
 dsps_fft2r_fc32_ansi(fft,size);
#elif defined(CONFIG_IDF_TARGET_ESP32)
 dsps_fft2r_fc32_ae32(fft,size);
#else
 dsps_fft2r_fc32_aes3(fft,size);
#endif
 dsps_bit_rev_fc32(fft,size);
#else
 for(int i=1,j=0;i<size;i++){
  int b=size/2;while(j&b){j^=b;b>>=1;}j|=b;
  if(i<j){std::swap(fft[2*i],fft[2*j]);std::swap(fft[2*i+1],fft[2*j+1]);}
 }
 for(int d=1;d<size;d*=2)for(int j=0;j<d;j++){
  float c=cosf(pi*j/d),s=-sinf(pi*j/d);
  for(int u=2*j;u<2*size;u+=4*d){
   int k=u+2*d;
   float a=fft[k]*c-fft[k+1]*s,b=fft[k]*s+fft[k+1]*c;
   fft[k]=fft[u]-a;fft[k+1]=fft[u+1]-b;fft[u]+=a;fft[u+1]+=b;
  }
 }
#endif
}
static void inverse(){
 fft[1]=fft[513]=0;
 for(int j=2;j<512;j+=2){
  fft[1024-j]=fft[j];fft[1025-j]=fft[j+1];fft[j+1]=-fft[j+1];
 }
 transform(); // real component is scaled by 512; final normalization absorbs this
}
#include "real.h"
