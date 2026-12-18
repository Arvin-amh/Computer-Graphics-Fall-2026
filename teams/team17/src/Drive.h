#pragma once
// Phase 2: vehicle paths and eased driving.
//
// A Path is a polyline (lines, circular arcs and cubic Bezier pieces sampled
// densely, each point with its own height) measured by ground arc length s. A vehicle's
// position is path.at(s(t)); its heading is the path tangent.
//
// Eased drive from s0 to s1 in time T: the speed ramps up with smoothstep over
// tauIn seconds, cruises, and ramps down over tauOut seconds:
//   v(u) = V S(u / a)       for u < a        (S = smoothstep, a = tauIn / T)
//   v(u) = V                in the middle
//   v(u) = V S((1 - u) / b) for u > 1 - b    (b = tauOut / T)
// Each ramp covers half the distance a constant speed would (the integral of
// S over [0, 1] is 1/2), so V = 1 / (1 - a/2 - b/2) and the position is the
// integral of v: g(u) = V a I(u / a) on the first ramp, with I(x) = x^3 - x^4 / 2.
#include "AirportGeometry.h"
#include "Motion.h"
#include <algorithm>
#include <vector>

namespace team17 {

class Path {
public:
    std::vector<glm::vec3> pts;   // x, height, z
    std::vector<float> cum;       // arc length in the ground plane

    Path& start(glm::vec3 p) { pts.assign(1, p); return *this; }
    Path& to(glm::vec2 p) { add({p.x, pts.back().y, p.y}); return *this; }
    Path& to(glm::vec3 p) { add(p); return *this; }
    // Arc about c from angle a0 to a1 (degrees, x = cx + r cos a, z = cz + r sin a), at the current height.
    Path& arc(glm::vec2 c, float r, float a0, float a1, int n = 0) {
        if (n <= 0) n = std::max(4, static_cast<int>(std::abs(a1 - a0) / 9));
        const float y = pts.back().y;
        for (int i = 0; i <= n; ++i) {
            const float a = (a0 + (a1 - a0) * i / n) * kPi / 180.0f;
            add({c.x + r * std::cos(a), y, c.y + r * std::sin(a)});
        }
        return *this;
    }
    // Cubic Bezier from the current point; the height goes linearly to endY.
    Path& bezier(glm::vec2 c1, glm::vec2 c2, glm::vec2 e, float endY = -1, int n = 14) {
        const glm::vec3 b0 = pts.back();
        const glm::vec2 b{b0.x, b0.z};
        const float y1 = endY < 0 ? b0.y : endY;
        for (int i = 1; i <= n; ++i) {
            const float t = static_cast<float>(i) / n, u = 1 - t;
            const glm::vec2 q = u * u * u * b + 3 * u * u * t * c1 + 3 * u * t * t * c2 + t * t * t * e;
            add({q.x, b0.y + (y1 - b0.y) * t, q.y});
        }
        return *this;
    }
    Path& finish() {
        cum.assign(pts.size(), 0.0f);
        for (size_t i = 1; i < pts.size(); ++i) cum[i] = cum[i - 1] + flat(pts[i] - pts[i - 1]);
        return *this;
    }
    float length() const { return cum.empty() ? 0.0f : cum.back(); }
    glm::vec3 at(float s) const {
        if (pts.size() < 2) return pts.empty() ? glm::vec3(0) : pts[0];
        s = std::clamp(s, 0.0f, length());
        const size_t i = segment(s);
        const float len = cum[i + 1] - cum[i];
        return pts[i] + (pts[i + 1] - pts[i]) * (len > 0 ? (s - cum[i]) / len : 0.0f);
    }
    // Tangent over a 1 m window, so headings turn smoothly through the samples.
    glm::vec2 dir(float s) const {
        const glm::vec3 d3 = at(std::min(length(), s + .5f)) - at(std::max(0.0f, s - .5f));
        const glm::vec2 d{d3.x, d3.z};
        return glm::length(d) > 1e-5f ? glm::normalize(d) : glm::vec2(0, 1);
    }
    float heading(float s) const { const glm::vec2 d = dir(s); return std::atan2(d.x, d.y) * 180.0f / kPi; }
    // Signed turning rate (rad per m) over a 2 m window; positive turns left.
    float curvature(float s) const {
        const glm::vec2 a = dir(std::max(0.0f, s - 1.0f)), b = dir(std::min(length(), s + 1.0f));
        const float span = std::min(length(), s + 1.0f) - std::max(0.0f, s - 1.0f);
        return span > 0 ? std::atan2(a.x * b.y - a.y * b.x, glm::dot(a, b)) / span : 0.0f;
    }
    float project(glm::vec2 p) const {
        float best = 1e9f, sBest = 0;
        for (size_t i = 0; i + 1 < pts.size(); ++i) {
            const glm::vec2 a{pts[i].x, pts[i].z}, d = glm::vec2(pts[i + 1].x, pts[i + 1].z) - a;
            const float L2 = glm::dot(d, d);
            const float u = L2 > 0 ? std::clamp(glm::dot(p - a, d) / L2, 0.0f, 1.0f) : 0.0f;
            const float dist = glm::length(a + d * u - p);
            if (dist < best) { best = dist; sBest = cum[i] + u * std::sqrt(L2); }
        }
        return sBest;
    }
    // Append another path that starts where this one ends.
    Path& append(const Path& o) { for (size_t i = 1; i < o.pts.size(); ++i) add(o.pts[i]); return *this; }

private:
    static float flat(glm::vec3 d) { return std::sqrt(d.x * d.x + d.z * d.z); }
    void add(glm::vec3 p) { if (pts.empty() || flat(p - pts.back()) > 1e-4f) pts.push_back(p); }
    size_t segment(float s) const {
        const auto it = std::upper_bound(cum.begin(), cum.end(), s);
        return std::min(static_cast<size_t>(std::max<ptrdiff_t>(0, it - cum.begin() - 1)), pts.size() - 2);
    }
};

// One eased drive (or a stop when s0 == s1) on the zone clock.
struct Leg {
    float t0 = 0, t1 = 0, s0 = 0, s1 = 0, tauIn = 0, tauOut = 0;
    static Leg drive(float t0, float s0, float s1, float speed, float tauIn, float tauOut) {
        Leg l; l.t0 = t0; l.s0 = s0; l.s1 = s1; l.tauIn = tauIn; l.tauOut = tauOut;
        l.t1 = t0 + std::abs(s1 - s0) / speed + .5f * (tauIn + tauOut);
        return l;
    }
    static Leg stop(float t0, float t1, float s) { Leg l; l.t0 = t0; l.t1 = t1; l.s0 = l.s1 = s; return l; }
    float position(float t) const {
        if (t1 <= t0 || s0 == s1) return s1;
        const float T = t1 - t0, u = std::clamp((t - t0) / T, 0.0f, 1.0f);
        const float a = tauIn / T, b = tauOut / T, V = 1.0f / (1.0f - .5f * a - .5f * b);
        auto I = [](float x) { return x * x * x - .5f * x * x * x * x; };
        float g;
        if (a > 0 && u < a) g = V * a * I(u / a);
        else if (b > 0 && u > 1 - b) g = 1 - V * b * I((1 - u) / b);
        else g = V * (.5f * a + u - a);
        return s0 + (s1 - s0) * g;
    }
};

// A sequence of legs; s(t) holds the last value after the end.
struct Track {
    std::vector<Leg> legs;
    float start() const { return legs.empty() ? 0.0f : legs.front().t0; }
    float end() const { return legs.empty() ? 0.0f : legs.back().t1; }
    float sAt(float t) const {
        if (legs.empty()) return 0;
        if (t <= legs.front().t0) return legs.front().s0;
        const auto it = std::upper_bound(legs.begin(), legs.end(), t, [](float v, const Leg& l) { return v < l.t1; });
        if (it == legs.end()) return legs.back().s1;
        return it->position(t);
    }
    Track& begin(float t, float s) { legs.assign(1, Leg::stop(t, t, s)); return *this; }
    Track& drive(float s1, float speed, float tauIn, float tauOut) {
        const float t0 = legs.empty() ? 0.0f : end(), s0 = legs.empty() ? 0.0f : legs.back().s1;
        legs.push_back(Leg::drive(t0, s0, s1, speed, tauIn, tauOut));
        return *this;
    }
    Track& wait(float until) {
        if (!legs.empty() && until > end()) legs.push_back(Leg::stop(end(), until, legs.back().s1));
        return *this;
    }
};

} // namespace team17
