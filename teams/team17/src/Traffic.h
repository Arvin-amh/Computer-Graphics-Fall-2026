#pragma once
// Phase 2, landside traffic: private cars, taxis and the parking garage.
//
// The forecourt is a two-lane street (westbound z = 39.75 next to the
// terminal, eastbound z = 42.75) with a T junction to the city at x = -3 / 0,
// a turning loop at each end, three lay-bys (departures drop-off, arrivals
// pick-up, CIP) and the pull-through taxi rank. Every trip is a Path built
// from these pieces.
//
// The trips are simulated once in init() with a 0.1 s step: each vehicle
// accelerates and brakes within fixed limits, slows for curves (lateral
// acceleration <= 1.4 m/s^2), stops at its stop points and yields to any
// vehicle or pedestrian inside the corridor in front of it. A pedestrian on
// a zebra (or about to step onto it, predicted 1.5 s ahead from its plan) has
// right of way. The resulting arc length s(t) is stored every 0.1 s; draw()
// interpolates it, so the motion is smooth and F8 replays it exactly.
#include "Drive.h"
#include "Plan.h"
#include "TaxiRank.h"
#include "ParkingGarage.h"
#include "Vehicles.h"
#include <functional>

namespace team17 {

namespace roads {
constexpr float kY = .17f, kBayY = .235f;
constexpr float kWestLane = 39.75f, kEastLane = 42.75f, kEnter = 51.5f;
constexpr float kWestStop = -31.5f, kEastStop = 11.5f, kCipStop = 53.0f, kBayZ = 37.15f;
constexpr float kRankFront = 60.5f, kRankZ = 47.2f;
constexpr std::array<float, 3> kStalls{20.5f, 23.5f, 26.5f};  // P1 west row, cars nose-in facing -x
constexpr float kStallX = -73.2f, kDeck = 3.5f;

inline size_t mark(const Path& p) { return p.pts.size() - 1; }
inline void gateIn(Path& p) { p.start({-3, kY, kEnter}); p.to(glm::vec2(-3, 44.6f)); }
inline void leftIn(Path& p) { p.to(glm::vec2(-3, 42.25f)); p.arc({-5.5f, 42.25f}, 2.5f, 0, -90); }
inline void rightIn(Path& p) { p.to(glm::vec2(-3, 44.25f)); p.arc({-1.5f, 44.25f}, 1.5f, 180, 270); }
inline void westTo(Path& p, float x) { p.to(glm::vec2(x, kWestLane)); }
inline void eastTo(Path& p, float x) { p.to(glm::vec2(x, kEastLane)); }
inline void westLoop(Path& p) { westTo(p, -52); p.arc({-52, 41.25f}, 1.5f, -90, -270); }
inline void eastLoop(Path& p) { eastTo(p, 66.5f); p.arc({66.5f, 41.25f}, 1.5f, 90, -90); }
inline void outRight(Path& p) { eastTo(p, -1.5f); p.arc({-1.5f, 44.25f}, 1.5f, 270, 360); p.to(glm::vec2(0, kEnter)); }
inline void outLeft(Path& p) { westTo(p, 2.5f); p.arc({2.5f, 42.25f}, 2.5f, -90, -180); p.to(glm::vec2(0, kEnter)); }
// Lay-by: swing in, stop with the kerb on the right, swing out. Returns the stop point index.
inline size_t bay(Path& p, float stop, float entry, float exit) {
    westTo(p, entry);
    p.bezier({entry - 2.5f, kWestLane}, {entry - 3.0f, kBayZ}, {entry - 5.5f, kBayZ}, kBayY);
    p.to(glm::vec2(stop, kBayZ));
    const size_t at = mark(p);
    p.bezier({stop - 3.0f, kBayZ}, {stop - 4.0f, kWestLane}, {stop - 7.5f, kWestLane}, kY);
    (void)exit;
    return at;
}
inline size_t westBay(Path& p) { return bay(p, kWestStop, -20.5f, 0); }
inline size_t eastBay(Path& p) { return bay(p, kEastStop, 24.0f, 0); }
inline size_t cipBay(Path& p) { return bay(p, kCipStop, 61.0f, 0); }
// Taxi rank: branch off the eastbound lane, queue on the rank lane, loop back westbound.
inline size_t rank(Path& p) {
    const auto c = TaxiRank::centerline();
    eastTo(p, 33);
    size_t front = 0;
    for (size_t i = 1; i < c.size(); ++i) {
        p.to(c[i]);
        if (c[i].x >= 62.4f && front == 0) { p.to(glm::vec2(kRankFront, kRankZ)); front = 1; }
    }
    // The front slot lies on the straight between x = 44 and 62.5; find its index.
    for (size_t i = 0; i < p.pts.size(); ++i)
        if (std::abs(p.pts[i].x - kRankFront) < 1e-3f && std::abs(p.pts[i].z - kRankZ) < 1e-3f) front = i;
    return front;
}
inline float rampY(float z, float base) { return ParkingGarage::rampHeight(z, base); }
// Into the garage, up to deck P1 and nose-in into the stall. Returns nothing: the stall is the end.
inline void garageIn(Path& p, float stallZ) {
    westTo(p, -48.3f);
    p.arc({-48.3f, 37.75f}, 2.0f, 90, 180);                           // right turn into the ramp lane
    p.to(glm::vec3(-50.3f, rampY(37.75f, .3f), 37.75f));
    p.to(glm::vec3(-50.3f, kDeck, 16.0f));
    p.to(glm::vec3(-50.3f, kDeck, 15.6f));
    p.arc({-51.4f, 15.6f}, 1.1f, 0, -90);                              // left, west along z 14.5
    p.to(glm::vec2(-67.8f, 14.5f));
    p.arc({-67.8f, 16.3f}, 1.8f, -90, -180);                           // left, up the aisle x -69.6
    p.to(glm::vec2(-69.6f, stallZ - 1.6f));
    p.arc({-71.2f, stallZ - 1.6f}, 1.6f, 0, 90);                       // right, into the stall
    p.to(glm::vec2(kStallX, stallZ));
}
// Out of the stall: reverse to the aisle (cusp), then down and out to the city.
// Returns the index of the cusp; the path before it is driven backwards.
inline size_t garageOut(Path& p, float stallZ) {
    p.start({kStallX, kDeck, stallZ});
    p.to(glm::vec2(-70.0f, stallZ));
    p.arc({-70.0f, stallZ + 2.6f}, 2.6f, -90, 0);
    const size_t cusp = mark(p);
    p.to(glm::vec2(-67.4f, 14.2f));
    p.arc({-65.4f, 14.2f}, 2.0f, 180, 270);                            // right, east along z 12.2
    p.to(glm::vec2(-54.6f, 12.2f));
    p.arc({-54.6f, 14.2f}, 2.0f, 270, 360);                            // right, down the ramp lane x -52.6
    p.to(glm::vec3(-52.6f, kDeck, 16.0f));
    p.to(glm::vec3(-52.6f, .3f, 38.0f));
    p.to(glm::vec3(-52.6f, kY, 40.25f));
    p.arc({-50.1f, 40.25f}, 2.5f, 180, 90);                            // left across the westbound lane
    return cusp;
}
}  // namespace roads

// One simulated trip: what draw() needs.
struct Trip {
    Path path;
    float t0 = 0;                  // time of s[0]
    std::vector<float> s;          // arc length every kDt
    float reverseUntil = -1;       // s below this is driven backwards
    struct Door { int door; float open, close; };
    std::vector<Door> doors;
    int style = 0, id = 0;
    static constexpr float kDt = .1f;
    float end() const { return t0 + kDt * float(s.size() - 1); }
    float sAt(float t) const {
        if (s.empty()) return 0;
        const float f = (t - t0) / kDt;
        if (f <= 0) return s.front();
        const size_t i = static_cast<size_t>(f);
        if (i + 1 >= s.size()) return s.back();
        return s[i] + (s[i + 1] - s[i]) * (f - float(i));
    }
    CarPose pose(float t) const {
        CarPose c;
        const float a = sAt(t);
        c.p = path.at(a);
        c.heading = path.heading(a) + (a < reverseUntil ? 180.0f : 0.0f);
        // Distance driven (reverse included) turns the wheels: phi = d / r.
        const float driven = a < reverseUntil ? -a : (reverseUntil > 0 ? 2 * reverseUntil - a : a);
        c.spin = driven / Vehicles::kWheelRadius * 180.0f / kPi;
        c.style = style;
        for (const auto& d : doors) {
            if (t < d.open || t > d.close + 1.0f) continue;
            const float open = motion::smoothstep((t - d.open) / .8f), shut = motion::smoothstep((t - d.close) / .8f);
            c.door[d.door] = std::max(c.door[d.door], 68.0f * open * (1 - shut));
        }
        return c;
    }
};

// A parked car in a garage stall (between an arrival and a departure trip).
struct ParkedCar { int stall; float from, to; int style; };

class TrafficSim {
public:
    enum class StopKind { kTimed, kPickup, kRank, kPark, kCusp };
    struct Stop {
        size_t index = 0;          // path point
        StopKind kind = StopKind::kTimed;
        float dwell = 0;           // timed: seconds; pickup: boarding seconds after the passenger is ready
        float ready = -1e9f;       // pickup: passenger at the kerb
        int person = -1;
        float arrive = -1e9f, leave = -1e9f, s = 0;   // -1e9: not yet
    };
    struct Request {
        Path path;                 // full path (for a taxi that may join the rank: up to its decision point)
        std::vector<Stop> stops;
        float spawn = 0;
        int style = 0;
        bool taxi = false, rankOptional = false;  // a taxi that joins the rank if there is room
        float reverseUntilIndex = -1;
        int tag = -1;              // caller's id
    };
    struct RankPassenger { float ready; int person; float boardWalk; int spot = -1; float picked = -1; int taxi = -1; };

    std::vector<Request> requests;
    std::vector<RankPassenger> rankQueue;     // sorted by ready time
    std::vector<Trip> trips;                  // output, same order as vehicles_
    std::vector<int> tripTag;                 // caller's tag per trip (-1: empty taxi)
    std::vector<std::vector<Stop>> tripStops; // stops with their arrive / leave times
    // Pedestrians that may cross a road: their plans (for yielding).
    std::vector<const Plan*> walkers;

    void run(float t0, float t1, std::function<void(Trip&, const std::vector<Stop>&, int)> finished = nullptr) {
        std::sort(requests.begin(), requests.end(), [](const Request& a, const Request& b) { return a.spawn < b.spawn; });
        // Only the walking pieces that touch a road matter for yielding.
        for (const Plan* w : walkers)
            for (const auto& g : w->segs) {
                if (g.kind != Pose::kWalk) continue;
                bool road = false;
                for (int k = 0; k <= 6 && !road; ++k) road = onRoad(g.a + (g.b - g.a) * (k / 6.0f));
                if (road) crossings_.push_back(g);
            }
        std::sort(crossings_.begin(), crossings_.end(), [](const Segment& a, const Segment& b) { return a.t0 < b.t0; });
        size_t next = 0;
        float lastEmptyTaxi = -1e9f;
        if (!requests.empty()) t0 = std::min(t0, requests.front().spawn - 1.0f);
        std::vector<size_t> pending;   // due, waiting for their start point to clear
        for (float t = t0; t < t1; t += Trip::kDt) {
            while (next < requests.size() && requests[next].spawn <= t) pending.push_back(next++);
            for (size_t k = 0; k < pending.size();) {
                if (clearAt(requests[pending[k]].path.pts.front())) { spawn(requests[pending[k]], t); pending.erase(pending.begin() + long(k)); }
                else ++k;
            }
            // Keep three taxis at (or driving to) the rank.
            int committed = 0;
            for (const auto& v : live_) if (v.active && v.rank) ++committed;
            if (committed < 3 && t - lastEmptyTaxi > 25.0f && clearAt({-3, roads::kY, roads::kEnter})) { spawnEmptyTaxi(t); lastEmptyTaxi = t; }
            step(t);
            live_.erase(std::remove_if(live_.begin(), live_.end(), [](const Live& v) { return !v.active; }), live_.end());
        }
        for (auto& v : live_) if (v.active) close(v);
        (void)finished;
    }

private:
    struct Live {
        Trip trip;
        std::vector<Stop> stops;
        size_t nextStop = 0;
        float s = 0, v = 0, waitedSince = -1;
        bool active = true, rank = false, taxi = false, rankOptional = false, parked = false;
        float vmaxLane = 7.0f;
        int tag = -1, id = 0;
        float stopReady = -1;     // when the current stop's condition was met
        std::vector<float> stopS, cap;
        size_t decision = 0;      // rank-optional taxi: path index of the decision point
        Path rankTail, outTail;
    };
    std::vector<Live> live_;
    int nextId_ = 0;
    std::vector<Segment> crossings_, active_;
    size_t nextCrossing_ = 0;

    static constexpr float kAccel = 1.5f, kBrake = 2.2f, kEmergency = 6.0f, kLat = 1.4f;

    void spawn(const Request& r, float t) {
        Live v;
        v.trip.path = r.path;
        v.trip.path.finish();
        v.trip.t0 = t;
        v.trip.style = r.style;
        v.stops = r.stops;
        for (auto& s : v.stops) s.s = v.trip.path.cum[s.index];
        std::sort(v.stops.begin(), v.stops.end(), [](const Stop& a, const Stop& b) { return a.s < b.s; });
        if (r.reverseUntilIndex >= 0) v.trip.reverseUntil = v.trip.path.cum[size_t(r.reverseUntilIndex)];
        v.taxi = r.taxi;
        v.rankOptional = r.rankOptional;
        v.tag = r.tag;
        v.id = nextId_++;
        v.trip.id = v.id;
        for (const auto& s : v.stops) if (s.kind == StopKind::kRank) v.rank = true;
        if (r.rankOptional) {
            // The decision point is the end of the given path; prepare both continuations.
            v.decision = v.trip.path.pts.size() - 1;
            Path a; a.start(v.trip.path.pts.back()); const size_t front = roads::rank(a);
            Stop rs; rs.kind = StopKind::kRank; rs.index = v.decision + front; rs.s = 1e9f;   // set at the decision
            roads::westTo(a, 2.5f); roads::outLeft(a);
            v.rankTail = a;
            Path b; b.start(v.trip.path.pts.back()); roads::outRight(b);
            v.outTail = b;
            v.rank = true;  // counts as committed until the decision
            v.stops.push_back(rs);
        }
        live_.push_back(std::move(v));
    }
    void spawnEmptyTaxi(float t) {
        Request r;
        r.taxi = true; r.style = 4; r.spawn = t;
        roads::gateIn(r.path); roads::rightIn(r.path);
        Stop rs; rs.kind = StopKind::kRank; rs.index = roads::rank(r.path);
        roads::westTo(r.path, 2.5f); roads::outLeft(r.path);
        r.stops.push_back(rs);
        spawn(r, t);
    }
    bool clearAt(glm::vec3 p) const {
        for (const auto& v : live_) if (v.active && glm::length(v.trip.path.at(v.s) - p) < 7.0f) return false;
        return true;
    }
    int rankCount(const Live* except) const {
        int n = 0;
        for (const auto& v : live_) if (v.active && v.rank && &v != except) ++n;
        return n;
    }

    struct Disc { glm::vec2 c; float r; int owner; };

    void step(float t) {
        // Footprints of the vehicles (two discs each) and pedestrians on or next to a road.
        std::vector<Disc> discs;
        for (const auto& v : live_) {
            if (!v.active) continue;
            const glm::vec2 d = v.trip.path.dir(v.s);
            const glm::vec3 p = v.trip.path.at(v.s);
            for (float k : {-1.0f, 1.0f}) discs.push_back({glm::vec2(p.x, p.z) + d * k, 1.05f, v.id});
        }
        std::vector<glm::vec2> people;
        while (nextCrossing_ < crossings_.size() && crossings_[nextCrossing_].t0 <= t + 1.5f) active_.push_back(crossings_[nextCrossing_++]);
        active_.erase(std::remove_if(active_.begin(), active_.end(), [t](const Segment& g) { return g.t1 < t; }), active_.end());
        for (const auto& g : active_)
            for (float ahead : {0.0f, 1.5f}) {
                const float u = (t + ahead - g.t0) / std::max(1e-3f, g.t1 - g.t0);
                if (u < 0 || u > 1) continue;
                const glm::vec3 q = g.a + (g.b - g.a) * u;
                if (onRoad(q)) people.push_back({q.x, q.z});
            }
        for (auto& v : live_) {
            if (!v.active) continue;
            Path& path = v.trip.path;
            // Rank-optional taxi reaching its decision point: rank if there is room.
            if (v.rankOptional && v.s >= path.cum[v.decision] - .01f) {
                v.rankOptional = false;
                const bool join = rankCount(&v) < 4;
                path.append(join ? v.rankTail : v.outTail);
                path.finish();
                if (!join) { v.rank = false; v.stops.erase(std::remove_if(v.stops.begin(), v.stops.end(), [](const Stop& s) { return s.kind == StopKind::kRank; }), v.stops.end()); }
                else for (auto& s : v.stops) if (s.kind == StopKind::kRank) s.s = path.cum[s.index];
            }
            // At a stop?
            if (v.nextStop < v.stops.size()) {
                Stop& st = v.stops[v.nextStop];
                if (v.s >= st.s - .05f && (v.v < .05f || v.s >= st.s - 1e-3f)) {
                    v.s = st.s; v.v = 0;
                    if (st.arrive < -1e8f) st.arrive = t;
                    if (stopDone(v, st, t)) { st.leave = t; ++v.nextStop; if (st.kind == StopKind::kRank) v.rank = false; }
                    if (st.kind == StopKind::kPark) { record(v); v.active = false; v.parked = true; close(v); continue; }
                    record(v);
                    continue;
                }
            }
            if (v.nextStop >= v.stops.size() && v.s >= path.length() - .01f) { record(v); v.active = false; close(v); continue; }
            // Allowed speed: lane limit, curves ahead, next stop, obstacles in the corridor.
            if (v.cap.size() != path.pts.size()) caps(v);
            float allowed = lane(path.at(v.s));
            for (size_t j = std::upper_bound(path.cum.begin(), path.cum.end(), v.s) - path.cum.begin(); j < path.pts.size(); ++j) {
                const float d = path.cum[j] - v.s;
                if (d > 24.0f) break;
                allowed = std::min(allowed, std::sqrt(v.cap[j] * v.cap[j] + 2 * kBrake * d));
            }
            if (v.nextStop < v.stops.size()) allowed = std::min(allowed, std::sqrt(2 * kBrake * std::max(0.0f, v.stops[v.nextStop].s - v.s)));
            allowed = std::min(allowed, std::sqrt(2 * kBrake * std::max(0.0f, path.length() - v.s)) + .3f);
            const float gap = clearance(v, discs, people);
            if (gap < 1e8f) allowed = std::min(allowed, std::sqrt(2 * kBrake * std::max(0.0f, gap - .8f)));
            float nv = std::min(v.v + kAccel * Trip::kDt, allowed);
            nv = std::max(nv, v.v - kEmergency * Trip::kDt);
            if (allowed < v.v - kEmergency * Trip::kDt) nv = std::max(0.0f, allowed);  // never drive into an obstacle
            v.v = std::max(0.0f, nv);
            float ds = v.v * Trip::kDt;
            if (v.nextStop < v.stops.size()) ds = std::min(ds, std::max(0.0f, v.stops[v.nextStop].s - v.s));
            v.s = std::min(path.length(), v.s + ds);
            record(v);
        }
    }
    void record(Live& v) { v.trip.s.push_back(v.s); }
    // Speed cap at each path point: lane limit and lateral acceleration in curves.
    static void caps(Live& v) {
        const Path& path = v.trip.path;
        v.cap.resize(path.pts.size());
        for (size_t j = 0; j < path.pts.size(); ++j) {
            const float k = std::abs(path.curvature(path.cum[j]));
            v.cap[j] = std::min(lane(path.pts[j]), std::sqrt(kLat / std::max(k, 1e-3f)));
        }
    }
    bool stopDone(Live& v, Stop& st, float t) {
        switch (st.kind) {
        case StopKind::kTimed: return t - st.arrive >= st.dwell;
        case StopKind::kCusp: return t - st.arrive >= .7f;
        case StopKind::kPark: return true;
        case StopKind::kPickup: return t >= std::max(st.arrive, st.ready) + st.dwell;
        case StopKind::kRank: {
            if (st.person < 0) {
                // Only the front taxi takes a passenger: nothing may stand on the rank lane ahead of it.
                for (auto& q : rankQueue) {
                    if (q.taxi >= 0 || q.ready > t) continue;
                    q.taxi = v.id; q.picked = t; st.person = q.person; st.ready = t; st.dwell = q.boardWalk;
                    break;
                }
                if (st.person < 0) return false;
            }
            return t >= st.ready + st.dwell;
        }
        }
        return true;
    }
    static float lane(glm::vec3 p) {
        if (p.x < -48.5f && p.z < 38.5f) return 3.0f;     // garage
        if (p.z < 38.4f || p.z > 45.5f) return 4.0f;      // lay-bys and the rank lane
        return 7.0f;
    }
    // Pedestrians matter on the carriageways and the kerbs beside the zebras.
    static bool onRoad(glm::vec3 p) {
        if (p.y > 1.0f) return false;
        if (p.z > 37.6f && p.z < 44.9f && p.x > -56 && p.x < 70) return true;
        if (p.z > 45.5f && p.z < 49.0f && p.x > 40 && p.x < 64) return true;
        if (p.x > -5.0f && p.x < 2.0f && p.z > 44 && p.z < 51) return true;
        return false;
    }
    // Free distance along the path before the corridor meets a vehicle or a pedestrian.
    float clearance(const Live& v, const std::vector<Disc>& discs, const std::vector<glm::vec2>& people) const {
        const Path& path = v.trip.path;
        const float look = 3.0f + v.v * v.v / (2 * kBrake) + 3.0f;
        const glm::vec3 me3 = path.at(v.s);
        const glm::vec2 me{me3.x, me3.z};
        std::vector<Disc> near;
        for (const auto& c : discs) if (c.owner != v.id && glm::length(c.c - me) < look + 5.0f) near.push_back(c);
        std::vector<glm::vec2> folk;
        for (const auto& q : people) if (glm::length(q - me) < look + 5.0f) folk.push_back(q);
        if (near.empty() && folk.empty()) return 1e9f;
        for (float d = 2.0f; d <= 2.0f + look; d += .7f) {
            if (v.s + d > path.length() + 2.0f) break;
            const glm::vec3 p3 = path.at(v.s + d);
            const glm::vec2 p{p3.x, p3.z};
            for (const auto& c : near)
                if (glm::length(c.c - p) < c.r + .95f && !yieldsTo(v, c.owner)) return d - 2.0f;
            for (const auto& q : folk) if (glm::length(q - p) < 1.3f) return d - 2.0f;
        }
        return 1e9f;
    }
    // Two vehicles that see each other: the earlier one goes first.
    bool yieldsTo(const Live& v, int other) const {
        for (const auto& o : live_) {
            if (o.id != other || !o.active) continue;
            if (!sees(o, v.id)) return false;
            return o.id > v.id;   // mutual: lower id proceeds
        }
        return false;
    }
    bool sees(const Live& o, int target) const {
        const Path& path = o.trip.path;
        const float look = 3.0f + o.v * o.v / (2 * kBrake) + 3.0f;
        for (const auto& w : live_) {
            if (w.id != target || !w.active) continue;
            const glm::vec2 d = w.trip.path.dir(w.s);
            const glm::vec3 c3 = w.trip.path.at(w.s);
            for (float k : {-1.0f, 1.0f}) {
                const glm::vec2 c = glm::vec2(c3.x, c3.z) + d * k;
                for (float dd = 2.0f; dd <= 2.0f + look; dd += .7f) {
                    const glm::vec3 p3 = path.at(o.s + dd);
                    if (glm::length(glm::vec2(p3.x, p3.z) - c) < 2.0f) return true;
                }
            }
        }
        return false;
    }
    void close(Live& v) {
        if (v.trip.s.empty()) return;
        trips.push_back(v.trip);
        tripTag.push_back(v.tag);
        tripStops.push_back(v.stops);
        v.trip.s.clear();
    }
};

}  // namespace team17
