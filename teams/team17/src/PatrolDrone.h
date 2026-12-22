#pragma once
// Bird-control patrol drone flying a closed Catmull-Rom loop through six
// waypoints (Paths.h), converted to cubic Bezier segments, at constant speed.
// Hierarchy: body (root on the path, heading from B'(u), banked into turns)
//   -> four arms (fixed 45, 135, 225, 315 deg) -> rotor (spins about its own mast).
#include "AirportGeometry.h"
#include "Paths.h"
#include "Motion.h"
#include <array>

namespace team17 {

class PatrolDrone {
public:
    // One lap takes 50 s, half the spacing of the flights (FlightOps), so the drone
    // is always in the same part of its loop during a take-off or an approach.
    static constexpr float kLap = 50.0f;           // s, 5.72 m/s along the loop
    static constexpr float kLapOffset = 40.0f;     // s, keeps it clear of both
    static constexpr float kRotorRate = 2520.0f;   // deg/s shown (7 rev/s; real blades would only blur)
    static constexpr float kArm = 0.55f;           // m, body centre to rotor axis (model units)
    static constexpr float kScale = 1.8f;          // model -> metres: a 2 m wide bird-control drone
    static constexpr float kMaxBank = 25.0f;       // deg
    static constexpr float kBankResponse = 2.5f;   // 1/s, bank follows the needed angle smoothly
    static constexpr float kGravity = 9.81f;       // m/s^2

    PatrolDrone() : path_(paths::dronePath()) {}
    const curves::BezierPath& path() const { return path_; }

    void reset() { distance_ = at(0); rotor_ = 0; bank_ = 0; pose(); heading_ = targetHeading_; }

    void update(float dt, double clock) {
        const float before = targetHeading_;
        distance_ = at(clock);
        pose();
        // Coordinated turn: bank angle phi with tan(phi) = v * yawRate / g.
        float turn = targetHeading_ - before;
        turn -= 360.0f * std::round(turn / 360.0f);
        const float yawRate = dt > 0 ? glm::radians(turn) / dt : 0.0f;
        const float wanted = std::clamp(glm::degrees(std::atan(path_.length() / kLap * yawRate / kGravity)), -kMaxBank, kMaxBank);
        bank_ += (wanted - bank_) * std::min(1.0f, kBankResponse * dt);
        heading_ = targetHeading_;
        rotor_ = std::fmod(rotor_ + kRotorRate * dt, 360.0f);
    }

    void draw() const {
        MatrixScope root;
        glTranslatef(position_.x, position_.y, position_.z);
        glRotatef(heading_, 0, 1, 0);     // nose (+z) along B'(u)
        glRotatef(-pitch_, 1, 0, 0);      // climb / descend with the path
        glRotatef(-bank_, 0, 0, 1);       // lean into the turn
        glScalef(kScale, kScale, kScale);
        color(.92f, .93f, .90f); box(0, 0, 0, .42f, .16f, .62f);
        color(.20f, .22f, .24f); box(0, -.12f, .18f, .16f, .12f, .16f);  // camera pod
        color(.95f, .45f, .10f); box(0, .1f, 0, .26f, .05f, .3f);
        for (int k = 0; k < 4; ++k) {
            MatrixScope arm;                 // level 1: arm
            glRotatef(45.0f + 90.0f * k, 0, 1, 0);
            color(.25f, .27f, .29f); box(0, 0, kArm * .5f, .06f, .05f, kArm);
            glTranslatef(0, .08f, kArm);      // level 2: rotor on the arm tip
            color(.25f, .27f, .29f); box(0, -.03f, 0, .07f, .08f, .07f);
            glRotatef((k % 2 ? 1.0f : -1.0f) * rotor_, 0, 1, 0);  // neighbours counter-rotate
            color(.12f, .12f, .13f); box(0, .02f, 0, .5f, .012f, .05f);
            {
                GlassScope blur;
                glColor4f(.6f, .62f, .65f, .22f);
                glBegin(GL_POLYGON);
                for (int i = 0; i < 10; ++i) { const float a = motion::kTwoPi * i / 10; glVertex3f(.26f * std::cos(a), .02f, .26f * std::sin(a)); }
                glEnd();
            }
        }
    }

    // Key P: the Catmull-Rom loop, its waypoints, the Bezier controls of
    // segment 0 and the tangent line through waypoint 0 that shows C1.
    void drawPath() const {
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
        glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
        auto vertex = [](glm::vec3 p) { glVertex3f(p.x, p.y, p.z); };
        glLineWidth(2.5f);
        glColor3f(.98f, .55f, .15f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < path_.segments(); ++i)
            for (int k = 0; k < 16; ++k) vertex(path_.segment(i).point(k / 16.0f));
        glEnd();
        glColor3f(1, .9f, .3f);
        for (const glm::vec3& q : paths::droneWaypoints()) box(q.x, q.y, q.z, .8f, .8f, .8f);
        const auto& s0 = path_.segment(0);
        const auto& last = path_.segment(path_.segments() - 1);
        glColor3f(.3f, .8f, 1);
        glBegin(GL_LINE_STRIP); for (const glm::vec3& p : s0.p) vertex(p); glEnd();
        for (int k : {1, 2}) box(s0.p[k].x, s0.p[k].y, s0.p[k].z, .5f, .5f, .5f);
        glColor3f(1, 1, 1);
        glBegin(GL_LINES); vertex(last.p[2]); vertex(s0.p[1]); glEnd();  // P2 of the last, Q0, P1 of the first: one line
        box(last.p[2].x, last.p[2].y, last.p[2].z, .4f, .4f, .4f);
        glPopAttrib();
    }

private:
    curves::BezierPath path_;
    float distance_ = 0, rotor_ = 0, bank_ = 0, heading_ = 0, targetHeading_ = 0, pitch_ = 0;
    glm::vec3 position_{0};

    float at(double clock) const { return path_.length() * float(std::fmod(clock + kLapOffset, double(kLap)) / kLap); }
    void pose() {
        const auto s = path_.atDistance(distance_);
        position_ = s.position;
        targetHeading_ = curves::headingDegrees(s.tangent);
        pitch_ = glm::degrees(std::atan2(s.tangent.y, glm::length(glm::vec2(s.tangent.x, s.tangent.z))));
    }
};

}  // namespace team17
