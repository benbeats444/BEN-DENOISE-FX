#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
namespace ben {
struct Settings { float amount=.75f, chroma=.85f, shadow=.8f, threshold=.25f, detail=.6f; int radius=2; };
template<class P> float luma(const P& p, float max) {return (.2126f*p.red+.7152f*p.green+.0722f*p.blue)/max;}
template<class P> void filter(const P* src, std::ptrdiff_t stride, P* dst, std::ptrdiff_t outStride, int w, int h, float max, Settings s) {
 auto row=[&](int y){return reinterpret_cast<const P*>(reinterpret_cast<const unsigned char*>(src)+y*stride);};
 auto out=[&](int y){return reinterpret_cast<P*>(reinterpret_cast<unsigned char*>(dst)+y*outStride);};
 s.radius=std::clamp(s.radius,1,3);
 const float sigma=.025f+.12f*(1-s.detail); const float inv=1/(2*sigma*sigma);
 for(int y=0;y<h;++y) for(int x=0;x<w;++x){
  const P p=row(y)[x]; auto& d=out(y)[x]; d=p; if(!p.alpha || (s.amount<=0 && s.chroma<=0)) continue;
  const float L=luma(p,max); float sw=0, sy=0, sr=0, sb=0;
  for(int j=-s.radius;j<=s.radius;++j) for(int i=-s.radius;i<=s.radius;++i){
   const auto q=row(std::clamp(y+j,0,h-1))[std::clamp(x+i,0,w-1)];
   if(q.alpha!=p.alpha) continue;
   const float ql=luma(q,max), diff=ql-L;
   const float a=(i*i+j*j)/(float)(s.radius*s.radius);
   const float weight=std::exp(-a-diff*diff*inv);
   sw+=weight; sy+=weight*ql; sr+=weight*(q.red/max-ql); sb+=weight*(q.blue/max-ql);
  }
  if(sw<=0) continue;
  const float mask=1-std::clamp(L/std::max(.001f,s.threshold),0.f,1.f);
  const float zone=(1-s.shadow)+s.shadow*mask;
  const float yl=L+(sy/sw-L)*s.amount*zone;
  const float cr=p.red/max-L, cb=p.blue/max-L;
  const float r=yl+cr+(sr/sw-cr)*s.chroma*zone, b=yl+cb+(sb/sw-cb)*s.chroma*zone;
  const float g=(yl-.2126f*r-.0722f*b)/.7152f;
  auto quant=[&](float v){return std::round(std::clamp(v,0.f,1.f)*max);};
  d.red=quant(r);d.green=quant(g);d.blue=quant(b);
 }
}
}
