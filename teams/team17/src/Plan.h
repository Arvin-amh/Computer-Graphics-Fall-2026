#pragma once
// Phase 2: a timed plan for one person, built once and then only read.
//
// A plan is a list of segments on the zone clock: walk from a to b, or hold a
// pose (stand, sit, browse a shelf, lift a bag, lie on a bed, or be hidden in
// a car or a cabin seat). update(t) evaluates the segment that contains t, so
// every pose is a function of time alone and F8 simply restarts the clock.
#include "Walker.h"
#include <algorithm>
#include <cstdint>
#include <vector>

namespace team17 {

// Where a person or bag is, so the zone draws it exactly when that place is drawn.
enum Place : uint8_t {
    kLandside, kApron, kFloor0, kStair01, kFloor1, kStair12, kFloor2, kConcourse,
    kCabin0, kCabin1, kCabin2, kCip0, kCip1, kCip2, kCip3, kCip4, kCip5, kHiddenPlace, kPlaceCount
};
inline Place cabinPlace(int stand) { return static_cast<Place>(kCabin0 + stand); }
inline Place cipPlace(int floor) { return static_cast<Place>(kCip0 + floor); }

struct Waypoint { glm::vec3 p; Place place; float speed = 1.3f; };

struct Segment {
    float t0 = 0, t1 = 0;
    glm::vec3 a{0}, b{0};
    float facing = 0;      // hold: heading (deg)
    float dist0 = 0;       // distance walked when the segment starts (leg phase)
    Pose::Kind kind = Pose::kWalk;
    Place place = kHiddenPlace;
    bool suitcase = false;
    uint8_t anim = 0;      // 0 still, 1 lift loop, 2 browse, 3 sit down a->b, 4 stand up a->b
};

class Plan {
public:
    std::vector<Segment> segs;
    int look = 0;
    float start() const { return segs.empty() ? 0.0f : segs.front().t0; }
    float end() const { return segs.empty() ? 0.0f : segs.back().t1; }

    static float headingOf(glm::vec3 d) { return std::atan2(d.x, d.z) * 180.0f / kPi; }
    static float angleLerp(float a, float b, float s) {
        const float d = std::fmod(b - a + 540.0f, 360.0f) - 180.0f;
        return a + d * s;
    }

    // Pose at time t; false when the plan is not running.
    bool at(float t, Pose& q, Place& place) const {
        if (segs.empty() || t < segs.front().t0 || t >= segs.back().t1) return false;
        const auto it = std::upper_bound(segs.begin(), segs.end(), t, [](float v, const Segment& s) { return v < s.t1; });
        const size_t i = static_cast<size_t>(it - segs.begin());
        const Segment& s = segs[i];
        place = s.place;
        q = Pose{};
        q.look = look;
        q.suitcase = s.suitcase;
        q.kind = s.kind;
        const float u = s.t1 > s.t0 ? std::clamp((t - s.t0) / (s.t1 - s.t0), 0.0f, 1.0f) : 1.0f;
        if (s.kind == Pose::kWalk) {
            const glm::vec3 d = s.b - s.a;
            const float length = glm::length(glm::vec2(d.x, d.z)) + std::abs(d.y) * .0f;
            q.p = s.a + d * u;
            float h = headingOf(d);
            // Within kBlend of a corner the body turns half-way into the next leg.
            constexpr float kBlend = .45f;
            const float along = length * u, toEnd = length - along;
            if (toEnd < kBlend && i + 1 < segs.size() && segs[i + 1].kind == Pose::kWalk)
                h = angleLerp(h, headingOf(segs[i + 1].b - segs[i + 1].a), .5f * (1 - toEnd / kBlend));
            else if (along < kBlend && i > 0 && segs[i - 1].kind == Pose::kWalk)
                h = angleLerp(headingOf(segs[i - 1].b - segs[i - 1].a), h, .5f + .5f * along / kBlend);
            q.heading = h;
            q.phase = motion::kTwoPi * (s.dist0 + glm::length(d) * u) / Walker::kStride;
            return true;
        }
        q.heading = s.facing;
        q.p = s.a;
        const float held = t - s.t0;
        // Turn from the incoming walking direction to the facing in the first 0.5 s.
        if (i > 0 && segs[i - 1].kind == Pose::kWalk && s.anim < 3) {
            const glm::vec3 d = segs[i - 1].b - segs[i - 1].a;
            if (glm::length(d) > .01f) q.heading = angleLerp(headingOf(d), s.facing, motion::smoothstep(held / .5f));
        }
        switch (s.anim) {
        case 1: q.lift = .5f - .5f * std::cos(motion::kTwoPi * held / 1.6f); break;
        case 2: q.lift = .5f + .5f * std::sin(motion::kTwoPi * held / 5.0f); break;
        case 3: { const float e = motion::smoothstep(u); q.p = s.a + (s.b - s.a) * e; q.lift = e; break; }  // sit / lie down
        case 4: { const float e = motion::smoothstep(u); q.p = s.a + (s.b - s.a) * e; q.lift = 1 - e; break; }
        default: q.lift = s.kind == Pose::kSit || s.kind == Pose::kLie ? 1.0f : 0.0f;
        }
        return true;
    }
};

// Builds a plan forwards from a start time and position.
class PlanBuilder {
public:
    PlanBuilder(Plan& plan, float t, glm::vec3 p, Place place, bool suitcase = false)
        : t(t), p(p), place(place), suitcase(suitcase), plan_(plan) {}
    float t; glm::vec3 p; Place place; bool suitcase; float walked = 0;

    static float duration(glm::vec3 from, const std::vector<Waypoint>& path) {
        float d = 0;
        for (const auto& w : path) { d += glm::length(w.p - from) / w.speed; from = w.p; }
        return d;
    }
    PlanBuilder& walk(const Waypoint& w) {
        const float len = glm::length(w.p - p);
        if (len < 1e-4f) { place = w.place; return *this; }
        Segment s; s.t0 = t; s.t1 = t + len / w.speed; s.a = p; s.b = w.p; s.kind = Pose::kWalk;
        // A segment belongs to the place it starts in, except when it enters a
        // stair (then it is already on the stair).
        s.place = w.place == kStair01 || w.place == kStair12 ? w.place : place;
        s.suitcase = suitcase; s.dist0 = walked;
        plan_.segs.push_back(s);
        walked += len; t = s.t1; p = w.p; place = w.place;
        return *this;
    }
    PlanBuilder& walk(const std::vector<Waypoint>& path) { for (const auto& w : path) walk(w); return *this; }
    // Walk through points at this pace; stairs (a rise of more than 0.5 m) at 55 %.
    PlanBuilder& go(const std::vector<glm::vec3>& path, float pace) {
        for (const auto& q : path) walk(Waypoint{q, kHiddenPlace, std::abs(q.y - p.y) > .5f ? pace * .55f : pace});
        return *this;
    }
    PlanBuilder& hold(float seconds, Pose::Kind kind, float facing, uint8_t anim = 0) {
        if (seconds <= 1e-3f) return *this;
        Segment s; s.t0 = t; s.t1 = t + seconds; s.a = s.b = p; s.facing = facing; s.kind = kind;
        s.place = place; s.suitcase = suitcase; s.anim = anim;
        plan_.segs.push_back(s); t = s.t1;
        return *this;
    }
    PlanBuilder& until(float time, Pose::Kind kind, float facing, uint8_t anim = 0) { return hold(time - t, kind, facing, anim); }
    // Sit down onto a seat whose top is hipY (the hip joint goes there), stay until
    // 'leave', stand up back to the current spot.
    PlanBuilder& sit(glm::vec3 seat, float facing, float leave) {
        const glm::vec3 stand = p, down{seat.x, seat.y - Walker::kHip, seat.z};
        const float rest = leave - t - 1.6f;
        if (rest < .5f) return *this;
        push(stand, down, .8f, Pose::kSit, facing, 3);
        push(down, down, rest, Pose::kSit, facing, 0);
        push(down, stand, .8f, Pose::kSit, facing, 4);
        return *this;
    }
    PlanBuilder& lie(glm::vec3 feet, float heading, float leave) {
        const glm::vec3 stand = p;
        const float rest = leave - t - .4f;
        if (rest < 2.5f) return *this;
        push(stand, feet, 1.0f, Pose::kLie, heading, 3);
        push(feet, feet, rest - 1.6f, Pose::kLie, heading, 0);
        push(feet, stand, 1.0f, Pose::kLie, heading, 4);
        return *this;
    }
    PlanBuilder& hide(float time, Place where = kHiddenPlace) {
        if (time - t <= 1e-3f) return *this;
        Segment s; s.t0 = t; s.t1 = time; s.a = s.b = p; s.kind = Pose::kHidden; s.place = where;
        plan_.segs.push_back(s); t = time;
        return *this;
    }
    PlanBuilder& jump(glm::vec3 to, Place where) { p = to; place = where; return *this; }

private:
    Plan& plan_;
    void push(glm::vec3 a, glm::vec3 b, float seconds, Pose::Kind kind, float facing, uint8_t anim) {
        Segment s; s.t0 = t; s.t1 = t + seconds; s.a = a; s.b = b; s.facing = facing; s.kind = kind;
        s.place = place; s.suitcase = false; s.anim = anim;
        plan_.segs.push_back(s); t = s.t1;
    }
};

} // namespace team17
