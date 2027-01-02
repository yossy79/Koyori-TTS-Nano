#pragma once
// Integer version of ../a34.h for cores without an FPU. Hidden states, control
// points and log2 spectra are Q20.
namespace a34 {
#include "../../speakers/koyori/model/a34_weights.h"
constexpr int Max=koyori::maxPhones;
constexpr float log2e=1.4426950408889634f;
constexpr int32_t one=1<<20;
struct Row {float hz;int32_t voiced[12],level[257],peak;};
static float input[Max][18];
static int32_t H[Max][96],T[Max][96];
static int duration[Max],phones,phone,frame;
static int32_t points[5][76],pros[5][2],fast[2][4][30],env[3][257];
static int32_t basisQ[257],expandQ[257],baselineQ[257],sdQ[48],smQ[48],fdQ[30],fmQ[30],exp2Table[257];
static float basisTop,expandTop;

static float relative(const float *x,int32_t *q){
 const float top=*std::max_element(x,x+257);
 for(int k=0;k<257;k++)q[k]=toFixed(x[k]/top,31);
 return top;
}
static void initTables(){
 basisTop=relative(basis_scale,basisQ);expandTop=relative(expand_scale,expandQ);
 for(int k=0;k<257;k++){
  baselineQ[k]=toFixed(baseline[k]*log2e,20);
  exp2Table[k]=toFixed(exp2f(-k/256.f),30);
 }
 for(int k=0;k<48;k++){sdQ[k]=toFixed(sd[k],24);smQ[k]=toFixed(sm[k],20);}
 for(int k=0;k<30;k++){fdQ[k]=toFixed(fd[k],24);fmQ[k]=toFixed(fm[k],20);}
}
// 2^-x in Q30 for x in Q20, 0<=x<31.
[[gnu::always_inline]] static inline int32_t exp2Down(int32_t x){
 const int32_t f=x&(one-1),*t=exp2Table+(f>>12);
 return (t[0]-((t[0]-t[1])>>6)*(f&4095)/64)>>(x>>20);
}
// 1/(1+e^-x) in Q30.
static int32_t sigmoid(int32_t x){
 const int32_t y=mulq(min(int32_t(abs(x)),20*one),int32_t(log2e*one),20);
 const int32_t v=(0xffffffffu/((uint32_t(1<<30)+exp2Down(y))>>15))<<13;
 return x<0?(1<<30)-v:v;
}
// A vector narrowed so that n products with INT8 weights fit 32 bits.
struct Packed {int32_t q[96];int bits;};
static const Packed &pack(const int32_t *x,int n){
 static Packed p;
 const int width=n>48?17:n>16?18:20;
 int32_t top=1;
 for(int i=0;i<n;i++)top|=abs(x[i]);
 const int shift=max(0,32-__builtin_clz(top)-width),half=(1<<shift)>>1;
 const int32_t limit=(1<<width)-1;
 for(int i=0;i<n;i++)p.q[i]=min((x[i]+half)>>shift,limit);
 p.bits=20-shift;
 return p;
}
static inline int32_t dot(const int8_t *q,const int32_t *x,int n){
 int32_t a=0;
 for(const int8_t *end=q+n;q!=end;q+=8,x+=8){
  int32_t q0=q[0],x0=x[0],q1=q[1],x1=x[1],q2=q[2],x2=x[2],q3=q[3],x3=x[3];
  a+=q0*x0;a+=q1*x1;a+=q2*x2;a+=q3*x3;
  q0=q[4];x0=x[4];q1=q[5];x1=x[5];q2=q[6];x2=x[6];q3=q[7];x3=x[7];
  a+=q0*x0;a+=q1*x1;a+=q2*x2;a+=q3*x3;
 }
 return a;
}
static int encode(int count,float speed,const int* frames){
 static int32_t scale[96],bias[96],dw[288],db[96],nw[96],nb[96];
 phones=count;
 for(int j=0;j<96;j++){scale[j]=toFixed(ac_weight_scale[j],36);bias[j]=toFixed(ac_bias[j],20);}
 for(int i=0;i<count;i++){
  const int id=(int)input[i][0];
  if(id<0||id>=40)return 0;
  int32_t x[17];
  for(int j=1;j<18;j++)x[j-1]=toFixed(constrain((input[i][j]-input_mu[j])/input_std[j],-4.f,4.f),16);
  const int32_t emb=toFixed(emb_weight_scale[id],36);
  for(int j=0;j<96;j++){
   const int8_t *v=ac_weight+j*17;
   H[i][j]=mulq(emb_weight[id*96+j],emb,16)+bias[j]+mulh(dot(v,x,16)+v[16]*x[16],scale[j]);
  }
 }
 for(int l=0;l<8;l++){
  const Layer &p=layers[l];const int step=1<<(l%4);
  for(int j=0;j<288;j++)dw[j]=toFixed(p.dw[j],28);
  for(int j=0;j<96;j++){
   db[j]=toFixed(p.db[j],20);scale[j]=toFixed(p.scale[j],36);bias[j]=toFixed(p.bias[j],20);
   nw[j]=toFixed(p.nw[j],28);nb[j]=toFixed(p.nb[j],20);
  }
  for(int i=0;i<count;i++)for(int j=0;j<96;j++){
   const int32_t *v=dw+3*j;
   int64_t a=int64_t(H[i][j])*v[1];
   if(i>=step)a+=int64_t(H[i-step][j])*v[0];
   if(i+step<count)a+=int64_t(H[i+step][j])*v[2];
   T[i][j]=db[j]+int32_t(a>>28);
  }
  for(int i=0;i<count;i++){
   const Packed &x=pack(T[i],96);
   int32_t avg=0;
   for(int j=0;j<96;j++){
    H[i][j]+=max(int32_t(0),bias[j]+mulq(dot(p.weight+96*j,x.q,96),scale[j],16+x.bits));
    avg+=H[i][j];
   }
   avg/=96;
   int64_t var=0;
   for(int32_t &v:H[i]){v-=avg;var+=int64_t(v)*v;}
   const int32_t inv=toFixed(1/sqrtf(ldexpf(float(var),-40)/96+1e-5f),22);
   for(int j=0;j<96;j++)H[i][j]=mulq(mulq(H[i][j],inv,22),nw[j],28)+nb[j];
  }
 }
 int n=0;
 for(int i=0;i<count;i++){
  const Packed &x=pack(H[i],96);
  const float d=expf(2.6f+dur_bias[0]+dur_weight_scale[0]*ldexpf(dot(dur_weight,x.q,96),-x.bits));
  duration[i]=frames&&frames[i]?frames[i]:constrain((int)nearbyintf(d/speed),1,koyori::maxFrames);
  n+=duration[i];
 }
 phone=frame=0;
 return n;
}
static void readPhone(){
 const Packed &x=pack(H[phone],96);
 auto read=[&](const int8_t *w,float scale,float bias){
  return toFixed(bias,20)+mulq(dot(w,x.q,96),toFixed(scale,36),16+x.bits);
 };
 for(int k=0;k<380;k++)points[k/76][k%76]=read(points_weight+96*k,points_weight_scale[k],points_bias[k]);
 for(int k=0;k<10;k++)pros[k/2][k%2]=read(pros_weight+96*k,pros_weight_scale[k],pros_bias[k]);
}
// dot()*row scale*gain, where gain holds the shared scales in Q16.
[[gnu::always_inline]] static inline int32_t scaled(int32_t x,int32_t row,int32_t gain){return mulq(mulh(x,row),gain,16);}
static void group(int g){
 int32_t s[48]={},avg[16]={};
 auto &q=fast[g%2];
 for(int j=0;j<4;j++){
  if(frame==0)readPhone();
  const int span=max(1,duration[phone]-1),i=min(3,4*frame/span);
  const int32_t t=((4*frame-i*span)<<16)/span;
  auto mix=[t](int32_t a,int32_t b){return a+mulq(b-a,t,16);};
  for(int k=0;k<2;k++)q[j][k]=mix(pros[i][k],pros[i+1][k]);
  for(int k=0;k<28;k++)q[j][k+2]=mix(points[i][k],points[i+1][k]);
  for(int k=0;k<48;k++)s[k]+=mix(points[i][k+28],points[i+1][k+28]);
  for(int k=0;k<16;k++)avg[k]+=q[j][14+k];
  if(frame+1<duration[phone])frame++;
  else if(phone+1<phones){phone++;frame=0;}
 }
 for(int k=0;k<48;k++)s[k]=mulq(s[k],sdQ[k],26)+smQ[k];
 const Packed &x=pack(s,48);
 const int32_t gain=toFixed(ldexpf(basisTop*log2e,21-x.bits),16);
 for(int k=0;k<257;k++)env[g%3][k]=scaled(dot(basis+k*48,x.q,48),basisQ[k],gain);
 for(int j=0;j<4;j++)for(int k=0;k<30;k++)q[j][k]=mulq(q[j][k]-(k>=14?avg[k-14]>>2:0),fdQ[k],24)+fmQ[k];
}
static void control(int j,int n,Row &row){
 int g=j/4,b=j%4;
 if(!b){
  if(!g)group(0);
  if((g+1)*4<n)group(g+1);
 }
 const int32_t *q=fast[g%2][b];
 const int hi=(n-1)/4;
 const int32_t *a=env[max(0,g-(b<2))%3],*c=env[min(hi,g+(b>=2))%3];
 const int t=b<2?5+2*b:2*b-3; // eighths
 row.hz=constrain(260.f*expf(.2f*constrain(ldexpf(q[0],-20),-4.f,3.83f)),50.f,560.f);
 for(int k=0;k<12;k++)row.voiced[k]=sigmoid(q[k+2]);
 constexpr int32_t low=int32_t(-13*log2e*one),high=int32_t(7*log2e*one);
 const Packed &x=pack(q+14,16);
 const int32_t gain=toFixed(ldexpf(expandTop*log2e,21-x.bits),16),energy=mulq(q[1],int32_t(1.45f*log2e*one),20);
 int32_t peak=low;
 for(int k=0;k<257;k++){
  const int32_t v=a[k]+((c[k]-a[k])*t>>3)+baselineQ[k]+energy+scaled(dot(expand+16*k,x.q,16),expandQ[k],gain);
  row.level[k]=constrain(v,low,high);
  peak=max(peak,row.level[k]);
 }
 row.peak=peak;
}
}
