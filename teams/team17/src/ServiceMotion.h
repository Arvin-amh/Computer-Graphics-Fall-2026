#pragma once
// Smaller service motions: the cargo roller shutters, driven by keyframes from
// assets/cargo-shutters.txt, and the tower's surveillance radar.
#include "AirportGeometry.h"
#include "Motion.h"
#include <array>

namespace team17 {

class CargoShutters {
public:
    static constexpr glm::vec3 kCargo{55.0f, 0.0f, -5.0f};   // m, warehouse origin (AirportOperations)
    static constexpr std::array<float, 2> kDoorX{-3.5f, 3.5f}; // m, door centres in warehouse space
    static constexpr float kDoorZ = 10.0f;                     // m, front wall plane
    static constexpr float kSill = 0.3f, kHead = 4.3f;         // m, the opening
    static constexpr float kDoorWidth = 4.9f;                  // m
    static constexpr float kSlatPitch = 0.25f;                 // m between slat grooves

    // The file is read once; a missing or broken file falls back to the same cycle.
    void init(const std::string& file) {
        loaded_ = keys_.load(file, {{0, 0}, {9, 0}, {13, 1}, {21, 1}, {24, .45f}, {28, .45f}, {32, 0}});
    }
    bool loaded() const { return loaded_; }
    const motion::Keyframes& keys() const { return keys_; }

    void update(double t) {
        closed_[0] = keys_.sample(t);
        closed_[1] = keys_.sample(t + 0.5 * keys_.period());  // door 02 runs half a cycle later
    }
    float closed(int door) const { return closed_[door]; }

    void draw() const {
        MatrixScope m; glTranslatef(kCargo.x, kCargo.y, kCargo.z);
        for (int d = 0; d < 2; ++d) {
            const float h = (kHead - kSill) * closed_[d];
            if (h < .02f) continue;
            const float x = kDoorX[d], bottom = kHead - h;
            color(.62f, .68f, .68f); box(x, kHead - h / 2, kDoorZ, kDoorWidth, h, .06f);
            // Grooves ride with the curtain: measured up from its bottom edge.
            color(.48f, .54f, .55f);
            for (float y = bottom + kSlatPitch; y < kHead - .05f; y += kSlatPitch)
                for (float side : {1.0f, -1.0f}) {
                    const float z = kDoorZ + side * .035f;
                    glNormal3f(0, 0, side); glBegin(GL_QUADS);
                    glVertex3f(x - kDoorWidth / 2, y, z); glVertex3f(x + kDoorWidth / 2, y, z);
                    glVertex3f(x + kDoorWidth / 2, y + .04f, z); glVertex3f(x - kDoorWidth / 2, y + .04f, z);
                    glEnd();
                }
            color(.92f, .72f, .20f); box(x, bottom + .06f, kDoorZ, kDoorWidth, .12f, .1f);  // bottom bar
        }
    }

private:
    motion::Keyframes keys_;
    std::array<float, 2> closed_{};
    bool loaded_ = false;
};

class TowerRadar {
public:
    static constexpr glm::vec3 kMastTop{67.0f, 23.5f, -26.0f};  // m, tower (66,-26) + local mast (1, 23.5, 0)
    static constexpr float kRpm = 15.0f;                        // rev/min, a typical surveillance radar
    void reset() { angle_ = 0; }
    void update(float dt) { angle_ = std::fmod(angle_ + kRpm * 360.0f / 60.0f * dt, 360.0f); }  // 90 deg/s
    void draw() const {
        MatrixScope m; glTranslatef(kMastTop.x, kMastTop.y, kMastTop.z);
        color(.35f, .38f, .39f); box(0, .12f, 0, .3f, .24f, .3f);
        glRotatef(angle_, 0, 1, 0);
        color(.90f, .91f, .88f);
        glTranslatef(0, .45f, 0); glRotatef(-12, 1, 0, 0);  // reflector tilted up 12 deg
        box(0, 0, .12f, 3.4f, .6f, .1f);
        color(.30f, .32f, .33f); box(0, -.1f, -.05f, .2f, .2f, .3f);
    }

private:
    float angle_ = 0;
};

}  // namespace team17
