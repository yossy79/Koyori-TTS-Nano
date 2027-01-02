#pragma once
namespace a34 {
#include "../speakers/koyori/model/a34_weights.h"
constexpr int Max=koyori::maxPhones;
static float H[Max][96],T[Max][96],input[Max][18];
static int duration[Max],phones,phone,frame;
static float points[5][76],pros[5][2];
static float fast[2][4][30],env[3][257];
static inline float dot(const int8_t *q,const float *x,int n){
 float a=0,b=0,c=0,d=0;
 int i=0;
 for(;i+3<n;i+=4){
  a+=q[i]*x[i]; b+=q[i+1]*x[i+1]; c+=q[i+2]*x[i+2]; d+=q[i+3]*x[i+3];
 }
 for(;i<n;i++)a+=q[i]*x[i];
 return (a+b)+(c+d);
}
static int encode(int count,float speed,const int* frames){
 phones=count;
 for(int i=0;i<count;i++){
  int id=(int)input[i][0];
  if(id<0||id>=40)return 0;
  float x[17];
  for(int j=1;j<18;j++)x[j-1]=constrain((input[i][j]-input_mu[j])/input_std[j],-4.f,4.f);
  for(int j=0;j<96;j++)H[i][j]=emb_weight[id*96+j]*emb_weight_scale[id]+ac_bias[j]+ac_weight_scale[j]*dot(ac_weight+j*17,x,17);
 }
 for(int l=0;l<8;l++){
  const Layer &p=layers[l];int step=1<<(l%4);
  for(int i=0;i<count;i++)for(int j=0;j<96;j++){
   const float *v=p.dw+3*j;
   T[i][j]=p.db[j]+H[i][j]*v[1]+(i>=step?H[i-step][j]*v[0]:0)+(i+step<count?H[i+step][j]*v[2]:0);
  }
  for(int i=0;i<count;i++){
   float avg=0,var=0;
   for(int j=0;j<96;j++){
    H[i][j]+=fmaxf(0,p.bias[j]+p.scale[j]*dot(p.weight+96*j,T[i],96));
    avg+=H[i][j];
   }
   avg/=96;
   for(float x:H[i])var+=(x-avg)*(x-avg);
   float inv=1/sqrtf(var/96+1e-5f);
   for(int j=0;j<96;j++)H[i][j]=(H[i][j]-avg)*inv*p.nw[j]+p.nb[j];
  }
 }
 int n=0;
 for(int i=0;i<count;i++){
  float d=expf(2.6f+dur_bias[0]+dur_weight_scale[0]*dot(dur_weight,H[i],96));
  duration[i]=frames&&frames[i]?frames[i]:constrain((int)nearbyintf(d/speed),1,koyori::maxFrames);
  n+=duration[i];
 }
 phone=frame=0;
 return n;
}
static void group(int g){
 float s[48]={},avg[16]={};
 auto &q=fast[g%2];
 for(int j=0;j<4;j++){
  if(frame==0){
   for(int k=0;k<380;k++)points[k/76][k%76]=points_bias[k]+points_weight_scale[k]*dot(points_weight+96*k,H[phone],96);
   for(int k=0;k<10;k++)pros[k/2][k%2]=pros_bias[k]+pros_weight_scale[k]*dot(pros_weight+96*k,H[phone],96);
  }
  float u=4.f*frame/max(1,duration[phone]-1);
  int i=min(3,(int)u);float t=u-i;
  for(int k=0;k<2;k++)q[j][k]=pros[i][k]+t*(pros[i+1][k]-pros[i][k]);
  for(int k=0;k<76;k++){
   float v=points[i][k]+t*(points[i+1][k]-points[i][k]);
   if(k<28)q[j][k+2]=v;
   else s[k-28]+=.25f*v;
  }
  for(int k=0;k<16;k++)avg[k]+=.25f*q[j][14+k];
  if(frame+1<duration[phone])frame++;
  else if(phone+1<phones){phone++;frame=0;}
 }
 for(int k=0;k<48;k++)s[k]=s[k]*sd[k]+sm[k];
 for(int k=0;k<257;k++)env[g%3][k]=basis_scale[k]*dot(basis+k*48,s,48);
 for(int j=0;j<4;j++)for(int k=0;k<30;k++)q[j][k]=(q[j][k]-(k>=14?avg[k-14]:0))*fd[k]+fm[k];
}
static void control(int j,int n,float *row){
 int g=j/4,b=j%4;
 if(!b){
  if(!g)group(0);
  if((g+1)*4<n)group(g+1);
 }
 const float *q=fast[g%2][b];
 int hi=(n-1)/4;
 const float *a=env[max(0,g-(b<2))%3],*c=env[min(hi,g+(b>=2))%3];
 float t=b<2?.625f+b*.25f:.125f+(b-2)*.25f;
 row[0]=constrain(260.f*expf(.2f*constrain(q[0],-4.f,3.83f)),50.f,560.f);
 for(int k=0;k<12;k++)row[1+k]=1/(1+expf(-q[k+2]));
 for(int k=0;k<257;k++){
  float logv=a[k]+t*(c[k]-a[k])+baseline[k]+1.45f*q[1]+expand_scale[k]*dot(expand+16*k,q+14,16);
  row[13+k]=expf(constrain(logv,-13.f,7.f));
 }
}
}
