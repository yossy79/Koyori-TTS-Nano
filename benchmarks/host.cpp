#include "../src/koyori.h"
#include <chrono>
#include <cstdio>
#include <vector>
using Clock = std::chrono::steady_clock;
static Clock::time_point first;
static std::vector<int16_t> pcm;
static bool collect(const int16_t* x,int n){
    if(pcm.empty()) first=Clock::now();
    pcm.insert(pcm.end(),x,x+n);
    return true;
}
int main(){
    pcm.reserve(240000);
    puts("round,example,phones,samples,ms,first_pcm_ms");
    for(int r=0;r<=5;r++) for(int i=0;i<koyori::exampleCount;i++){
        auto e=koyori::example(i);
        pcm.clear();
        auto start=Clock::now();
        if(!koyori::render(e,collect)||pcm.empty()) return 1;
        auto end=Clock::now();
        using Ms=std::chrono::duration<double,std::milli>;
        printf("%d,%d,%d,%zu,%.6f,%.6f\n",r,i,e.n,pcm.size(),Ms(end-start).count(),Ms(first-start).count());
    }
}
