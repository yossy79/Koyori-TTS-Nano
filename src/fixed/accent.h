// Integer version of the accent predictor. Hidden rows are Q16. Embeddings and
// normalised rows have an L1 norm below 50, so three rows times INT8 weights
// fit 32 bits.
using Row=int32_t[C];
void predict(const int* ids,int n,float z[][4],Row* x,Row* y){
 auto p=weights;
 Tensor emb(p,143*C);
 for(int i=0;i<n;i++)for(int k=0;k<C;k++)x[i][k]=toFixed(emb[ids[i]*C+k],16);
 for(int dilation:{1,2,4,1}){
  Tensor w(p,3*C*C),b(p,C);
  const int32_t scale=toFixed(w.scale,32);
  int32_t bias[C];
  for(int k=0;k<C;k++)bias[k]=toFixed(b[k],16);
  for(int i=0;i<n;i++){
   int32_t sum=0;
   for(int k=0;k<C;k++){
    int32_t v=0;
    for(int t=0;t<3;t++){
     int j=i+(t-1)*dilation;
     if(j<0||j>=n)continue;
     const int8_t* q=w.data+k*C*3+t;
     const int32_t* r=x[j];
     for(int a=0;a<C;a+=4,q+=12)v+=r[a]*q[0]+r[a+1]*q[3]+r[a+2]*q[6]+r[a+3]*q[9];
    }
    sum+=(y[i][k]=x[i][k]+std::max(int32_t(0),bias[k]+mulh(v,scale)));
   }
   sum/=C;
   int64_t var=0;
   for(int32_t& v:y[i]){v-=sum;var+=int64_t(v)*v;}
   const int32_t inv=toFixed(1.f/std::sqrt(std::ldexp(float(var),-32)/C+1e-5f),22);
   for(int32_t& v:y[i])v=mulq(v,inv,22);
  }
  std::swap(x,y);
 }
 Tensor w(p,4*C),b(p,4);
 for(int i=0;i<n;i++)for(int k=0;k<4;k++){
  int32_t v=0;
  for(int a=0;a<C;a++)v+=w.data[k*C+a]*x[i][a];
  z[i][k]=b[k]+std::ldexp(v*w.scale,-16);
 }
}
