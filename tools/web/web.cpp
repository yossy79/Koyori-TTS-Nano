#include "../../src/koyori.h"
#include "../../src/frontend/reading.h"

static char input[1025];
static float features[112*18];
static int16_t output[64*85*128];
static int count, phonesCount;
static std::string kana, seq, err, accent;

static bool send(const int16_t* x,int n){
 if(count+n>int(sizeof output/sizeof *output))return false;
 for(int i=0;i<n;i++){
  output[count++]=x[i];
 }
 return true;
}
#define API(name) extern "C" __attribute__((export_name(#name)))
API(text) char* text(){return input;}
API(pcm) int16_t* pcm(){return output;}
API(detail) const char* detail(){return err.empty()?accent.c_str():err.c_str();}
API(phones) int phones(){return phonesCount;}
API(render) int render(int index){
 count=0;
 err.clear();kana.clear();seq.clear();accent.clear();
 koyori::Input e{};
 if(index>=0 && index<7)e=koyori::example(index);
 else{
  int n=reading::convert(input,features,kana,seq,err,&accent);
  if(n<1)return -1;
  if(n>64)return -2;
  e={features,n};
 }
 phonesCount=e.n;
 if(!koyori::render(e,send))return -3;
 return count;
}
