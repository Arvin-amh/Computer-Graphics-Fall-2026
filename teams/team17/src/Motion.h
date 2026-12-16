#pragma once
// Phase 2 timing tools: easing, eased transitions, periodic motion and
// keyframes read from a text file. Pure maths, no OpenGL.
#include <algorithm>
#include <cmath>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace team17::motion {

constexpr float kTwoPi = 6.28318530717958647692f;

inline float clamp01(float u) { return std::clamp(u, 0.0f, 1.0f); }
inline float lerp(float a, float b, float s) { return a + (b - a) * s; }

// Smoothstep easing s(u) = u^2 (3 - 2u) on u = (t - t0) / D, clamped to [0, 1].
// Its slope s'(u) = 6u(1 - u) is 0 at u = 0 and at u = 1, so a motion driven
// by it starts from rest and comes to rest: slow in, slow out.
inline float smoothstep(float u) { u = clamp01(u); return u * u * (3.0f - 2.0f * u); }
inline float smoothstepSlope(float u) { u = clamp01(u); return 6.0f * u * (1.0f - u); }

// Periodic motion x(t) = c + A sin(2 pi t / T + phi): centre c, amplitude A,
// period T in seconds and phase phi in radians. fmod keeps float precision
// when the plot has been running for hours.
inline float oscillate(float c, float amplitude, float period, float phase, double t) {
    return c + amplitude * std::sin(kTwoPi * static_cast<float>(std::fmod(t, double(period))) / period + phase);
}

// A value that moves to a new target over a fixed time with smoothstep.
// Re-targeting in the middle starts the new motion from the value it has
// NOW (no jump); the duration shrinks with the remaining distance, so the
// part never moves faster than a full-range transition.
class EasedValue {
public:
    EasedValue(float start, float fullRange, float fullDuration)
        : from_(start), to_(start), range_(fullRange), fullDuration_(fullDuration) {}
    void retarget(float target) {
        from_ = value();
        to_ = target;
        elapsed_ = 0.0f;
        duration_ = std::max(0.05f, fullDuration_ * std::abs(to_ - from_) / range_);
    }
    void update(float dt) { elapsed_ = std::min(elapsed_ + dt, duration_); }
    void snap(float v) { from_ = to_ = v; elapsed_ = duration_ = 1.0f; }
    float value() const { return lerp(from_, to_, smoothstep(elapsed_ / duration_)); }
    float target() const { return to_; }
    bool moving() const { return elapsed_ < duration_; }

private:
    float from_, to_, range_, fullDuration_;
    float elapsed_ = 1.0f, duration_ = 1.0f;
};

// Keyframes (time in seconds, value) that repeat with the period of the last
// key. Between two keys the value is eased with smoothstep, so every key is
// a gentle stop. Loaded once in init(); editing the file changes the motion
// at the next start without compiling.
class Keyframes {
public:
    struct Key { float time, value; };

    // Lines "time value"; '#' starts a comment. Returns false and keeps the
    // fallback keys when the file is missing or has fewer than two keys.
    bool load(const std::string& path, std::vector<Key> fallback) {
        keys_ = std::move(fallback);
        std::ifstream in(path);
        if (!in) return false;
        std::vector<Key> read;
        std::string line;
        while (std::getline(in, line)) {
            line = line.substr(0, line.find('#'));
            std::istringstream fields(line);
            Key k{};
            if (fields >> k.time >> k.value) read.push_back(k);
        }
        std::sort(read.begin(), read.end(), [](Key a, Key b) { return a.time < b.time; });
        if (read.size() < 2 || read.back().time <= read.front().time) return false;
        keys_ = read;
        return true;
    }
    float period() const { return keys_.back().time; }
    const std::vector<Key>& keys() const { return keys_; }

    float sample(double t) const {
        const float p = period();
        float local = static_cast<float>(std::fmod(t, double(p)));
        if (local < 0) local += p;
        if (local <= keys_.front().time) return keys_.front().value;
        for (size_t i = 1; i < keys_.size(); ++i) {
            const Key a = keys_[i - 1], b = keys_[i];
            if (local <= b.time) return lerp(a.value, b.value, smoothstep((local - a.time) / (b.time - a.time)));
        }
        return keys_.back().value;
    }

private:
    std::vector<Key> keys_{{0, 0}, {1, 0}};
};

}  // namespace team17::motion
