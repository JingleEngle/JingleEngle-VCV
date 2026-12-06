// Rift output limiter: a dynamic, stereo-linked level rider.
//
// Rather than chopping peaks off, it follows the level and turns the volume
// down smoothly as the signal approaches the ceiling, then lets it back up:
//
//  * Detector: stereo-linked peak follower, attack ~1 ms, release ~250 ms.
//  * Gain curve: soft knee. Unity below (ceiling - 6 dB), easing into
//    full limiting at (ceiling - 3 dB); louder signals are held there,
//    leaving 3 dB of headroom for transients the 1 ms attack can't catch.
//  * Safety: a smooth saturator above 90 % of the ceiling rounds off any
//    fast transient that still gets through, so the output never passes
//    the ceiling. It only acts on those rare overs.
//  * No lookahead, so no added delay; the dry path stays aligned with Plateau.
//    Below (ceiling - 6 dB) the output is bit-identical to the input.
#pragma once
#include <cmath>
#include <algorithm>

namespace rift {

struct OutputLimiter {
    float ceiling = 8.f;                    // volts
    float attackMs = 1.f, releaseMs = 250.f;
    static constexpr float kKneeLowDb = -6.f;   // limiting starts here (rel. to ceiling)
    static constexpr float kTargetDb = -3.f;    // steady-state output level for loud input
    static constexpr float kSafety = 0.9f;      // saturator starts at 90 % of the ceiling

    void setSampleRate(float fs) {
        attackKeep = std::exp(-1.f / (attackMs * 0.001f * fs));
        releaseKeep = std::exp(-1.f / (releaseMs * 0.001f * fs));
    }
    void reset() { env = 0.f; gainDb = 0.f; }

    // Processes one stereo frame in place.
    void process(float& l, float& r) {
        const float peak = std::max(std::fabs(l), std::fabs(r));
        env = peak > env ? peak + (env - peak) * attackKeep : peak + (env - peak) * releaseKeep;

        if (env <= ceiling * kKneeLowLin) {
            gainDb = 0.f;
            if (peak <= ceiling * kSafety) return;        // the common case: untouched
        } else {
            // level relative to the ceiling, in dB
            const float x = 20.f * std::log10(env / ceiling);
            // soft knee: output level y(x) eases from y = x at kKneeLowDb
            // to a flat y = kTargetDb (quadratic blend, slope 1 -> 0)
            const float w = kTargetDb - kKneeLowDb;           // 3 dB
            float y;
            if (x >= kKneeLowDb + 2.f * w) y = kTargetDb;
            else { const float t = x - kKneeLowDb; y = x - t * t / (4.f * w); }
            gainDb = y - x;                                    // <= 0
            const float g = std::pow(10.f, gainDb * 0.05f);
            l *= g; r *= g;
        }
        l = safety(l); r = safety(r);
    }
    float reductionDb() const { return -gainDb; }
    bool active() const { return gainDb < 0.f; }

private:
    static constexpr float kKneeLowLin = 0.50118723f;      // 10^(-6/20)
    float env = 0.f, gainDb = 0.f, attackKeep = 0.98f, releaseKeep = 0.9999f;
    // Unity below 0.9 C, then a tanh curve that approaches C but never reaches it.
    float safety(float v) const {
        const float k = ceiling * kSafety, a = std::fabs(v);
        if (a <= k) return v;
        const float span = ceiling - k;
        const float o = k + span * std::tanh((a - k) / span);
        return v < 0.f ? -o : o;
    }
};

}  // namespace rift
