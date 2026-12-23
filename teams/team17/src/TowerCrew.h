#pragma once
// Phase 2: the control tower at work. A panoramic lift carries the controllers
// between the bench at the foot of the tower and the control room.
//
// Four controllers share the three consoles. Every kShift seconds the rested one
// rides up, waits beside a console, takes the seat of the colleague who has been
// there longest, and that colleague rides the same lift down for a break outside.
// So trip k is made by controller k % 4 to console k % 3, and nobody ever appears
// or vanishes: each person's plan is a closed loop of four shifts.
// A supervisor stands at the window and turns to follow the aircraft that moves.
//
// Coordinates are those of the tower: origin at the middle of its base.
#include "FlightOps.h"
#include "Plan.h"
#include <array>

namespace team17 {

class TowerCrew {
public:
    static constexpr glm::vec3 kTower{66, 0, -26};              // m, plot coordinates of the origin
    static constexpr float kBase = .4f, kRoom = 15.85f;         // m, floors of the base and of the control room
    static constexpr float kCabLow = .48f, kTravel = kRoom - kCabLow;   // m, cab floor at the bottom, lift travel
    static constexpr float kShift = 75, kRide = 10, kDoor = .9f;        // s
    static constexpr float kPace = 1.3f;                        // m/s
    static constexpr float kTurnRate = 70;                      // deg/s, supervisor
    static constexpr int kConsoles = 3, kControllers = 4;
    static constexpr glm::vec3 kSupervisor{5.15f, kRoom, -3.45f};
    static constexpr glm::vec3 kBench{3.6f, kBase, -2.0f};
    static float consoleX(int c) { return -1.5f + 2.5f * c; }

    TowerCrew() { for (int c = 0; c < kConsoles; ++c) build(c); }

    void reset() { heading_ = 180; raise_ = 0; }
    void update(float dt, double clock, const FlightOps& flights) {
        const long k = long(std::floor(clock / kShift));
        const float tau = float(clock - double(k) * kShift);
        const Trip& trip = trips_[mod(k, kConsoles)];
        lift_ = kTravel * motion::smoothstep((tau - trip.up) / kRide) * (1 - motion::smoothstep((tau - trip.down) / kRide));
        lower_ = std::max(pulse(tau, trip.in), pulse(tau, trip.out));
        upper_ = pulse(tau, trip.room);
        for (int i = 0; i < kControllers; ++i) {
            const long since = mod(k - i, kControllers), start = k - since;   // this person's latest trip
            Place place;
            Pose& q = pose_[i];
            if (!trips_[mod(start, kConsoles)].plan.at(float(clock - double(start) * kShift), q, place)) q.kind = Pose::kHidden;
            q.look = 1 + 8 * i;   // the airport's blue uniform
            if (std::abs(q.p.x) < .85f && std::abs(q.p.z) < .95f) q.p.y = kCabLow + lift_;   // standing in the cab
        }
        // Follow the moving aircraft; with none, look at the runway.
        float want = 180, raise = 0;
        for (int r = 0; r < 3; ++r) if (!flights.aircraft(r).parked) {
            const glm::vec3 d = flights.aircraft(r).p - (kTower + kSupervisor);
            want = Plan::headingOf(d);
            raise = flights.aircraft(r).airborne ? 1.0f : 0.0f;
        }
        const float turn = std::fmod(want - heading_ + 540.0f + 360.0f, 360.0f) - 180.0f;
        heading_ = std::fmod(heading_ + std::clamp(turn, -kTurnRate * dt, kTurnRate * dt) + 360.0f, 360.0f);
        raise_ += std::clamp(raise - raise_, -dt, dt);   // 1 s to raise or lower the pointing arm
    }

    // Everything that moves, seen from eye (tower coordinates).
    void draw(glm::vec3 eye) const {
        drawLift();
        for (const Pose& q : pose_) Walker::draw(q, Walker::lodFor(glm::length(eye - q.p)));
        Pose s;
        s.p = kSupervisor; s.heading = heading_; s.kind = Pose::kBrowse; s.lift = raise_; s.look = 41;
        Walker::draw(s, Walker::lodFor(glm::length(eye - s.p)));
        drawGlass();
    }
    // The bench at the foot of the tower, looking at the runway (static).
    static void drawBench() {
        color(.60f, .43f, .26f);
        box(kBench.x, kBase + .42f, kBench.z, 1.9f, .08f, .50f);
        box(kBench.x, kBase + .80f, kBench.z + .27f, 1.9f, .42f, .06f);
        color(.30f, .38f, .40f);
        for (int s : {-1, 1}) box(kBench.x + s * .8f, kBase + .20f, kBench.z + .05f, .08f, .40f, .44f);
    }

    const Pose& controller(int i) const { return pose_[i]; }
    float lift() const { return lift_; }
    float lowerDoor() const { return lower_; }
    float upperDoor() const { return upper_; }
    float breakLength(int c) const { return trips_[c].rest; }

private:
    struct Window { float a = 0, b = 0; };   // s after the trip starts: door begins to open, begins to close
    struct Trip {
        Plan plan;                 // of the controller who rides up, over four shifts
        Window in, room, out;      // lower door, upper door, lower door again
        float up = 0, down = 0;    // s, the cab starts to move
        float rest = 0;            // s on the bench
    };
    std::array<Trip, kConsoles> trips_;
    std::array<Pose, kControllers> pose_{};
    float lift_ = 0, lower_ = 0, upper_ = 0, heading_ = 180, raise_ = 0;

    static long mod(long a, long n) { return ((a % n) + n) % n; }
    static float pulse(float t, Window w) { return motion::smoothstep((t - w.a) / kDoor) * (1 - motion::smoothstep((t - w.b) / kDoor)); }

    void build(int c) {
        Trip& T = trips_[c];
        const float x = consoleX(c), y = kRoom;
        const glm::vec3 bench{kBench.x, kBase, kBench.z - .75f}, corner{4.6f, kBase, -2.4f}, side{4.4f, kBase, 3.4f}, front{.1f, kBase, 3.4f};
        const glm::vec3 sill{.05f, kBase, 1.75f}, cab{0, kCabLow, -.1f}, cabTop{0, y, -.1f}, landing{0, y, 1.9f};
        // The seat is entered from the side away from the lift head.
        const glm::vec3 beside{x + (c == 0 ? -.75f : .75f), y, -1.7f}, seat{x, y + .56f, -1.85f};
        const glm::vec3 wait = c == 0 ? glm::vec3(-3.1f, y, -1.0f) : c == 1 ? glm::vec3(2.7f, y, -.6f) : glm::vec3(5.2f, y, -1.0f);
        const std::vector<glm::vec3> arrive = c == 0 ? std::vector<glm::vec3>{landing, {-2.7f, y, 1.9f}, wait}
                                            : c == 1 ? std::vector<glm::vec3>{landing, {2.5f, y, 1.9f}, wait}
                                                     : std::vector<glm::vec3>{landing, {4.7f, y, 1.9f}, wait};
        const std::vector<glm::vec3> leave = c == 0 ? std::vector<glm::vec3>{{-1.8f, y, 0}, {-1.5f, y, 1.9f}, landing, cabTop}
                                           : c == 1 ? std::vector<glm::vec3>{{1.5f, y, 0}, {1.4f, y, 1.9f}, landing, cabTop}
                                                    : std::vector<glm::vec3>{{3.3f, y, 0}, {1.6f, y, 1.9f}, landing, cabTop};
        PlanBuilder b(T.plan, 0, bench, kApron);
        b.go({corner, side, front}, kPace);
        T.in.a = b.t;
        b.go({sill, cab}, kPace);
        T.in.b = b.t + .2f;
        T.up = T.in.b + kDoor + .1f;
        T.room.a = T.up + kRide + .1f;
        b.until(T.room.a + kDoor * .8f, Pose::kStand, 0);
        b.jump(cabTop, kApron).go(arrive, kPace);
        const float handover = b.t + 1.0f;                       // the colleague gets up
        b.until(handover + 2.0f, Pose::kStand, 180);
        b.go({beside}, kPace).sit(seat, 180, 3 * kShift + handover);
        // Three shifts later the next one stands here, and the same lift waits upstairs.
        b.go(leave, kPace);
        T.room.b = b.t - 3 * kShift + .2f;
        T.down = T.room.b + kDoor + .1f;
        T.out.a = T.down + kRide + .1f;
        b.until(3 * kShift + T.out.a + kDoor * .8f, Pose::kStand, 0);
        b.jump(cab, kApron).go({sill}, kPace);
        T.out.b = b.t - 3 * kShift + .2f;
        b.go({front, side, corner, bench}, kPace);
        T.rest = 4 * kShift - b.t;
        b.sit({kBench.x, kBase + .52f, kBench.z}, 180, 4 * kShift);
    }

    // Two leaves that slide apart telescopically behind the jambs; open 0..1.
    static void doors(float y, float z, float height, float open) {
        const float w = .84f - .72f * open;
        color(.40f, .52f, .56f);
        for (int s : {-1, 1}) box(s * (.86f - w / 2), y + height / 2, z, w - .01f, height, .06f);
    }
    void drawLift() const {
        const float y = kCabLow + lift_;
        color(.55f, .62f, .62f); box(0, y - .04f, -.05f, 1.68f, .08f, 1.9f);
        color(.42f, .51f, .53f); box(0, y + 2.42f, -.05f, 1.68f, .08f, 1.9f);
        color(.80f, .83f, .78f); box(0, y + 1.19f, -.97f, 1.68f, 2.38f, .06f);
        color(.85f, .69f, .28f); box(0, y + 1.0f, -.90f, 1.4f, .06f, .05f);                       // handrail
        color(.42f, .51f, .53f); for (int s : {-1, 1}) box(s * .81f, y + 1.19f, .87f, .06f, 2.38f, .06f);   // front posts
        doors(kBase, 1.12f, 2.5f, lower_);
        doors(kRoom, 1.05f, 2.02f, upper_);
    }
    // Glass front of the shaft and sides of the cab, blended after the cab and the riders.
    void drawGlass() const {
        const float y = kCabLow + lift_;
        GlassScope g;
        glBegin(GL_QUADS);
        glColor4f(.55f, .75f, .80f, .22f);
        for (float x : {-.83f, .83f}) { glVertex3f(x, y, -.95f); glVertex3f(x, y, .87f); glVertex3f(x, y + 2.38f, .87f); glVertex3f(x, y + 2.38f, -.95f); }
        glColor4f(.30f, .61f, .70f, .18f);
        glVertex3f(-.9f, 3.3f, 2.0f); glVertex3f(.9f, 3.3f, 2.0f); glVertex3f(.9f, 15.55f, 2.0f); glVertex3f(-.9f, 15.55f, 2.0f);
        glEnd();
    }
};

}  // namespace team17
