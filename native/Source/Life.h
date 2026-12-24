#pragma once
// LIFE: per-hit variation for drum voices. C++17, no dependencies, no allocation, no locks.
// Stateless: the same song position, note and seed always give the same hit.
// machine: the small differences of an analog circuit. groove: adds two-bar accents and level drift.
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace dvd {

enum class LifeMode { machine, groove };

// What one hit should do. The defaults leave the sound untouched.
struct LifeHit {
    float db = 0;       // level change
    float cents = 0;    // pitch change
    float decay = 1;    // factor for decay and hold time
    float tilt = 0;     // treble change, see LifeTone
    float offset = 0;   // seconds to skip at the start of the sample or oscillator. Not a delay.

    float gain() const { return std::pow(10.f, db / 20); }
    double pitchRatio() const { return std::exp2(cents / 1200.); }
};

struct LifeSettings {
    LifeMode mode = LifeMode::machine;
    float amount = .4f;       // 0..1, 0 = off
    float drift = .05f;       // 0..1, slow movement, .05 is neutral
    float memoryMs = 180;     // how long the previous hit still matters, 20..1000
    uint32_t seed = 4287;
};

// Where the hit falls.
struct LifePlace {
    double bar = 0;           // position in bars, fraction included
    double beatsPerBar = 4;   // in quarter notes: 4/4 = 4, 6/8 = 3
    bool synced = false;      // host is running
    int64_t hit = 0;          // running hit number, used only while not synced
    double gapMs = 1e9;       // time since the previous hit of this voice
};

namespace life {
inline uint32_t mix(uint32_t h) {
    h = (h ^ (h >> 16)) * 0x7feb352du;
    h = (h ^ (h >> 15)) * 0x846ca68bu;
    return h ^ (h >> 16);
}
// -1..1, fixed for each seed, place and lane.
inline float noise(uint32_t seed, int64_t place, int lane) {
    const uint32_t h = mix(mix(seed + 0x9e3779b9u * uint32_t(place)) + 0x85ebca6bu * uint32_t(lane + 1));
    return float(h & 0xffffffu) / 8388607.5f - 1;
}
// One new target per bar, joined smoothly.
inline float slow(uint32_t seed, double bar, int lane) {
    const double base = std::floor(bar);
    float f = float(bar - base);
    f = f * f * (3 - 2 * f);
    const float a = noise(seed, int64_t(base), lane), b = noise(seed, int64_t(base) + 1, lane);
    return a + f * (b - a);
}
inline float accentAt(int64_t sixteenth, int perBar) {
    const int64_t bar = sixteenth >= 0 ? sixteenth / perBar : -((perBar - 1 - sixteenth) / perBar);
    const int s = int(sixteenth - bar * perBar), beat = s / 4, sub = s % 4;
    float a = sub == 0 ? (beat % 2 ? 1.4f : 1.f) : sub == 2 ? .2f : -1.1f;
    if (sub == 3 && beat % 2) a += .3f;
    if ((bar & 1) && s >= perBar - 4 && sub) a += .35f;
    return a;
}
// Two-bar dynamics: strong beats, light in-between sixteenths, small lift at the turn.
inline float accent(double bar, double beats) {
    const int perBar = std::max(1, int(std::lround(beats * 4)));
    const double pos = bar * perBar, base = std::floor(pos);
    const float f = float(pos - base);
    const float a = accentAt(int64_t(base), perBar), b = accentAt(int64_t(base) + 1, perBar);
    return a + f * (b - a);
}
} // namespace life

// voice: any number that tells your sounds apart, for example the MIDI note or pad.
inline LifeHit makeLife(const LifeSettings& s, const LifePlace& p, int voice) {
    LifeHit g;
    const float amount = std::clamp(s.amount, 0.f, 1.f);
    if (amount <= 0) return g;
    // Synced hits are identified by a 1/96 beat tick.
    const int64_t place = p.synced ? int64_t(std::llround(p.bar * p.beatsPerBar * 96)) : p.hit;
    const uint32_t own = s.seed + uint32_t(voice + 1) * 7919u;
    const auto n = [&](int lane) { return life::noise(own, place, lane); };
    const auto d = [&](int lane) { return life::slow(s.seed, p.bar, lane); };
    const float dense = float(std::exp(-std::max(0., p.gapMs) / std::max(20.f, s.memoryMs)));
    const float wander = s.drift < .05f ? s.drift * 20 : 1 + 4 * (s.drift - .05f) / .95f;

    if (s.mode == LifeMode::machine) {
        // No accents and no level drift. A hit into a tail that still rings varies more,
        // because old and new signal add up or cancel.
        const float meet = dense * n(5);
        g.db = amount * (.9f * n(0) + 1.f * meet);
        g.cents = amount * (4 * n(1) + 3 * wander * d(9));
        g.decay = std::clamp(float(std::exp(amount * (.07f * n(2) + .03f * wander * d(10)))), .35f, 2.2f);
        g.tilt = std::clamp(amount * (.16f * n(3) + .08f * meet + .04f * wander * d(11)), -.6f, .6f);
        g.offset = amount * .0005f * (1 + n(4));
        return g;
    }
    const float acc = p.synced ? life::accent(p.bar, p.beatsPerBar) : 0.f;
    g.db = amount * (2.25f * acc + 1.4f * d(8) + 1.f * n(0) - .8f * dense);
    g.cents = amount * (8 * wander * d(9) + 7 * n(1));
    g.decay = std::clamp(float(std::exp(amount * (.24f * wander * d(10) + .18f * n(2) - .15f * dense))), .35f, 2.2f);
    g.tilt = std::clamp(amount * (.12f * acc + .16f * wander * d(11) + .3f * n(3) - .12f * dense), -.6f, .6f);
    g.offset = amount * .0005f * (1 + n(4));
    return g;
}

// One per voice. Start it at note on, then run every sample through it.
struct LifeTone {
    float tilt = 0, state = 0, k = 1;
    void start(const LifeHit& hit, double sampleRate) {
        tilt = hit.tilt;
        state = 0;
        k = std::min(1.f, float(18850 / sampleRate));
    }
    float process(float x) {
        if (tilt == 0) return x;
        state += k * (x - state);
        return x + tilt * (x - state);
    }
};

} // namespace dvd
