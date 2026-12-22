#pragma once
// Phase 2: the three airliners fly. One mission per stand and cycle:
//   push back -> taxi out behind the follow-me car -> line up -> take-off roll
//   -> two climbing and descending left-hand loops over the airport
//   -> landing roll -> taxi in -> park at the same stand.
// A stand's mission starts kDepart seconds after its turn begins (the main door
// is shut by then) and lasts less than 100 s. The stands are 100 s apart, so
// exactly one aircraft moves at a time and the runway is never shared.
//
// Everything is a function of the clock. On the ground the aircraft follows the
// closed Bezier taxi circuit (Paths.h) by arc length; key C switches the taxi
// phases to equal steps of the parameter u, to compare. In the air it follows a
// Catmull-Rom path; the bank angle is that of a coordinated turn,
// tan(phi) = v^2 kappa / g.
#include "AirportGeometry.h"
#include "Airliner.h"
#include "Motion.h"
#include "Paths.h"
#include <array>
#include <vector>

namespace team17 {

// Distance along a path with constant acceleration between knots (s, v):
// a stretch of length d takes 2 d / (v0 + v1) seconds.
class SpeedProfile {
public:
    SpeedProfile& start(float s, float v) { k_.assign(1, {0, s, v}); return *this; }
    SpeedProfile& to(float s, float v) {
        const Knot& a = k_.back();
        k_.push_back({a.t + 2 * (s - a.s) / (a.v + v), s, v});
        return *this;
    }
    float duration() const { return k_.back().t; }
    struct State { float s, v; };
    State at(float t) const {
        if (t <= 0) return {k_.front().s, k_.front().v};
        for (size_t i = 1; i < k_.size(); ++i)
            if (t < k_[i].t) {
                const Knot &a = k_[i - 1], &b = k_[i];
                const float dt = t - a.t, acc = (b.v - a.v) / (b.t - a.t);
                return {a.s + a.v * dt + .5f * acc * dt * dt, a.v + acc * dt};
            }
        return {k_.back().s, k_.back().v};
    }

private:
    struct Knot { float t, s, v; };
    std::vector<Knot> k_;
};

struct AircraftPose {
    glm::vec3 p{0};                         // m, point on the ground (or in the air) below the fuselage axis
    float heading = 0, pitch = 0, bank = 0; // deg, bank positive in a left turn
    float gear = 0;                         // deg, 0 down, 90 folded into the belly
    float speed = 0;                        // m/s
    bool parked = true, airborne = false;
};

class FlightOps {
public:
    static constexpr float kCycle = 300, kSpacing = 100;   // s, same as AirportLife
    static constexpr float kDepart = 131;                  // s after the turn starts at S = 300 k + 100 r + 20
    static constexpr float kPush = 14, kUnhook = 3, kLineUp = 3;   // s
    static constexpr float kTaxiSpeed = 8, kLiftOff = 14, kTouchdown = 13;   // m/s
    static constexpr float kFollowMeLead = 26;             // m along the circuit ahead of the aircraft
    static constexpr float kAxis = 2.85f;                  // m, fuselage axis above the wheels' ground point
    static constexpr float kMainGearZ = -1.6f, kNoseGearZ = 7.4f;   // m, wheels along the fuselage
    static constexpr float kMaxBank = 35, kAttack = 5;     // deg
    static constexpr float kGravity = 9.81f;

    FlightOps() : circuit_(paths::taxiPath()), air_(paths::flightPath()) {
        const float lap = circuit_.length();
        for (int r = 0; r < 3; ++r) {
            Mission& m = mission_[r];
            const float x = Airliner::center(r).x;
            m.entry = curves::BezierPath(paths::standEntry(x, Airliner::kStandZ), false);
            m.sJoin = circuit_.distanceAt(3) + (x - paths::kStandTurn - paths::kTaxiWestX);
            m.out.start(m.sJoin, 0).to(m.sJoin + 16, kTaxiSpeed).to(lap - 12.8f, kTaxiSpeed).to(lap, 0);
            m.roll.start(0, 0).to(paths::kTaxiEastX - paths::kLiftOffX, kLiftOff);
            const float L = air_.length();
            m.fly.start(0, kLiftOff).to(L * .25f, 15.5f).to(L * .75f, 15.5f).to(L, kTouchdown);
            m.brake.start(0, kTouchdown).to(paths::kTouchdownX - paths::kTaxiWestX, kTaxiSpeed);
            const float exit = circuit_.distanceAt(1);
            m.in.start(exit, kTaxiSpeed).to(m.sJoin - 12, kTaxiSpeed).to(m.sJoin, 4);
            m.dock.start(0, 4).to(11, 4).to(m.entry.length(), 0);
            m.t[0] = kPush; m.t[1] = m.t[0] + kUnhook; m.t[2] = m.t[1] + m.out.duration();
            m.t[3] = m.t[2] + kLineUp; m.t[4] = m.t[3] + m.roll.duration(); m.t[5] = m.t[4] + m.fly.duration();
            m.t[6] = m.t[5] + m.brake.duration(); m.t[7] = m.t[6] + m.in.duration(); m.t[8] = m.t[7] + m.dock.duration();
        }
        // The follow-me car: clears the runway, waits past the west turn, leads
        // the arrival to its stand and drives on to where the next one starts.
        for (int r = 0; r < 3; ++r) {
            Mission& m = mission_[r];
            const float from = lap + m.sJoin + kFollowMeLead;
            float to = mission_[(r + 1) % 3].sJoin + kFollowMeLead;
            while (to < from + 8) to += lap;
            const float top = to - from > 40 ? 10.0f : 6.0f, ramp = std::min(12.0f, (to - from) * .4f);
            m.clear.start(lap + kFollowMeLead, 0).to(lap + kFollowMeLead + 16, 10).to(lap + kWait - 14, 10).to(lap + kWait, 0);
            m.meet.start(lap + kWait, 0).to(lap + circuit_.distanceAt(1) + kFollowMeLead, kTaxiSpeed);
            m.next.start(from, 4).to(from + ramp, top).to(to - ramp, top).to(to, 0);
        }
        reset();
    }

    void reset() { constantSpeed_ = true; wheelAngle_ = 0; update(0, 0); wheelAngle_ = 0; }
    void toggleConstantSpeed() { constantSpeed_ = !constantSpeed_; }
    bool constantSpeed() const { return constantSpeed_; }

    void update(float dt, double clock) {
        for (int r = 0; r < 3; ++r) pose_[r] = pose(r, missionTime(r, clock));
        for (int r = 0; r < 3; ++r) tug_[r] = tugPose(r, missionTime(r, clock));
        const glm::vec3 before = car_.p;
        car_ = carPose(clock);
        const float moved = glm::length(car_.p - before);
        if (dt > 0 && moved < 30 * dt) wheelAngle_ = std::fmod(wheelAngle_ + glm::degrees(moved / kCarWheel), 360.0f);  // d(angle) = ds / r
        beacon_ = .5f + .5f * std::sin(motion::kTwoPi * float(std::fmod(clock, 1.0)));
    }

    const curves::BezierPath& circuit() const { return circuit_; }
    const curves::BezierPath& airPath() const { return air_; }
    const AircraftPose& aircraft(int r) const { return pose_[r]; }
    const AircraftPose& tug(int r) const { return tug_[r]; }
    const AircraftPose& car() const { return car_; }
    float carWheelAngle() const { return wheelAngle_; }
    float beacon() const { return beacon_; }
    // 0 while the aircraft is on its stand, 1 once it has left: closes the bridge gate.
    float away(int r) const { return motion::smoothstep(glm::length(pose_[r].p - standPoint(r)) / 2.5f); }

    // Fuselage frame of an aircraft: the root sits on the path; pitch turns about
    // the main wheels (so they stay on the runway while the nose comes up), bank
    // about the fuselage axis: M = T(p) Ry(psi) T(g) Rx(-theta) T(-g) T(axis) Rz(-phi).
    static void enter(const AircraftPose& a) {
        glTranslatef(a.p.x, a.p.y, a.p.z);
        glRotatef(a.heading, 0, 1, 0);
        glTranslatef(0, 0, kMainGearZ); glRotatef(-a.pitch, 1, 0, 0); glTranslatef(0, kAxis, -kMainGearZ);
        glRotatef(-a.bank, 0, 0, 1);
    }

    // Seconds since the last push-back of stand r, 0..300.
    static float missionTime(int r, double clock) {
        const double t = std::fmod(clock - (20.0 + kSpacing * r + kDepart), double(kCycle));
        return float(t < 0 ? t + kCycle : t);
    }
    float missionLength(int r) const { return mission_[r].t[8]; }
    const std::array<float, 9>& phases(int r) const { return mission_[r].t; }

    AircraftPose pose(int r, float t) const {
        const Mission& m = mission_[r];
        const auto& T = m.t;
        AircraftPose a;
        if (t >= T[8]) { a.p = standPoint(r); return a; }
        a.parked = false;
        if (t < T[1]) {   // tail first along the painted lead-in curve, eased
            const float L = m.entry.length(), u = std::min(1.0f, t / T[0]);
            onPath(a, m.entry.atDistance(L * (1 - motion::smoothstep(u))));
            a.speed = L / T[0] * motion::smoothstepSlope(u);
        } else if (t < T[2]) taxi(a, m.out, t - T[1]);
        else if (t < T[4]) {
            const auto s = m.roll.at(t - T[3]);
            a.p = {paths::kTaxiEastX - s.s, 0, paths::kTaxiRunwayZ}; a.heading = -90; a.speed = s.v;
        } else if (t < T[5]) {
            const auto s = m.fly.at(t - T[4]);
            const auto q = air_.atDistance(s.s);
            onPath(a, q); a.airborne = true; a.speed = s.v;
            a.pitch = glm::degrees(std::atan2(q.tangent.y, glm::length(glm::vec2(q.tangent.x, q.tangent.z))));
            // Mean curvature over 12 m: the bank rolls in and out smoothly.
            const float s0 = std::max(0.0f, s.s - 6), s1 = std::min(air_.length(), s.s + 6);
            float turn = heading(air_.atDistance(s1)) - heading(air_.atDistance(s0));
            turn -= 360.0f * std::round(turn / 360.0f);
            const float kappa = glm::radians(turn) / 12.0f;
            const float edge = motion::smoothstep(std::min(s.s, air_.length() - s.s) / 14.0f);   // wings level at both ends
            a.bank = edge * std::clamp(glm::degrees(std::atan(s.v * s.v * kappa / kGravity)), -kMaxBank, kMaxBank);
        } else if (t < T[6]) {
            const auto s = m.brake.at(t - T[5]);
            a.p = {paths::kTouchdownX - s.s, 0, paths::kTaxiRunwayZ}; a.heading = -90; a.speed = s.v;
        } else if (t < T[7]) taxi(a, m.in, t - T[6]);
        else {
            const auto s = m.dock.at(t - T[7]);
            onPath(a, m.entry.atDistance(s.s)); a.speed = s.v;
        }
        // The nose comes up before lift-off, stays up, and is lowered after touchdown.
        a.pitch += kAttack * motion::smoothstep((t - T[4] + 1.4f) / 1.4f) * (1 - motion::smoothstep((t - T[5]) / 1.6f));
        a.gear = 90 * motion::smoothstep((t - T[4] - 2) / 3) * (1 - motion::smoothstep((t - T[5] + 9) / 3));
        return a;
    }
    // The towbarless tug holds the nose wheel during the push, then drives back
    // to its place at the stand, where the returning nose wheel rolls in again.
    AircraftPose tugPose(int r, float t) const {
        const Mission& m = mission_[r];
        AircraftPose a;
        if (t < m.t[0]) {
            const AircraftPose q = pose(r, t);
            const float h = glm::radians(q.heading);
            a = q; a.p += glm::vec3(std::sin(h), 0, std::cos(h)) * kNoseGearZ;
            return a;
        }
        const glm::vec3 home = standPoint(r) + glm::vec3(0, 0, kNoseGearZ);
        const auto path = curves::BezierPath(paths::tugReturn(home), false);
        const float L = path.length();
        SpeedProfile p; p.start(0, 0).to(5, 4.5f).to(L - 6, 4.5f).to(L, 0);
        const auto s = p.at(t - m.t[0] - .4f);
        if (s.s >= L - 1e-3f) { a.p = home; return a; }
        onPath(a, path.atDistance(s.s)); a.speed = s.v; a.parked = false;
        return a;
    }
    AircraftPose carPose(double clock) const {
        // Missions follow each other every 100 s: find the current one.
        const double since = clock - (20.0 + kDepart);
        const long n = long(std::floor(since / kSpacing));
        const int r = int(((n % 3) + 3) % 3);
        const float t = float(since - double(n) * kSpacing);
        const Mission& m = mission_[r];
        const auto& T = m.t;
        float s, v = 0;
        const float lap = circuit_.length(), meetT = T[6] - m.meet.duration();
        if (t < T[2]) { const auto q = taxiState(m.out, std::max(0.0f, t - T[1])); s = q.s + kFollowMeLead; v = q.v; }
        else if (t < meetT) { const auto q = m.clear.at(t - T[2]); s = q.s; v = q.v; }
        else if (t < T[6]) { const auto q = m.meet.at(t - meetT); s = q.s; v = q.v; }
        else if (t < T[7]) { const auto q = taxiState(m.in, t - T[6]); s = lap + q.s + kFollowMeLead; v = q.v; }
        else { const auto q = m.next.at(t - T[7]); s = q.s; v = q.v; }
        AircraftPose a;
        onPath(a, circuit_.atDistance(s)); a.speed = v; a.parked = false;
        return a;
    }
    static glm::vec3 standPoint(int r) { return {Airliner::center(r).x, 0, Airliner::kStandZ}; }

private:
    static constexpr float kCarWheel = .33f;   // m
    static constexpr float kWait = 80;         // m along the circuit, in the west turn off the runway
    struct Mission {
        curves::BezierPath entry;   // taxiway -> stand
        float sJoin = 0;            // circuit distance where that curve starts
        SpeedProfile out, roll, fly, brake, in, dock, clear, meet, next;
        std::array<float, 9> t{};   // ends of: push, unhook, taxi out, line up, roll, flight, landing roll, taxi in, docking
    };
    curves::BezierPath circuit_, air_;
    std::array<Mission, 3> mission_;
    std::array<AircraftPose, 3> pose_{}, tug_{};
    AircraftPose car_;
    float wheelAngle_ = 0, beacon_ = 0;
    bool constantSpeed_ = true;

    static float heading(const curves::BezierPath::Sample& q) { return curves::headingDegrees(q.tangent); }
    static void onPath(AircraftPose& a, const curves::BezierPath::Sample& q) { a.p = q.position; a.heading = heading(q); }
    // Taxi phases: equal metres (arc-length table) or, with C, equal steps of u over the same time.
    SpeedProfile::State taxiState(const SpeedProfile& p, float t) const {
        auto q = p.at(t);
        if (constantSpeed_) return q;
        const float a = p.at(0).s, b = p.at(p.duration()).s;
        const float ua = circuit_.parameterAt(a), ub = b >= circuit_.length() - 1e-3f ? float(circuit_.segments()) : circuit_.parameterAt(b);
        const float u = glm::mix(ua, ub, (q.s - a) / (b - a));
        q.s = u >= float(circuit_.segments()) ? circuit_.length() : circuit_.distanceAt(u);
        return q;
    }
    void taxi(AircraftPose& a, const SpeedProfile& p, float t) const {
        const auto q = taxiState(p, t);
        onPath(a, circuit_.atDistance(q.s)); a.speed = q.v;
    }
};

}  // namespace team17
