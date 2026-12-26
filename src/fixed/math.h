// Fixed-point helpers. "Qn" means n fractional bits. Include inside a namespace.
// Arduino builds with -Os, which is too slow for these loops.
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O3")
#endif
[[gnu::always_inline]] static inline int32_t mulh(int32_t a,int32_t b){return int32_t((int64_t(a)*b)>>32);}
[[gnu::always_inline]] static inline int32_t mulq(int32_t a,int32_t b,int bits){return int32_t((int64_t(a)*b)>>bits);}
// Rounds to Qbits and saturates.
static int32_t toFixed(float x,int bits){
 uint32_t u;memcpy(&u,&x,4);
 const int e=int(u>>23&255)-150+bits;
 int32_t m=(u&0x7fffff)|0x800000;
 if(!(u&0x7f800000)||e<-24)m=0;
 else if(e>7)m=0x7fffff80;
 else m=e>=0?m<<e:(m+(1<<(-e-1)))>>-e;
 return u>>31?-m:m;
}
