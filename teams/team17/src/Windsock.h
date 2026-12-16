#pragma once
// Airfield windsock: a hierarchical model with five levels.
//   level 0  mast (root)          T(kPosition)
//   level 1  swivel head          T(0, kMastHeight, 0) Ry(yaw)          joint 1: yaw follows the wind
//   level 2  sock segment 0       Rz(-droop0) Ry(wiggle0)                joint 2: droop at the mouth ring
//   level 3+ sock segments 1..4   T(kSegmentLength, 0, 0) Rz(-(droop_i - droop_(i-1))) Ry(wiggle_i)
// Every segment hinges at its own front ring (its local origin), so a joint
// rotates the segment about that ring, not about the segment's centre.
// Moving the root moves the whole windsock; turning the swivel turns the sock.
#include "AirportGeometry.h"
#include "Wind.h"
#include <array>

namespace team17 {

class Windsock {
public:
    static constexpr glm::vec3 kPosition{-46.0f, 0.0f, -20.0f};  // m, beside the hangar, airside
    static constexpr float kMastHeight = 6.4f;      // m
    static constexpr int kSegments = 5;
    static constexpr float kSegmentLength = 0.72f;  // m, sock is 3.6 m long
    static constexpr float kMouthRadius = 0.42f;    // m
    static constexpr float kTailRadius = 0.16f;     // m
    static constexpr float kSwivelLag = 0.6f;       // s, the head turns a little after the wind
    static constexpr float kSegmentLag = 0.22f;     // s per segment, follow-through toward the tail
    static constexpr float kDroopCalm = 78.0f;      // deg below horizontal in calm air
    static constexpr float kDroopFull = 4.0f;       // deg when the wind reaches kFullSpeed
    static constexpr float kFullSpeed = 7.5f;       // m/s, sock fully inflated (about 15 kt)
    static constexpr float kFlutterPeriod = 0.7f;   // s
    static constexpr float kFlutterDegrees = 4.0f;  // deg at full wind

    // Droop angle of a segment for a wind speed: linear between calm and full.
    static float droopFor(float speed) {
        return motion::lerp(kDroopCalm, kDroopFull, motion::clamp01(speed / kFullSpeed));
    }
    void update(double t) {
        yaw_ = Wind::heading(t - kSwivelLag);
        float previous = 0.0f;
        for (int i = 0; i < kSegments; ++i) {
            const double ti = t - kSwivelLag - kSegmentLag * i;
            const float speed = Wind::speed(ti);
            const float droop = droopFor(speed);
            relative_[i] = droop - previous;  // joint angle relative to the parent segment
            previous = droop;
            wiggle_[i] = kFlutterDegrees * motion::clamp01(speed / kFullSpeed)
                       * std::sin(motion::kTwoPi * float(std::fmod(t, double(kFlutterPeriod))) / kFlutterPeriod + 1.3f * i);
        }
    }
    float yaw() const { return yaw_; }
    float mouthDroop() const { return relative_[0]; }

    void draw() const {
        MatrixScope root;
        glTranslatef(kPosition.x, kPosition.y, kPosition.z);           // level 0: mast
        color(.55f, .57f, .54f); box(0, .1f, 0, 1.4f, .2f, 1.4f);
        color(.86f, .87f, .84f); closedCylinder(.07f, kMastHeight, 8);
        color(.92f, .30f, .16f); for (float y : {1.6f, 3.2f, 4.8f}) box(0, y, 0, .16f, .3f, .16f);
        glTranslatef(0, kMastHeight, 0);                                // level 1: swivel head
        glRotatef(yaw_, 0, 1, 0);
        color(.30f, .32f, .33f); box(0, .05f, 0, .22f, .14f, .22f); box(.22f, 0, 0, .44f, .06f, .06f);
        glTranslatef(.42f, 0, 0);                                       // mouth ring sits on the hinge
        ring(kMouthRadius);
        for (int i = 0; i < kSegments; ++i) {                           // levels 2 .. 6: sock segments
            if (i > 0) glTranslatef(kSegmentLength, 0, 0);              // hinge = front ring of segment i
            glRotatef(-relative_[i], 0, 0, 1);                          // droop (rotation about the ring)
            glRotatef(wiggle_[i], 0, 1, 0);                             // flutter
            const float r0 = radius(i), r1 = radius(i + 1);
            if (i % 2 == 0) color(.96f, .42f, .12f); else color(.95f, .94f, .90f);
            frustum(r0, r1, kSegmentLength);
        }
    }

private:
    float yaw_ = 0.0f;
    std::array<float, kSegments> relative_{}, wiggle_{};

    static float radius(int ring) { return motion::lerp(kMouthRadius, kTailRadius, float(ring) / kSegments); }
    // Open cone frustum along +x, both sides drawn so the inside of the sock shows.
    static void frustum(float r0, float r1, float length) {
        constexpr int kSides = 8;
        glBegin(GL_QUAD_STRIP);
        for (int k = 0; k <= kSides; ++k) {
            const float a = motion::kTwoPi * k / kSides, c = std::cos(a), s = std::sin(a);
            glNormal3f(0, c, s);
            glVertex3f(0, r0 * c, r0 * s);
            glVertex3f(length, r1 * c, r1 * s);
        }
        glEnd();
    }
    static void ring(float r) {
        color(.28f, .30f, .31f);
        glBegin(GL_QUAD_STRIP);
        for (int k = 0; k <= 10; ++k) {
            const float a = motion::kTwoPi * k / 10, c = std::cos(a), s = std::sin(a);
            glNormal3f(0, c, s);
            glVertex3f(-.03f, (r + .02f) * c, (r + .02f) * s);
            glVertex3f(.03f, (r + .02f) * c, (r + .02f) * s);
        }
        glEnd();
    }
};

}  // namespace team17
