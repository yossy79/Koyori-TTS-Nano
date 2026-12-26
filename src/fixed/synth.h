// Integer version of the Pulse DDSP synth in ../koyori.cpp, with the same pulse
// timing and noise sequence. PCM accumulates in Q8.
// Transform inputs keep every sum of 512 samples inside 32 bits.
alignas(16) static int32_t fft[514];
static int32_t sn[129],win[256],wind[512],mix[257],g[257],w[257],acc[768];
static uint8_t ix[257],reversed[256];
static a34::Row row;
static void initTables(){
 a34::initTables();
 for(int j=0;j<=128;j++)sn[j]=toFixed(sinf(j*pi/256),31);
 for(int k=0;k<256;k++){
  win[k]=toFixed(.5f-.5f*cosf(k*tau/256),31);
  reversed[k]=k?reversed[k/2]/2|(k&1)<<7:0;
 }
 for(int k=0;k<=256;k++){ix[k]=a34::bandIndex[k];w[k]=toFixed(a34::bandWeight[k],31);}
}
// e^(-2*pi*i*t/256), 0<=t<192, in Q31.
struct Turn {
 int32_t c,s;
 explicit Turn(int t){
  t*=2;
  if(t<=128){c=sn[128-t];s=-sn[t];}
  else if(t<=256){c=-sn[t-128];s=-sn[256-t];}
  else{c=-sn[384-t];s=sn[t-256];}
 }
 [[gnu::always_inline]] int32_t re(int32_t x,int32_t y)const{return (mulh(x,c)-mulh(y,s))*2;}
 [[gnu::always_inline]] int32_t im(int32_t x,int32_t y)const{return (mulh(x,s)+mulh(y,c))*2;}
};
// Radix-4 butterfly, decimation in time. b, c and d are the other inputs after
// their twiddles.
[[gnu::always_inline]] static inline void step(int32_t *p,int d,int32_t bx,int32_t by,int32_t cx,int32_t cy,int32_t dx,int32_t dy){
 int32_t ax=p[0]+bx,ay=p[1]+by,ex=cx+dx,ey=cy+dy;
 bx=p[0]-bx;by=p[1]-by;cx-=dx;cy-=dy;
 p[0]=ax+ex;p[1]=ay+ey;p[2*d]=bx+cy;p[2*d+1]=by-cx;
 p[4*d]=ax-ex;p[4*d+1]=ay-ey;p[6*d]=bx-cy;p[6*d+1]=by+cx;
}
// 256-point complex forward FFT.
static void transform(){
 for(int i=1;i<255;i++){
  const int j=reversed[i];
  if(i<j){std::swap(fft[2*i],fft[2*j]);std::swap(fft[2*i+1],fft[2*j+1]);}
 }
 for(int d=1;d<256;d*=4){
  for(int i=0;i<512;i+=8*d){
   int32_t *const p=fft+i;
   step(p,d,p[2*d],p[2*d+1],p[4*d],p[4*d+1],p[6*d],p[6*d+1]);
  }
  for(int j=1;j<d;j++){
   const int t=j*(64/d);
   const Turn u(t),v(2*t),z(3*t);
   for(int i=2*j;i<512;i+=8*d){
    int32_t *const p=fft+i;
    const int32_t bx=p[2*d],by=p[2*d+1],cx=p[4*d],cy=p[4*d+1],dx=p[6*d],dy=p[6*d+1];
    step(p,d,v.re(bx,by),v.im(bx,by),u.re(cx,cy),u.im(cx,cy),z.re(dx,dy),z.im(dx,dy));
   }
  }
 }
}
static void forwardWind(){
 memcpy(fft,wind,sizeof(wind));
 transform();
 int32_t a=fft[0],b=fft[1];
 fft[0]=a+b;fft[512]=a-b;fft[1]=fft[513]=0;
 for(int k=1;k<=128;k++){
  int32_t *p=fft+2*k,*q=fft+512-2*k;
  int32_t sr=p[0]+q[0],si=p[1]-q[1],dr=p[0]-q[0],di=p[1]+q[1];
  int32_t c=sn[128-k],s=sn[k];
  int32_t r=(mulh(c,di)-mulh(s,dr))*2,i=-(mulh(c,dr)+mulh(s,di))*2;
  p[0]=(sr+r)>>1;p[1]=(si+i)>>1;
  q[0]=(sr-r)>>1;q[1]=(i-si)>>1;
 }
}
static void backward(){
 int32_t a=fft[0],b=fft[512];fft[0]=a+b;fft[1]=b-a;
 for(int k=1;k<=128;k++){
  int32_t *p=fft+2*k,*q=fft+512-2*k;
  int32_t sr=p[0]+q[0],si=p[1]-q[1],dr=p[0]-q[0],di=p[1]+q[1];
  int32_t c=sn[128-k],s=sn[k];
  int32_t r=-(mulh(s,dr)+mulh(c,di))*2,i=(mulh(c,dr)-mulh(s,di))*2;
  p[0]=sr+r;p[1]=-si-i;q[0]=sr-r;q[1]=si-i;
 }
 transform();
 for(int j=1;j<512;j+=2)fft[j]=-fft[j];
}
// x*scale as a 31-bit mantissa and a shift.
struct Scale {
 int32_t m;int r;
 explicit Scale(float x){int e;m=toFixed(frexpf(x,&e),31);r=max(-31,min(31,-1-e));}
 [[gnu::always_inline]] int32_t operator()(int32_t x)const{x=mulh(x,m);return r>=0?x>>r:int32_t(uint32_t(x)<<-r);}
};
static bool synth(int frames,koyori::Sink sink,koyori::Controls opts){
 memset(acc,0,sizeof(acc));
 double phase=.5;
 uint32_t rng=2081;
 auto noise=[&](){rng=1664525u*rng+1013904223u;return (int32_t)rng>>13;};
 for(int i=0;i<512;i++)wind[i]=noise();
 for(int j=0;j<frames+2;j++){
  if(j<frames){
   a34::control(j,frames,row);
   const float hz=row.hz*opts.pitch;
   uint32_t mixSum=0,windSum=0;
   for(int k=0;k<=256;k++){
    const int m=ix[k];
    const int32_t amp=a34::exp2Down(row.peak-row.level[k]);
    int32_t a=row.voiced[m]+mulh(row.voiced[m+1]-row.voiced[m],w[k])*2;
    a=mulh(amp,a);
    mix[k]=a>>6;g[k]=amp-a*4;
    mixSum+=mix[k];windSum+=g[k]>>8;
   }
   // PCM Q8 per transform unit. The limits only affect peaks far beyond
   // clipping and keep every overlap inside 32 bits.
   const float level=exp2f(row.peak/1048576.f)*45000.f*256*opts.gain/512;
   const Scale pulse(min(ldexpf(level/sqrtf(hz),-20),ldexpf(2.f,24)/(mixSum+1.f)));
   const Scale wash(min(ldexpf(level/sqrtf(24000.f),-15),46341.f/sqrtf(windSum+1.f)));
   double old=phase;
   phase+=double(hz)*128/24000;
   for(int cycle=int(old)+1;cycle<=int(phase);cycle++){
    double pos=(cycle-old)*24000/hz;
    int shift=int(nearbyint(pos));
    float theta=tau*(shift-pos)/512;
    int32_t c=toFixed(cosf(theta),31),s=toFixed(sinf(theta),31),r=1<<30,b=0;
    for(int k=0;k<=256;k++){
     fft[2*k]=mulh(mix[k],r);fft[2*k+1]=mulh(mix[k],b);
     int32_t t=(mulh(r,c)-mulh(b,s))*2;b=(mulh(b,c)+mulh(r,s))*2;r=t;
    }
    backward();
    for(int k=0;k<256;k++){acc[shift+k]+=pulse(fft[k+256]);acc[shift+k+256]+=pulse(fft[k]);}
   }
   forwardWind();
   for(int k=0;k<=256;k++){fft[2*k]=mulh(fft[2*k],g[k]);fft[2*k+1]=mulh(fft[2*k+1],g[k]);}
   backward();
   for(int k=0;k<256;k++)acc[128+k]+=wash(mulh(fft[128+k],win[k]));
   memmove(wind,wind+128,384*4);
   for(int k=384;k<512;k++)wind[k]=noise();
  }
  if(j>=2){
   int16_t pcm[128];
   for(int k=0;k<128;k++)pcm[k]=int16_t(constrain((acc[k]+128)>>8,int32_t(-32767),int32_t(32767)));
   if(!sink(pcm,128))return false;
  }
  memmove(acc,acc+128,640*4);memset(acc+640,0,512);
 }
 return true;
}
