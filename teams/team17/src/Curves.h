#pragma once
// Phase 2 curves: cubic Bezier segments evaluated with our own Bernstein
// polynomials and de Casteljau construction, closed paths made of segments,
// an arc-length table for constant-speed motion, and Catmull-Rom splines
// converted to Bezier form. Pure maths (glm vectors only), no OpenGL.
#include <glm/glm.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace team17::curves {

// Ratio of handle length to radius for a quarter circle drawn with one
// cubic: k = 4/3 * (sqrt(2) - 1). The midpoint then lies exactly on the circle.
constexpr float kQuarterCircle = 0.5522847498f;

struct CubicBezier {
    std::array<glm::vec3, 4> p{};  // P0, P1, P2, P3

    // B(t) = (1-t)^3 P0 + 3t(1-t)^2 P1 + 3t^2(1-t) P2 + t^3 P3
    glm::vec3 point(float t) const {
        const float s = 1.0f - t;
        return (s * s * s) * p[0] + (3.0f * t * s * s) * p[1] + (3.0f * t * t * s) * p[2] + (t * t * t) * p[3];
    }
    // B'(t) = 3(1-t)^2 (P1-P0) + 6t(1-t) (P2-P1) + 3t^2 (P3-P2)
    glm::vec3 derivative(float t) const {
        const float s = 1.0f - t;
        return (3.0f * s * s) * (p[1] - p[0]) + (6.0f * t * s) * (p[2] - p[1]) + (3.0f * t * t) * (p[3] - p[2]);
    }
    // de Casteljau: three rounds of linear interpolation. levels[0] holds the
    // three points of round 1, levels[1] two points, levels[2] the point B(t).
    struct Construction { std::array<glm::vec3, 3> first; std::array<glm::vec3, 2> second; glm::vec3 point; };
    Construction deCasteljau(float t) const {
        Construction c{};
        for (int i = 0; i < 3; ++i) c.first[i] = glm::mix(p[i], p[i + 1], t);
        for (int i = 0; i < 2; ++i) c.second[i] = glm::mix(c.first[i], c.first[i + 1], t);
        c.point = glm::mix(c.second[0], c.second[1], t);
        return c;
    }
};

// A chain of cubic segments. Global parameter u runs from 0 to segments();
// segment i covers [i, i+1]. A closed path wraps around.
class BezierPath {
public:
    static constexpr int kSamplesPerSegment = 64;  // arc-length table resolution

    BezierPath() = default;
    BezierPath(std::vector<CubicBezier> segments, bool closed) : segments_(std::move(segments)), closed_(closed) {
        buildTable();
    }

    // Catmull-Rom through points Q_i: the segment Q_i -> Q_(i+1) has Bezier
    // controls P0 = Q_i, P1 = Q_i + (Q_(i+1) - Q_(i-1)) / 6,
    // P2 = Q_(i+1) - (Q_(i+2) - Q_i) / 6, P3 = Q_(i+1). The tangent at Q_i is
    // (Q_(i+1) - Q_(i-1)) / 2 on both sides, so the joints are C1.
    static BezierPath catmullRom(const std::vector<glm::vec3>& q, bool closed) {
        const int n = static_cast<int>(q.size());
        auto at = [&](int i) { return closed ? q[(i % n + n) % n] : q[std::clamp(i, 0, n - 1)]; };
        std::vector<CubicBezier> segs;
        for (int i = 0; i < (closed ? n : n - 1); ++i)
            segs.push_back({{at(i), at(i) + (at(i + 1) - at(i - 1)) / 6.0f, at(i + 1) - (at(i + 2) - at(i)) / 6.0f, at(i + 1)}});
        return BezierPath(segs, closed);
    }

    int segments() const { return static_cast<int>(segments_.size()); }
    const CubicBezier& segment(int i) const { return segments_[i]; }
    float length() const { return cumulative_.empty() ? 0.0f : cumulative_.back(); }
    bool closed() const { return closed_; }

    struct Sample { glm::vec3 position, tangent; };  // tangent = dB/du (not normalised)

    Sample atParameter(float u) const {
        const float n = static_cast<float>(segments());
        u = closed_ ? u - n * std::floor(u / n) : std::clamp(u, 0.0f, n);
        const int i = std::min(static_cast<int>(u), segments() - 1);
        const float t = u - static_cast<float>(i);
        return {segments_[i].point(t), segments_[i].derivative(t)};
    }
    // Arc length -> parameter, from the table (binary search, then linear
    // interpolation between two samples). Equal steps in s are equal metres.
    float parameterAt(float s) const {
        const float total = length();
        s = closed_ ? s - total * std::floor(s / total) : std::clamp(s, 0.0f, total);
        const auto hi = std::lower_bound(cumulative_.begin(), cumulative_.end(), s);
        const size_t k = std::clamp<size_t>(hi - cumulative_.begin(), 1, cumulative_.size() - 1);
        const float a = cumulative_[k - 1], b = cumulative_[k];
        const float f = b > a ? (s - a) / (b - a) : 0.0f;
        return (static_cast<float>(k - 1) + f) / kSamplesPerSegment;
    }
    Sample atDistance(float s) const { return atParameter(parameterAt(s)); }
    // Parameter -> arc length, the inverse lookup in the same table.
    float distanceAt(float u) const {
        const float n = static_cast<float>(segments());
        u = closed_ ? u - n * std::floor(u / n) : std::clamp(u, 0.0f, n);
        const float k = u * kSamplesPerSegment;
        const size_t i = std::min(static_cast<size_t>(k), cumulative_.size() - 2);
        return glm::mix(cumulative_[i], cumulative_[i + 1], k - static_cast<float>(i));
    }

    // C1 check at the joint after segment i: position gap |P3_i - P0_j| and
    // handle gap |(P3 - P2)_i - (P1 - P0)_j|, both 0 for an exact C1 joint.
    std::array<float, 2> jointError(int i) const {
        const CubicBezier& a = segments_[i];
        const CubicBezier& b = segments_[(i + 1) % segments()];
        return {glm::length(a.p[3] - b.p[0]), glm::length((a.p[3] - a.p[2]) - (b.p[1] - b.p[0]))};
    }

private:
    std::vector<CubicBezier> segments_;
    std::vector<float> cumulative_;  // arc length at u = k / kSamplesPerSegment
    bool closed_ = false;

    void buildTable() {
        cumulative_.assign(1, 0.0f);
        glm::vec3 previous = segments_.front().p[0];
        for (const CubicBezier& seg : segments_)
            for (int k = 1; k <= kSamplesPerSegment; ++k) {
                const glm::vec3 next = seg.point(static_cast<float>(k) / kSamplesPerSegment);
                cumulative_.push_back(cumulative_.back() + glm::length(next - previous));
                previous = next;
            }
    }
};

// Heading in degrees for glRotatef(yaw, 0, 1, 0) so that a model whose nose
// points along +z faces the direction d: Ry(yaw) (0,0,1) = (sin yaw, 0, cos yaw).
inline float headingDegrees(glm::vec3 d) { return glm::degrees(std::atan2(d.x, d.z)); }

}  // namespace team17::curves
