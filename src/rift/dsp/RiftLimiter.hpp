// Rift output limiter: stereo-linked peak limiter, no lookahead (so no added
// latency, and the dry path stays sample-aligned with Plateau).
//
//  * Attack is instant: the gain drops on the very sample a peak would pass
//    the ceiling, so |out| <= ceiling always (a true brickwall).
//  * After the last over, the gain holds for `holdMs`, then recovers
//    exponentially with `releaseMs`. Holding stops the gain from wobbling at
//    audio rate on sustained tones (less distortion than a plain clipper).
//  * Below the ceiling, with the gain recovered, the gain is exactly 1.0, so
//    the output is bit-identical to the input.
#pragma once
#include <cmath>
#include <algorithm>

namespace rift {

struct OutputLimiter {
    float ceiling = 8.f;      // volts
    float holdMs = 20.f, releaseMs = 150.f;

    void setSampleRate(float fs) {
        sampleRate = fs;
        holdSamples = (int)(holdMs * 0.001f * fs);
        releaseKeep = std::exp(-1.f / (releaseMs * 0.001f * fs));
    }
    void reset() { red = 0.f; holdCount = 0; }

    // Processes one stereo frame in place. The state is the reduction
    // (1 - gain), which decays multiplicatively, so recovery never stalls on
    // float rounding near 1.0 the way `gain += (1 - gain) * k` does.
    void process(float& l, float& r) {
        const float peak = std::max(std::fabs(l), std::fabs(r));
        float gain = 1.f - red;
        if (peak * gain > ceiling) {
            red = 1.f - ceiling / peak;     // instant attack
            holdCount = holdSamples;
        } else if (red > 0.f) {
            if (holdCount > 0) --holdCount;
            else {
                red *= releaseKeep;
                if (red < 1e-6f) red = 0.f;            // snap back: exact unity
                else if (peak * (1.f - red) > ceiling) red = 1.f - ceiling / peak;
            }
        }
        if (red > 0.f) {
            gain = 1.f - red;
            l *= gain; r *= gain;
            // gain is rounded; keep the brickwall exact
            l = std::min(std::max(l, -ceiling), ceiling);
            r = std::min(std::max(r, -ceiling), ceiling);
        }
    }
    // Gain reduction in dB (0 when idle), for the lamp.
    float reductionDb() const { return red > 0.f ? -20.f * std::log10(1.f - red) : 0.f; }
    bool active() const { return red > 0.f; }

private:
    float sampleRate = 48000.f, red = 0.f, releaseKeep = 0.9999f;
    int holdSamples = 960, holdCount = 0;
};

}  // namespace rift
