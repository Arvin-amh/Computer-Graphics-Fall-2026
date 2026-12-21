#pragma once
// A taxiing airliner led by a follow-me car around the closed Bezier taxi
// circuit (Paths.h). Both face the direction of the curve derivative B'(u).
// Constant speed uses the arc-length table: s advances by v dt metres and is
// turned into the parameter u. Key C switches to the naive version, u
// advancing at a constant rate, to compare: there the aircraft rushes along
// the straights and crawls through the turns.
#include "AirportGeometry.h"
#include "Paths.h"
#include "Motion.h"

namespace team17 {

class TaxiCircuit {
public:
    static constexpr float kTaxiSpeed = 8.0f;        // m/s (about 15 kt), a brisk taxi
    static constexpr float kFollowMeLead = 26.0f;    // m along the path ahead of the nose gear
    static constexpr float kAircraftHeight = 2.85f;  // m, fuselage axis above the ground (same as the stands)
    static constexpr float kWheelRadius = 0.33f;     // m, follow-me car wheel
    static constexpr float kPathHeight = 0.32f;      // m, the drawn curve floats just above the paving
    static constexpr float kDemoT = 0.5f;            // de Casteljau parameter shown with P
    static constexpr int kDemoSegment = 1;           // west turn, first quarter circle

    TaxiCircuit() : path_(paths::taxiPath()) {}
    const curves::BezierPath& path() const { return path_; }

    void reset() {
        distance_ = 0.0f; parameter_ = 0.0f; constantSpeed_ = true; wheelAngle_ = 0.0f; beacon_ = 0.0f;
        aircraft_ = pose(0.0f); car_ = pose(path_.parameterAt(kFollowMeLead)); speed_ = 0.0f;
    }
    void toggleConstantSpeed() {
        // Keep the aircraft where it is; only the way it advances changes.
        if (constantSpeed_) parameter_ = path_.parameterAt(distance_);
        else distance_ = path_.distanceAt(parameter_);
        constantSpeed_ = !constantSpeed_;
    }
    bool constantSpeed() const { return constantSpeed_; }

    void update(float dt, double t) {
        const glm::vec3 before = aircraft_.position;
        if (constantSpeed_) {
            distance_ = std::fmod(distance_ + kTaxiSpeed * dt, path_.length());
            parameter_ = path_.parameterAt(distance_);
        } else {
            // Same average speed, but the parameter (not the distance) is uniform.
            const float rate = path_.segments() * kTaxiSpeed / path_.length();  // parameter units per second
            parameter_ = std::fmod(parameter_ + rate * dt, float(path_.segments()));
            distance_ = path_.distanceAt(parameter_);
        }
        aircraft_ = pose(parameter_);
        speed_ = dt > 0 ? glm::length(aircraft_.position - before) / dt : 0.0f;
        // The car keeps a fixed distance ahead, so it moves at the aircraft's speed.
        car_ = pose(path_.parameterAt(distance_ + kFollowMeLead));
        wheelAngle_ = std::fmod(wheelAngle_ + glm::degrees(speed_ / kWheelRadius) * dt, 360.0f);  // omega = v / r
        beacon_ = 0.5f + 0.5f * std::sin(motion::kTwoPi * float(std::fmod(t, 1.0)));
    }
    float speed() const { return speed_; }
    glm::vec3 aircraftPosition() const { return aircraft_.position; }
    glm::vec3 carPosition() const { return car_.position; }

    template <class F> void drawAircraft(F airliner) const {
        MatrixScope m;
        glTranslatef(aircraft_.position.x, kAircraftHeight, aircraft_.position.z);
        glRotatef(aircraft_.yaw, 0, 1, 0);
        airliner();
        glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);  // red anti-collision beacon pulses while moving
        const GLfloat glow[] = {.9f * beacon_, .05f, .03f, 1};
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glow);
        color(.6f, .05f, .03f); box(0, 1.55f, -1.5f, .22f, .16f, .32f);
        glPopAttrib();
    }
    void drawFollowMe() const {
        MatrixScope m;  // root: car body on the path, facing B'(u)
        glTranslatef(car_.position.x, 0, car_.position.z);
        glRotatef(car_.yaw, 0, 1, 0);
        color(.95f, .78f, .10f); box(0, .72f, 0, 1.8f, .7f, 4.2f);
        color(.93f, .74f, .10f); box(0, 1.33f, -.35f, 1.62f, .55f, 2.1f);
        color(.20f, .30f, .36f); box(0, 1.35f, .74f, 1.5f, .45f, .05f);  // windscreen
        // "FOLLOW ME" chequer board on the roof.
        color(.08f, .09f, .10f); box(0, 2.07f, -.35f, 1.44f, .48f, .05f);
        color(.97f, .82f, .12f);
        for (int i = 0; i < 6; ++i) for (int j = 0; j < 2; ++j) {
            if ((i + j) % 2) continue;
            const float x = -.72f + i * .24f, y = 1.83f + j * .24f;
            for (float z : {-.32f, -.38f}) {  // yellow squares on both faces of the board
                glNormal3f(0, 0, z > -.35f ? 1.0f : -1.0f); glBegin(GL_QUADS);
                glVertex3f(x, y, z); glVertex3f(x + .24f, y, z); glVertex3f(x + .24f, y + .24f, z); glVertex3f(x, y + .24f, z);
                glEnd();
            }
        }
        color(.15f, .15f, .16f); box(0, 1.67f, -.35f, .06f, .12f, .06f);
        glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
        const GLfloat glow[] = {.95f * beacon_, .55f * beacon_, .05f, 1};
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glow);
        color(.9f, .55f, .05f); box(0, 1.66f, .4f, 1.1f, .1f, .18f);
        glPopAttrib();
        // Child level: four wheels turning at omega = v / r about their axles.
        for (int side : {-1, 1}) for (float z : {1.35f, -1.35f}) {
            MatrixScope w;
            glTranslatef(side * .92f, kWheelRadius, z);
            glRotatef(wheelAngle_, 1, 0, 0);
            glRotatef(90, 0, 0, 1);
            glTranslatef(0, -.11f, 0);
            color(.08f, .08f, .09f); closedCylinder(kWheelRadius, .22f, 8);
            color(.80f, .80f, .78f); box(0, .11f - side * .12f, 0, .5f, .02f, .09f);  // hub bar on the outer face shows the spin
        }
    }

    // Key P: the curve, its control polygon and points, the de Casteljau
    // construction with a small sphere at B(0.5) of one segment, and two rows
    // of ticks: red at equal steps of u, green at equal steps of arc length.
    void drawPath() const {
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
        glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
        const float y = kPathHeight;
        auto vertex = [y](glm::vec3 p, float lift = 0) { glVertex3f(p.x, y + lift, p.z); };
        glLineWidth(3);
        glColor3f(.10f, .85f, .95f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < path_.segments(); ++i)
            for (int k = 0; k < 20; ++k) vertex(path_.segment(i).point(k / 20.0f));
        glEnd();
        glLineWidth(1.5f);
        glEnable(GL_LINE_STIPPLE); glLineStipple(2, 0x00FF);
        glColor3f(.95f, .35f, .85f);
        for (int i = 0; i < path_.segments(); ++i) {
            glBegin(GL_LINE_STRIP); for (const glm::vec3& p : path_.segment(i).p) vertex(p, .05f); glEnd();
        }
        glDisable(GL_LINE_STIPPLE);
        for (int i = 0; i < path_.segments(); ++i)
            for (int k = 0; k < 3; ++k) {  // P3 is P0 of the next segment
                const glm::vec3 p = path_.segment(i).p[k];
                if (k == 0) glColor3f(1, 1, 1); else glColor3f(.95f, .35f, .85f);
                box(p.x, y + .25f, p.z, .5f, .5f, .5f);
            }
        // de Casteljau at t = 0.5 on the demonstration segment.
        const auto c = path_.segment(kDemoSegment).deCasteljau(kDemoT);
        glLineWidth(4);
        glColor3f(.98f, .80f, .20f);  // round 1: P01 P12 P23
        glBegin(GL_LINE_STRIP); for (const glm::vec3& p : c.first) vertex(p, .1f); glEnd();
        for (const glm::vec3& p : c.first) box(p.x, y + .2f, p.z, .35f, .35f, .35f);
        glColor3f(.30f, .95f, .35f);  // round 2: P012 P123
        glBegin(GL_LINES); vertex(c.second[0], .12f); vertex(c.second[1], .12f); glEnd();
        for (const glm::vec3& p : c.second) box(p.x, y + .2f, p.z, .35f, .35f, .35f);
        { MatrixScope m; glTranslatef(c.point.x, y + .4f, c.point.z); glColor3f(1, .2f, .2f); shapes::sphere(.4f, 8, 4); }
        // Equal-u ticks (red, outside) against equal-s ticks (green, inside).
        constexpr int kTicks = 36;
        glBegin(GL_LINES);
        for (int k = 0; k < kTicks; ++k) {
            const auto a = path_.atParameter(path_.segments() * float(k) / kTicks);
            const auto b = path_.atDistance(path_.length() * float(k) / kTicks);
            const glm::vec3 na = glm::normalize(glm::vec3(a.tangent.z, 0, -a.tangent.x));
            const glm::vec3 nb = glm::normalize(glm::vec3(b.tangent.z, 0, -b.tangent.x));
            glColor3f(1, .25f, .2f); vertex(a.position + 1.2f * na); vertex(a.position + 2.6f * na);
            glColor3f(.3f, 1, .3f); vertex(b.position - 1.2f * nb); vertex(b.position - 2.6f * nb);
        }
        glEnd();
        glPopAttrib();
    }

private:
    struct Pose { glm::vec3 position; float yaw; };
    curves::BezierPath path_;
    float distance_ = 0, parameter_ = 0, speed_ = 0, wheelAngle_ = 0, beacon_ = 0;
    bool constantSpeed_ = true;
    Pose aircraft_{}, car_{};

    Pose pose(float u) const {
        const auto s = path_.atParameter(u);
        return {s.position, curves::headingDegrees(s.tangent)};
    }
};

}  // namespace team17
