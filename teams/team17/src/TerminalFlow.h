#pragma once
// Phase 2, inside the terminal: departing passengers and their bags.
//
// Each passenger walks one of three routes, one per check-in counter and
// gate: forecourt -> entry screening -> check-in queue (bag drop) -> west
// stair -> level-1 security and passport -> gate -> concourse -> airbridge ->
// aircraft door. The suitcase handed over at the counter continues on the
// feed belt behind that counter and then along the long outbound belt to the
// baggage exit. Arrival bags circulate on the two reclaim carousels.
//
// Everything is a function of the zone clock, so update(t) computes all
// poses from scratch (no accumulated state) and F8 simply restarts at t = 0.
#include "AirportGeometry.h"
#include "Motion.h"
#include "TerminalInterior.h"
#include <array>
#include <cmath>
#include <vector>

namespace team17 {

class TerminalFlow {
public:
    static constexpr int kRoutes = 3;                 // one per counter / gate / aircraft
    static constexpr int kPerRoute = 8;               // passengers in flight on each route
    static constexpr int kPassengers = kRoutes * kPerRoute;
    static constexpr float kCycle = 180.0f;           // s, every route repeats with this period
    static constexpr float kStagger = 0.75f;          // route offset, fraction of the same-route spacing
    static constexpr float kWalkSpeed = 1.3f;         // m/s, normal walking pace
    static constexpr float kStairSpeed = 0.7f;        // m/s along the stair slope
    static constexpr float kStride = 1.4f;            // m travelled per full leg cycle
    static constexpr float kLegSwing = 28.0f;         // deg, hip joint amplitude
    static constexpr float kArmSwing = 22.0f;         // deg, shoulder joint amplitude
    static constexpr float kTurnBlend = 0.45f;        // m either side of a corner for the heading blend
    static constexpr float kCounterPause = 7.0f;      // s at the check-in counter
    static constexpr float kBagHandOver = 2.5f;       // s into that pause the bag leaves the passenger
    static constexpr float kGatePause = 2.5f;         // s at the boarding-pass scanner
    static constexpr float kBeltSpeed = 0.9f;         // m/s, both baggage belts
    static constexpr float kBeltTop = 1.06f;          // m, belt surface height
    static constexpr float kMainBeltZ = 16.5f;        // outbound belt centre line
    static constexpr float kMainBeltEnd = -42.3f;     // bag leaves the belt here (outside the west wall)
    static constexpr float kCarouselSpeed = 0.45f;    // m/s on the reclaim carousel
    static constexpr int kCarouselBags = 5;           // bags on each carousel

    // Which floor a passenger is on, for visibility culling.
    enum Zone { kOutside, kGround, kStairs, kUpper, kAirside };

    struct Person {
        glm::vec3 p{0};       // feet, plot metres
        float heading = 0;    // deg about +y; 0 faces +z
        float swing = 0;      // deg, current hip angle
        bool active = false, suitcase = false;
        Zone zone = kOutside;
        int look = 0;         // clothing palette index
    };
    struct Bag { glm::vec3 p{0}; float heading = 0; int look = 0; bool active = false; };

    TerminalFlow() { build(); }

    void update(double clock) {
        const float t = static_cast<float>(std::fmod(clock, double(kCycle)));
        for (int r = 0; r < kRoutes; ++r)
            for (int k = 0; k < kPerRoute; ++k) {
                const int id = r * kPerRoute + k;
                // Same-route passengers are kCycle/kPerRoute = 22.5 s apart. Routes are offset by
                // kStagger of that spacing, chosen so people on crossing routes keep >= 1.3 m apart.
                float tau = std::fmod(t + k * (kCycle / kPerRoute) + r * (kStagger * kCycle / kPerRoute), kCycle);
                people_[id] = pose(routes_[r], tau);
                people_[id].look = id;
                bags_[id] = beltBag(r, tau - routes_[r].dropTime);
                bags_[id].look = id;
            }
        for (int c = 0; c < 2; ++c)
            for (int i = 0; i < kCarouselBags; ++i) {
                const float s = std::fmod(t * kCarouselSpeed + i * carouselLength() / kCarouselBags + c * 1.7f, carouselLength());
                carousel_[c * kCarouselBags + i] = carouselBag(c, s);
                carousel_[c * kCarouselBags + i].look = 5 + 3 * i + c;
            }
    }

    // show(zone) says whether that floor is being drawn this frame.
    template <class Shown> void draw(Shown shown) const {
        for (const auto& person : people_)
            if (person.active && shown(person.zone)) drawPerson(person);
        if (shown(kGround)) {
            for (const auto& bag : bags_) if (bag.active) drawBag(bag, true);
            for (const auto& bag : carousel_) drawBag(bag, true);
        }
    }

    const std::array<Person, kPassengers>& people() const { return people_; }
    const std::array<Bag, kPassengers>& bags() const { return bags_; }
    static float routeDuration(int r) { static TerminalFlow f; return f.routes_[r].duration; }
    static float bagDropTime(int r) { static TerminalFlow f; return f.routes_[r].dropTime; }

private:
    struct Point { glm::vec3 p; Zone zone; float pause = 0; float facing = 0; };
    struct Route {
        std::vector<Point> points;
        std::vector<float> start;     // s, time the passenger leaves points[i]
        float duration = 0, dropTime = 0, feedX = 0;
    };
    std::array<Route, kRoutes> routes_;
    std::array<Person, kPassengers> people_{};
    std::array<Bag, kPassengers> bags_{};
    std::array<Bag, 2 * kCarouselBags> carousel_{};

    static float headingOf(glm::vec3 d) { return std::atan2(d.x, d.z) * 180.0f / kPi; }
    static float angleLerp(float a, float b, float s) {
        float d = std::fmod(b - a + 540.0f, 360.0f) - 180.0f;
        return a + d * s;
    }

    void build() {
        for (int r = 0; r < kRoutes; ++r) {
            Route& route = routes_[r];
            const float lane = static_cast<float>(r - 1);              // -1, 0, +1: parallel lanes on shared corridors
            const float cx = TerminalInterior::counterX(r);             // check-in counter
            const float gx = TerminalInterior::gateX(r);                // level-1 gate
            const glm::vec3 bridge = TerminalInterior::bridgeStart(r);  // concourse end of the airbridge
            const glm::vec3 turn = TerminalInterior::bridgeEnd(r), door = TerminalInterior::boardingDoor(r);
            const float g = .3f, u = 4.3f;                              // ground and level-1 floor tops
            route.feedX = cx + 2.6f;
            auto& v = route.points;
            // Forecourt (from the street edge of the plot) and the 5 m main door at x = -18.
            v.push_back({{-11.0f + lane * .8f, g, 49.6f}, kOutside});
            v.push_back({{-17.2f + lane * .8f, g, 37.0f}, kOutside});
            v.push_back({{-18.0f + lane * .7f, g, 33.0f}, kGround});
            // Entry screening: through the body scanner and out of its east door.
            v.push_back({{-16.6f, g, 32.2f + lane * .55f}, kGround});
            v.push_back({{-13.6f, g, 32.2f + lane * .55f}, kGround});
            // Check-in queue, then the bag-drop position beside the counter.
            v.push_back({{cx + .6f, g, 27.6f}, kGround});
            v.push_back({{cx + .6f, g, 23.5f}, kGround});
            v.push_back({{cx + 1.2f, g, 23.1f}, kGround, kCounterPause, 180.0f});
            // Leave by the other side of the queue lane and walk west to the stair.
            v.push_back({{cx - .8f, g, 23.3f}, kGround});
            v.push_back({{cx - .8f, g, 27.4f}, kGround});
            v.push_back({{-16.0f, g, 26.2f + lane * .6f}, kGround});
            v.push_back({{-29.5f, g, 26.2f + lane * .6f}, kGround});
            v.push_back({{-31.0f, g, 31.8f + lane * .3f}, kGround});
            const float sx = -34.0f + lane * .9f;                       // stair lane
            v.push_back({{sx, g, 31.6f}, kGround});
            v.push_back({{sx, g, 30.8f}, kStairs});                     // first tread
            v.push_back({{sx, u, 20.8f}, kUpper});                      // top of the 20 steps (4 m)
            v.push_back({{sx, u, 19.9f}, kUpper});
            // Level 1: security gate x=-25.8, passport door x=-20, then along the gates.
            v.push_back({{-29.0f, u, 18.0f + lane * .5f}, kUpper});
            v.push_back({{-21.0f, u, 18.0f + lane * .5f}, kUpper});
            v.push_back({{-18.5f, u, 19.4f + lane * .5f}, kUpper});
            v.push_back({{gx, u, 19.4f + lane * .5f}, kUpper});
            v.push_back({{gx, u, 17.4f}, kUpper, kGatePause, 180.0f});  // scanner at the gate barrier
            v.push_back({{gx, u, 13.0f}, kAirside});
            v.push_back({{gx, u, 9.0f}, kAirside});                     // concourse centre line
            v.push_back({{bridge.x, u, 9.0f}, kAirside});
            v.push_back({bridge, kAirside});
            v.push_back({turn + glm::vec3(0, 0, .2f), kAirside});      // sloping bridge down to the cuff
            v.push_back({door, kAirside});
            v.push_back({door + glm::vec3(.9f, 0, 0), kAirside});      // inside the door: gone
            // Times: walking or stair speed per segment, plus the pauses.
            float time = 0;
            route.start.assign(v.size(), 0);
            for (size_t i = 0; i < v.size(); ++i) {
                if (v[i].pause == kCounterPause) route.dropTime = time + kBagHandOver;
                time += v[i].pause;
                route.start[i] = time;
                if (i + 1 < v.size()) time += glm::length(v[i + 1].p - v[i].p) / speed(v[i], v[i + 1]);
            }
            route.duration = time;
        }
    }
    static float speed(const Point& a, const Point& b) {
        return std::abs(b.p.y - a.p.y) > 1.0f && a.zone == kStairs ? kStairSpeed : kWalkSpeed;
    }

    Person pose(const Route& route, float tau) const {
        Person out;
        const auto& v = route.points;
        if (tau < 0 || tau >= route.duration) return out;
        out.active = true;
        out.suitcase = tau < route.dropTime;
        size_t i = 0;
        while (i + 1 < v.size() && tau >= route.start[i] + glm::length(v[i + 1].p - v[i].p) / speed(v[i], v[i + 1])) ++i;
        const float arrive = i == 0 ? 0.0f : route.start[i] - v[i].pause;
        if (tau < route.start[i] && tau >= arrive) {
            // Standing still at a counter or scanner; turn to face it in the first half second.
            out.p = v[i].p;
            const float in = i > 0 ? headingOf(v[i].p - v[i - 1].p) : 0.0f;
            out.heading = angleLerp(in, v[i].facing, motion::smoothstep((tau - arrive) / .5f));
            out.zone = v[i].zone;
            return out;
        }
        const glm::vec3 a = v[i].p, b = v[std::min(i + 1, v.size() - 1)].p;
        const float length = glm::length(b - a);
        const float along = (tau - route.start[i]) * speed(v[i], v[std::min(i + 1, v.size() - 1)]);
        const float s = length > 0 ? std::clamp(along / length, 0.0f, 1.0f) : 1.0f;
        out.p = a + (b - a) * s;
        out.zone = v[i].zone;
        // Heading follows the segment; within kTurnBlend of a corner it blends
        // into the next segment's direction so the body turns instead of snapping.
        float h = headingOf(b - a);
        const float toEnd = length - along;
        if (i + 2 < v.size() && toEnd < kTurnBlend && v[i + 1].pause == 0)
            h = angleLerp(h, headingOf(v[i + 2].p - b), .5f * (1 - toEnd / kTurnBlend));
        else if (i > 0 && along < kTurnBlend && v[i].pause == 0)
            h = angleLerp(headingOf(a - v[i - 1].p), h, .5f + .5f * along / kTurnBlend);
        out.heading = h;
        // Leg phase from distance walked along the route: feet never slide.
        const float walked = cumulative(route, i) + along;
        out.swing = kLegSwing * std::sin(motion::kTwoPi * walked / kStride);
        return out;
    }
    static float cumulative(const Route& route, size_t upTo) {
        float sum = 0;
        for (size_t j = 0; j < upTo; ++j) sum += glm::length(route.points[j + 1].p - route.points[j].p);
        return sum;
    }

    // Bag of route r, b seconds after it was handed over: down the feed belt
    // (-z, under the bag-wall port) then west along the outbound belt.
    Bag beltBag(int r, float b) const {
        Bag bag;
        if (b < 0) return bag;
        const float feedStart = 22.3f, feed = feedStart - kMainBeltZ;
        const float lane = (r - 1) * .3f;  // each feed keeps its own strip of the 1 m belt
        const float main = routes_[r].feedX - kMainBeltEnd;
        float s = b * kBeltSpeed;
        if (s > feed + main) return bag;
        bag.active = true;
        if (s < feed) { bag.p = {routes_[r].feedX, kBeltTop, feedStart - s}; bag.heading = 0; }
        else {
            // Ease onto the main belt's lane over the first 0.6 m after the junction.
            const float m = s - feed, slide = motion::smoothstep(m / .6f);
            bag.p = {routes_[r].feedX - m, kBeltTop, kMainBeltZ + lane * slide};
            bag.heading = 90.0f * slide;
        }
        return bag;
    }

    // Reclaim carousel: an 8 x 4.8 m racetrack (two 3.2 m straights joined by
    // half circles of radius 1.925 m on the belt centre line).
    static constexpr float kCarouselR = 1.925f, kCarouselHalf = 1.6f, kCarouselTop = .95f;
    static float carouselLength() { return 2 * 2 * kCarouselHalf + 2 * kPi * kCarouselR; }
    static Bag carouselBag(int c, float s) {
        Bag bag; bag.active = true;
        const float x0 = TerminalInterior::reclaimCenters()[c], z0 = 23.0f, straight = 2 * kCarouselHalf, arc = kPi * kCarouselR;
        glm::vec3 p;
        if (s < straight) { p = {kCarouselR, 0, -kCarouselHalf + s}; bag.heading = 0; }
        else if ((s -= straight) < arc) {
            const float a = s / kCarouselR;
            p = {kCarouselR * std::cos(a), 0, kCarouselHalf + kCarouselR * std::sin(a)};
            bag.heading = -a * 180.0f / kPi;
        } else if ((s -= arc) < straight) { p = {-kCarouselR, 0, kCarouselHalf - s}; bag.heading = 180; }
        else {
            const float a = (s - straight) / kCarouselR;
            p = {-kCarouselR * std::cos(a), 0, -kCarouselHalf - kCarouselR * std::sin(a)};
            bag.heading = 180.0f - a * 180.0f / kPi;
        }
        bag.p = {x0 + p.x, kCarouselTop, z0 + p.z};
        return bag;
    }

    // Open box: the four sides plus, optionally, the top. Limbs, bags and heads are
    // never seen from below and their ends are covered, so the hidden faces are
    // simply not sent (a person is 186 triangle corners instead of 252).
    static void shell(float x, float y, float z, float w, float h, float d, bool top) {
        const float x0 = x - w / 2, x1 = x + w / 2, y0 = y - h / 2, y1 = y + h / 2, z0 = z - d / 2, z1 = z + d / 2;
        glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);  glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
        glNormal3f(0, 0, -1); glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
        glNormal3f(1, 0, 0);  glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0); glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
        glNormal3f(-1, 0, 0); glVertex3f(x0, y0, z0); glVertex3f(x0, y0, z1); glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
        if (top) { glNormal3f(0, 1, 0); glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0); }
        glEnd();
    }
    static glm::vec3 bagColor(int look) {
        static const glm::vec3 palette[] = {{.72f, .20f, .18f}, {.16f, .30f, .52f}, {.20f, .22f, .24f}, {.85f, .62f, .16f},
                                            {.27f, .50f, .36f}, {.55f, .34f, .52f}, {.60f, .62f, .64f}, {.40f, .26f, .16f}};
        return palette[look % 8];
    }
    // Suitcase lying flat on a belt (lying=true) or upright on its wheels.
    static void suitcase(int look, bool lying) {
        const glm::vec3 c = bagColor(look);
        color(c.x, c.y, c.z);
        if (lying) { shell(0, .12f, 0, .30f, .24f, .52f, true); color(.12f, .14f, .15f); shell(0, .26f, .12f, .10f, .04f, .16f, true); }
        else { shell(0, .36f, 0, .34f, .52f, .22f, true); color(.12f, .14f, .15f); shell(0, .79f, -.04f, .04f, .34f, .04f, false); }
    }
    static void drawBag(const Bag& bag, bool lying) {
        MatrixScope m;
        glTranslatef(bag.p.x, bag.p.y, bag.p.z);
        glRotatef(bag.heading, 0, 1, 0);
        suitcase(bag.look, lying);
    }

    // Hierarchy: body T(p) Ry(heading)
    //              -> hip joints    T(+-.11, .90, 0) Rx(+-swing) -> legs
    //              -> shoulder joints T(+-.27, 1.47, 0) Rx(-+swing') -> arms
    //              -> suitcase pulled in the right hand, tilted back.
    static void drawPerson(const Person& person) {
        static const glm::vec3 shirts[] = {{.75f, .30f, .22f}, {.20f, .36f, .58f}, {.86f, .80f, .70f}, {.26f, .48f, .40f},
                                           {.55f, .42f, .62f}, {.90f, .66f, .25f}, {.32f, .34f, .38f}};
        static const glm::vec3 trousers[] = {{.16f, .18f, .22f}, {.30f, .32f, .40f}, {.40f, .33f, .24f}};
        static const glm::vec3 skins[] = {{.86f, .67f, .52f}, {.62f, .43f, .30f}, {.42f, .28f, .19f}, {.78f, .58f, .42f}};
        const glm::vec3 shirt = shirts[person.look % 7], legs = trousers[person.look % 3], skin = skins[person.look % 4];
        MatrixScope m;
        glTranslatef(person.p.x, person.p.y, person.p.z);
        glRotatef(person.heading, 0, 1, 0);
        for (int side : {-1, 1}) {
            MatrixScope hip;
            glTranslatef(side * .11f, .90f, 0);
            glRotatef(side * person.swing, 1, 0, 0);
            color(legs.x, legs.y, legs.z); shell(0, -.45f, 0, .15f, .90f, .17f, false);
        }
        color(shirt.x, shirt.y, shirt.z); shell(0, 1.20f, 0, .42f, .62f, .24f, true);
        for (int side : {-1, 1}) {
            MatrixScope shoulder;
            glTranslatef(side * .27f, 1.47f, 0);
            // Arms swing against the legs; the right hand holding the suitcase handle hangs still.
            const bool holding = person.suitcase && side == 1;
            glRotatef(holding ? 0.0f : -side * person.swing * (kArmSwing / kLegSwing), 1, 0, 0);
            color(shirt.x * .85f, shirt.y * .85f, shirt.z * .85f); shell(0, -.30f, 0, .11f, .60f, .13f, false);
        }
        if (person.suitcase) {
            // Pulled on its wheels 0.42 m behind, tilted 25 deg so the handle top
            // (0, .96, -.04) meets the hand at (.27, .87, 0): Rx(25) lifts it to z = -.01.
            MatrixScope bag;
            glTranslatef(.30f, 0, -.42f);
            glRotatef(25, 1, 0, 0);
            suitcase(person.look, false);
        }
        color(skin.x, skin.y, skin.z); shell(0, 1.65f, .01f, .20f, .24f, .22f, false);
        color(.14f, .11f, .09f); shell(0, 1.79f, -.02f, .22f, .07f, .24f, true);
    }
};

} // namespace team17
