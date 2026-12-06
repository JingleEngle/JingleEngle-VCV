// bench_plateau: the same benchmark driving stock Valley Plateau (Dattorro.cpp)
// for comparison. Build with -I<ValleyRackFree/src>. Original header:
// bench: CPU cost per sample of Rift's audio path as the module drives it
// (knob/CV mapping every sample + bend push every 16 samples + DSP).
// Usage: ./bench   (prints ns/sample and % of one core at 48 kHz)
#include "Plateau/Dattorro.hpp"
#include "../../src/rift/dsp/RiftBends.hpp"
#include <chrono>
#include <cstdio>
#include <random>
#include <cstdlib>
#include <vector>
using namespace rift;   // (only for NUM_BENDS)

static float clampf(float x, float a, float b) { return x < a ? a : (x > b ? b : x); }
static float rescale(float x, float a, float b, float c, float d) { return c + (x - a) / (b - a) * (d - c); }

struct Sim {
    Dattorro rev{192000, 16, 4.0};
    // "knobs" and CV, as in Rift::getParameters()
    float p[16] = {1, 0.5f, 0.02f, 10, 10, 0.7f, 10, 0.8f, 10, 10, 0.3f, 0.5f, 4};
    float cv[16] = {0};
    float bends[NUM_BENDS];
    int bendCounter = 0;
    bool worst = getenv("WORST") != nullptr;
    double ph = 0;
    Sim() { rev.setSampleRate(48000); }
    void step(float inL, float inR) {
        float preDelay = p[2] + 0.5f * (std::pow(2.f, cv[0] * 0.1f) - 1.f);
        float size = cv[1] * 0.1f + p[5]; size *= size; size = rescale(size, 0, 1, 0.01f, 4.f); size = clampf(size, 0.01f, 4.f);
        float diffusion = clampf(cv[2] + p[6], 0, 10);
        float decay = rescale(cv[3], 0, 10, 0.1f, 0.999f) + p[7]; decay = clampf(decay, 0.1f, 0.9999f); decay = 1 - decay; decay = 1 - decay * decay;
        float inLo = 10 - clampf(cv[4] + p[3] + 5, 0, 10), inHi = clampf(cv[5] + p[4] + 5, 0, 10);
        float vLo = 10 - clampf(cv[6] + p[8] + 5, 0, 10), vHi = clampf(cv[7] + p[9] + 5, 0, 10);
        float ms = clampf(cv[8] * 0.1f + p[10], 0, 1); ms = ms * ms * 99 + 1;
        float sh = clampf(rescale(cv[9] * 0.1f + p[11], 0, 1, 0.001f, 0.999f), 0.001f, 0.999f);
        float md = clampf(rescale(cv[10], 0, 10, 0, 16) + p[12], 0, 16);
        // exactly the calls Plateau::process() makes every sample
        rev.setTimeScale(size); rev.setPreDelay(clampf(preDelay, 0, 1));
        rev.setInputFilterLowCutoffPitch(inLo); rev.setInputFilterHighCutoffPitch(inHi);
        rev.enableInputDiffusion(true); rev.setDecay(decay); rev.setTankDiffusion(diffusion);
        rev.setTankFilterLowCutFrequency(vLo); rev.setTankFilterHighCutFrequency(vHi);
        rev.setTankModSpeed(ms); rev.setTankModDepth(md); rev.setTankModShape(sh);
        rev.process(inL * 0.1, inR * 0.1);
    }
};

int main() {
    Sim s;
    std::mt19937 rng(1); std::uniform_real_distribution<float> u(-5, 5);
    const int N = getenv("BENCH_N") ? atoi(getenv("BENCH_N")) : 48000 * 20;
    std::vector<float> in(N); for (auto& x : in) x = u(rng);
    double sink = 0;
    for (int i = 0; i < 48000; ++i) s.step(in[i], in[i]);   // warm-up
    auto t0 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i) { s.step(in[i], in[i]); sink += s.rev.getLeftOutput(); }
    auto t1 = std::chrono::high_resolution_clock::now();
    double ns = std::chrono::duration<double, std::nano>(t1 - t0).count() / N;
    printf("%.1f ns/sample  =  %.2f%% of one core at 48 kHz   (sink %g)\n", ns, ns * 48000 / 1e7, sink);
}
