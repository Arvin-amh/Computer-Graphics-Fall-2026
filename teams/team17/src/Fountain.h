#pragma once
// Forecourt fountain: a particle system with a fixed pool.
// Every particle is integrated with explicit Euler using the frame's dt:
//   a = g + kDrag (w - v)        gravity plus air drag toward the moving air
//   v <- v + a dt
//   p <- p + v dt
// g = (0, -9.81, 0) m/s^2. w is the shared airport wind, reduced because the
// terminal shelters the forecourt. A particle dies when it falls back into the
// basin or when its random lifetime ends; its slot is then reused.
#include "AirportGeometry.h"
#include "Wind.h"
#include <array>
#include <random>

namespace team17 {

class Fountain {
public:
    static constexpr glm::vec3 kPosition{-18.0f, 0.0f, 47.2f};  // m, at the end of the zebra crossing
    static constexpr int kPoolSize = 320;            // fixed pool, never grows
    static constexpr float kEmitRate = 170.0f;       // particles per second
    static constexpr float kGravity = 9.81f;         // m/s^2
    static constexpr float kDrag = 0.22f;            // 1/s, linear drag coefficient
    static constexpr float kShelter = 0.35f;         // forecourt feels 35 % of the airfield wind
    static constexpr float kBasinRadius = 1.4f;      // m
    static constexpr float kWaterLevel = 0.52f;      // m above ground
    static constexpr float kNozzleHeight = 0.95f;    // m, top of the central nozzle
    // Central jet: random direction within kJetCone of vertical, random speed.
    static constexpr float kJetCone = 7.0f;          // deg
    static constexpr float kJetSpeedMin = 6.2f, kJetSpeedMax = 7.4f;     // m/s
    // Ring jets: six nozzles on a 0.95 m ring, aimed up and inward.
    static constexpr float kRingRadius = 0.95f;      // m
    static constexpr float kRingTiltMin = 18.0f, kRingTiltMax = 30.0f;   // deg from vertical
    static constexpr float kRingSpeedMin = 3.6f, kRingSpeedMax = 4.4f;   // m/s
    static constexpr float kRingShare = 0.35f;       // fraction of particles from the ring
    static constexpr float kLifeMin = 1.3f, kLifeMax = 2.3f;            // s
    static constexpr float kSizeYoung = 0.05f, kSizeOld = 0.16f;         // m, grows with age

    struct Particle { glm::vec3 position, velocity; float age, life; bool alive; };

    void reset() {
        for (Particle& p : pool_) p.alive = false;
        rng_.seed(17);
        carry_ = 0.0f;
        alive_ = 0;
    }
    // dt in seconds; wind in m/s (airfield wind, shelter applied here).
    void update(float dt, glm::vec3 wind, glm::vec3 eyeLocal) {
        eye_ = eyeLocal - kPosition;
        const glm::vec3 air = kShelter * wind;
        const glm::vec3 gravity{0.0f, -kGravity, 0.0f};
        alive_ = 0;
        for (Particle& p : pool_) {
            if (!p.alive) continue;
            const glm::vec3 a = gravity + kDrag * (air - p.velocity);
            p.velocity += a * dt;                      // Euler: velocity first,
            p.position += p.velocity * dt;             // then position with the new velocity
            p.age += dt;
            if (p.age >= p.life || (p.position.y < kWaterLevel && p.velocity.y < 0)) p.alive = false;
            else ++alive_;
        }
        // Emit a whole number of particles; keep the fraction for the next frame.
        carry_ += kEmitRate * dt;
        for (Particle& p : pool_) {
            if (carry_ < 1.0f) break;
            if (p.alive) continue;
            spawn(p);
            carry_ -= 1.0f;
            ++alive_;
        }
        carry_ = std::min(carry_, 1.0f);  // a full pool drops the extra, it never grows
    }
    int alive() const { return alive_; }

    // Static stonework, compiled into the site display list.
    static void drawBasin() {
        MatrixScope m; glTranslatef(kPosition.x, 0, kPosition.z);
        constexpr int kSides = 12;
        const float rOut = kBasinRadius + .25f, rIn = kBasinRadius;
        color(.70f, .68f, .62f);
        glBegin(GL_QUAD_STRIP);  // outer wall
        for (int k = 0; k <= kSides; ++k) { const float a = motion::kTwoPi * k / kSides;
            glNormal3f(std::cos(a), 0, -std::sin(a));
            glVertex3f(rOut * std::cos(a), .62f, -rOut * std::sin(a)); glVertex3f(rOut * std::cos(a), .2f, -rOut * std::sin(a)); }
        glEnd();
        color(.80f, .78f, .71f);
        glBegin(GL_QUAD_STRIP);  // coping
        glNormal3f(0, 1, 0);
        for (int k = 0; k <= kSides; ++k) { const float a = motion::kTwoPi * k / kSides;
            glVertex3f(rIn * std::cos(a), .62f, -rIn * std::sin(a)); glVertex3f(rOut * std::cos(a), .62f, -rOut * std::sin(a)); }
        glEnd();
        color(.20f, .45f, .55f);  // water surface
        glBegin(GL_POLYGON); glNormal3f(0, 1, 0);
        for (int k = 0; k < kSides; ++k) { const float a = motion::kTwoPi * k / kSides; glVertex3f(rIn * std::cos(a), kWaterLevel, -rIn * std::sin(a)); }
        glEnd();
        color(.62f, .62f, .58f);
        { MatrixScope n; glTranslatef(0, kWaterLevel, 0); closedCylinder(.18f, kNozzleHeight - kWaterLevel, 8); }
        for (int k = 0; k < 6; ++k) {
            const float a = motion::kTwoPi * k / 6;
            box(kRingRadius * std::cos(a), kWaterLevel + .04f, -kRingRadius * std::sin(a), .1f, .1f, .1f);
        }
    }

    // Particles: camera-facing streaks (a triangle with its point trailing),
    // stretched along the velocity (squash and stretch), growing and fading
    // with age. Only reads the pool.
    void draw() const {
        glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
        glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
        MatrixScope m; glTranslatef(kPosition.x, 0, kPosition.z);
        glBegin(GL_TRIANGLES);
        for (const Particle& p : pool_) {
            if (!p.alive) continue;
            const float u = p.age / p.life;                         // 0 young .. 1 old
            const float size = motion::lerp(kSizeYoung, kSizeOld, u);
            const glm::vec3 toEye = glm::normalize(eye_ - p.position + glm::vec3(0, 1e-3f, 0));
            glm::vec3 along = p.velocity;
            float speed = glm::length(along);
            along = speed > 1e-3f ? along / speed : glm::vec3(0, 1, 0);
            glm::vec3 side = glm::cross(along, toEye);
            if (glm::length(side) < 1e-3f) side = glm::vec3(1, 0, 0);
            side = glm::normalize(side) * (size * .32f);
            const glm::vec3 half = along * (size * .6f + speed * .022f);  // stretch with speed
            glColor4f(motion::lerp(.92f, .62f, u), motion::lerp(.97f, .80f, u), 1.0f, motion::lerp(.85f, .25f, u));
            const glm::vec3 c = p.position;
            const glm::vec3 q[3] = {c - 1.4f * half, c + .6f * half + side, c + .6f * half - side};
            for (const glm::vec3& v : q) glVertex3f(v.x, v.y, v.z);
        }
        glEnd();
        glPopAttrib();
    }

private:
    std::array<Particle, kPoolSize> pool_{};
    std::mt19937 rng_{17};
    float carry_ = 0.0f;
    int alive_ = 0;
    glm::vec3 eye_{0, 10, 30};

    float uniform(float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng_); }
    void spawn(Particle& p) {
        const float azimuth = uniform(0.0f, motion::kTwoPi);
        if (uniform(0, 1) < kRingShare) {
            // Ring nozzle k, tilted toward the centre with random tilt and speed.
            const int k = static_cast<int>(uniform(0, 6)) % 6;
            const float a = motion::kTwoPi * k / 6;
            const glm::vec3 nozzle{kRingRadius * std::cos(a), kWaterLevel + .1f, -kRingRadius * std::sin(a)};
            const float tilt = glm::radians(uniform(kRingTiltMin, kRingTiltMax));
            const glm::vec3 inward = -glm::normalize(glm::vec3(nozzle.x, 0, nozzle.z));
            const glm::vec3 dir = std::cos(tilt) * glm::vec3(0, 1, 0) + std::sin(tilt) * inward;
            p.position = nozzle;
            p.velocity = uniform(kRingSpeedMin, kRingSpeedMax) * dir;
        } else {
            const float tilt = glm::radians(uniform(0.0f, kJetCone));
            const glm::vec3 dir{std::sin(tilt) * std::cos(azimuth), std::cos(tilt), std::sin(tilt) * std::sin(azimuth)};
            p.position = {0, kNozzleHeight, 0};
            p.velocity = uniform(kJetSpeedMin, kJetSpeedMax) * dir;
        }
        p.age = 0.0f;
        p.life = uniform(kLifeMin, kLifeMax);
        p.alive = true;
    }
};

}  // namespace team17
