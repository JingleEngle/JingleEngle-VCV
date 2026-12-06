// Output limiter checks: untouched below the ceiling, never over it, recovers to exact unity.
#include "../../src/rift/dsp/RiftLimiter.hpp"
#include <cstdio>
#include <cmath>
int main(){
  rift::OutputLimiter L; L.ceiling=8; L.setSampleRate(48000);
  // 1) below ceiling: bit-exact
  int diff=0; for(int i=0;i<480000;i++){float a=7.9f*std::sin(i*0.01f),b=-7.9f*std::cos(i*0.013f),x=a,y=b;L.process(x,y);if(x!=a||y!=b)diff++;}
  printf("below ceiling, changed samples: %d\n",diff);
  // 2) loud burst: never over ceiling, recovers
  float mx=0; for(int i=0;i<48000;i++){float a=(i<24000?25.f:3.f)*std::sin(i*0.05f),b=a*0.7f;L.process(a,b);if(i<24000||1)mx=std::max(mx,std::max(std::fabs(a),std::fabs(b)));}
  printf("loud burst max out: %.6f (ceiling 8)\n",mx);
  for(int i=0;i<96000;i++){float a=3.f*std::sin(i*0.05f),b=a;L.process(a,b);}
  float a=3.f,b=3.f;L.process(a,b); printf("after recovery 3V in -> %.7f out, reduction %.3f dB\n",a,L.reductionDb());
  // 3) random spikes up to 1000V, NaN-free
  mx=0; unsigned s=1; for(int i=0;i<1000000;i++){s=s*1664525u+1013904223u; float v=((s>>8)/16777216.f*2-1)*((s&255)==0?1000.f:6.f),w=-v; L.process(v,w); mx=std::max(mx,std::fabs(v)); if(!std::isfinite(v)) {printf("NaN\n");return 1;}}
  printf("random spikes max out: %.6f\n",mx);
}
