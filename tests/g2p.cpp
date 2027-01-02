#include "KoyoriVoice.h"
#include "frontend/reading.h"
#include <chrono>
#include <cassert>
#include <fstream>
#include <cstdio>
static koyori::Voice voice;
static std::ofstream pcm;
static bool push(const int16_t* p,int n){
 pcm.write(reinterpret_cast<const char*>(p),n*2);
 return bool(pcm);
}
int main(int argc,char**){
 float x[112*18];
 std::string k,p,e,a;
 auto raw=[&](const char* t){return reading::convertRaw(t,x,k,p,e,&a);};
 assert(raw("コヨリです。")&&p=="_ k o y o r i d e s u _");
 for(auto text:{"こよりです。","コヨリです。","Koyoriです。"}){
  assert(raw(text)&&a=="コヨリデス↓");
  assert(x[18+14]==5&&x[18+10]==-4);
 }
 assert(raw("こんにちは、こよりです。")&&a=="コンニチワ↓、コヨリデス↓");
 assert(raw("チーサナマイコンで")&&a=="チ↓ーサナ|マイコンデ↓");
 assert(x[18*8+14]==5&&x[18*8+10]==-4);
 assert(raw("まいこんです")&&a=="マイコンデス↓");
 assert(raw("{マイコンで:1}")&&a=="マ↓イコンデ");
 assert(raw("マイコンボード")&&a=="マイコンボ↓ード");
 assert(raw("こよりは")&&a=="コヨリハ↓");
 assert(raw("{こよりです:1}")&&a=="コ↓ヨリデス");
 assert(raw("{こよりです:2}")&&a=="コヨ↓リデス");
 assert(raw("おはようございます。")&&p=="_ o h a y o o g o z a i m a s u _");
 assert(raw("ほんです")&&p=="_ h o N d e s u _");
 assert(raw("ですか？")&&x[9]==1&&x[18+15]==1);
 assert(raw("です。")&&x[9]==0&&x[18+15]==0);
 assert(raw("２０２６年")&&k=="ニセンニジュウロクネン");
 assert(raw("2024年")&&k=="ニセンニジュウヨネン");
 assert(raw("40年")&&k=="ヨンジュウネン");
 assert(raw("¥1,000")&&k=="センエン");
 assert(raw("￥100")&&k=="ヒャクエン");
 assert(raw("$5.5")&&k=="ゴテンゴドル");
 assert(raw("5$")&&k=="ゴドル");
 assert(raw("10〜20")&&k=="ジュウカラニジュウ");
 assert(raw("20℃～25℃")&&k=="ニジュウドカラニジュウゴド");
 assert(raw("わ〜い")&&k=="ワーイ");
 assert(raw("３．１４％")&&k=="サンテンイチヨンパーセント");
 assert(raw("25℃")&&k=="ニジュウゴド");
 assert(raw("ＡＩ＋ＵＳＢ")&&k.find("プラス")!=std::string::npos);
 assert(!raw("漢字"));
 const char* inputs[]={"コヨリです。","おはようございます。","これは、ほんです。","おげんきですか？","ESP32は3.3Vです。","こんにちは、オンセーゴーセーのデモです。","{あめが:1}ふる。","{あめが:2}ふる。"};
 for(int b=0;b<2;b++){
  auto start=std::chrono::steady_clock::now();
  for(int j=0;j<50;j++)for(auto t:inputs){
   int n=b?raw(t):reading::convert(t,x,k,p,e,&a);
   assert(n>0&&n<=64);
  }
  printf("%s %.3f ms per input\n",b?"Nano":"Legacy",std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count()/400);
 }
 if(argc==1)return 0;
 int i=0;
 for(auto t:inputs){
  std::printf("%d %s\n",i,t);
  pcm.open("Nano"+std::to_string(i)+".pcm",std::ios::binary);
  assert(voice.say(t,push));
  pcm.close();
  pcm.open("Legacy"+std::to_string(i++)+".pcm",std::ios::binary);
  int n=reading::convert(t,x,k,p,e,&a);
  assert(koyori::render({x,n},push));
  pcm.close();
 }
}
