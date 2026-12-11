#include "denoise.hpp"
#include <vector>
#include <random>
#include <iostream>
#include <cassert>
#include <cstdint>
struct Pixel { uint16_t alpha,red,green,blue; };
int main(){ const int w=128,h=64; std::vector<Pixel> a(w*h), b(w*h);std::mt19937 rng(123);std::normal_distribution<float> n(0,450); float e0=0,e1=0;
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){int v=x<w/2?1800:23000; auto g=[&](){return (uint16_t)std::clamp(int(v+n(rng)),0,32768);};a[y*w+x]={32768,g(),g(),g()};}
 ben::filter(a.data(),w*sizeof(Pixel),b.data(),w*sizeof(Pixel),w,h,32768,{});
 for(int y=0;y<h;++y)for(int x=0;x<w/2-4;++x){float p=ben::luma(a[y*w+x],32768)-1800.f/32768;float q=ben::luma(b[y*w+x],32768)-1800.f/32768;e0+=p*p;e1+=q*q; assert(b[y*w+x].alpha==32768);}
 assert(e1<e0);assert(b[w/2].red>20000); assert(b[w/2-1].red<4000);
 ben::Settings off;off.amount=off.chroma=0;ben::filter(a.data(),w*sizeof(Pixel),b.data(),w*sizeof(Pixel),w,h,32768,off);for(int i=0;i<w*h;++i) assert(a[i].red==b[i].red&&a[i].green==b[i].green&&a[i].blue==b[i].blue&&a[i].alpha==b[i].alpha);
 std::cout<<"PASS: shadow luma RMS reduction "<<100*(1-std::sqrt(e1/e0))<<"%; edge and bypass tests passed\n";
}
