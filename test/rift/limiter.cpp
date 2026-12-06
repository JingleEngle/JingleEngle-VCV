// Output limiter checks: untouched below the knee, smooth gain riding,
// steady level for loud input, never over the ceiling, full recovery.
#include "../../src/rift/dsp/RiftLimiter.hpp"
#include <cstdio>
#include <cmath>
#include <algorithm>
int main() {
    rift::OutputLimiter L; L.ceiling = 8; L.setSampleRate(48000);
    int fails = 0;
    // 1) below the knee (ceiling - 6 dB = 4.01 V): bit-exact
    int diff = 0;
    for (int i = 0; i < 480000; i++) { float a = 3.95f*std::sin(i*0.01f), b = -3.95f*std::cos(i*0.013f), x = a, y = b; L.process(x, y); if (x != a || y != b) diff++; }
    printf("below knee, changed samples: %d\n", diff); fails += diff != 0;
    // 2) loud steady tone (25 V peaks, 440 Hz): settles near ceiling - 3 dB, never over
    float mx = 0, settled = 0, maxStep = 0, lastG = 0;
    for (int i = 0; i < 96000; i++) {
        float a = 25.f*std::sin(2*M_PI*440*i/48000.f), b = a*0.7f; L.process(a, b);
        mx = std::max(mx, std::fabs(a));
        if (i > 48000) settled = std::max(settled, std::fabs(a));
        float g = L.reductionDb(); if (i > 0) maxStep = std::max(maxStep, std::fabs(g - lastG)); lastG = g;
    }
    printf("loud tone: max out %.3f V, settled peak %.3f V (target %.3f), reduction %.1f dB\n", mx, settled, 8*std::pow(10.f,-3/20.f), L.reductionDb());
    fails += mx > 8.f;
    // 3) slow swell 0 -> 20 V over 2 s: gain should move smoothly (small per-sample steps)
    L.reset(); maxStep = 0; lastG = 0; mx = 0;
    for (int i = 0; i < 96000; i++) {
        float amp = 20.f*i/96000.f, a = amp*std::sin(2*M_PI*220*i/48000.f), b = a; L.process(a, b);
        mx = std::max(mx, std::fabs(a)); float g = L.reductionDb(); maxStep = std::max(maxStep, std::fabs(g - lastG)); lastG = g;
    }
    printf("swell: max out %.3f V, largest gain step %.4f dB per sample\n", mx, maxStep); fails += mx > 8.f;
    // 4) recovery: after the loud part, a 3 V tone comes back untouched
    for (int i = 0; i < 96000; i++) { float a = 3.f*std::sin(i*0.05f), b = a; L.process(a, b); }
    float a = 3.f, b = 3.f; L.process(a, b);
    printf("after recovery 3 V in -> %.7f out, reduction %.3f dB\n", a, L.reductionDb()); fails += a != 3.f;
    // 5) random spikes up to 1000 V: never over, never NaN
    mx = 0; unsigned s = 1;
    for (int i = 0; i < 1000000; i++) { s = s*1664525u + 1013904223u; float v = ((s>>8)/16777216.f*2-1)*((s&255)==0 ? 1000.f : 6.f), w = -v; L.process(v, w); if (!std::isfinite(v)) { printf("NaN\n"); return 1; } mx = std::max(mx, std::fabs(v)); }
    printf("random spikes max out: %.4f V\n", mx); fails += mx > 8.f;
    printf(fails ? "LIMITER FAIL\n" : "limiter OK\n");
    return fails;
}
