#pragma once

#include <citylab/CityLab.h>

namespace team26 {
const glm::vec3 kMetal{0.13f, 0.22f, 0.25f};
const glm::vec3 kTimber{0.65f, 0.39f, 0.19f};
const glm::vec3 kCream{0.95f, 0.91f, 0.74f};

inline void furnitureBox(const glm::vec3& center, const glm::vec3& size, const glm::vec3& color) {
    glColor3f(color.r, color.g, color.b);
    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    glScalef(size.x, size.y, size.z);
    citylab::shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Three local components: trunk and two foliage tiers.
inline void drawTree() {
    constexpr int kTreeSlices = 9;
    constexpr float kTrunkHeight = 1.8f;
    glColor3f(0.43f, 0.29f, 0.17f);
    citylab::shapes::cylinder(0.12f, kTrunkHeight, kTreeSlices);
    glPushMatrix();
    glTranslatef(0.0f, 1.3f, 0.0f);
    glColor3f(0.24f, 0.43f, 0.26f);
    citylab::shapes::cone(1.0f, 1.7f, kTreeSlices);
    glTranslatef(0.0f, 0.85f, 0.0f);
    glColor3f(0.34f, 0.53f, 0.29f);
    citylab::shapes::cone(0.72f, 1.3f, kTreeSlices);
    glPopMatrix();
}

// Three static components; the arm points toward local +z.
inline void drawLampBody() {
    furnitureBox({0.0f, 0.12f, 0.0f}, {0.45f, 0.24f, 0.45f}, kMetal);
    furnitureBox({0.0f, 1.9f, 0.0f}, {0.12f, 3.6f, 0.12f}, kMetal);
    furnitureBox({0.0f, 3.65f, 0.38f}, {0.14f, 0.14f, 0.88f}, kMetal);
}

// The lamp head is the only lamp part that changes: it glows at night (glow 0..1).
inline void drawLampHead(float glow) {
    if (glow > 0.0f) {
        const GLfloat emission[4] = {1.0f * glow, 0.94f * glow, 0.82f * glow, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
    }
    furnitureBox({0.0f, 3.56f, 0.74f}, {0.42f, 0.12f, 0.52f}, kCream);
    if (glow > 0.0f) {
        const GLfloat none[4] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, none);
    }
}

// Lamp head position in the lamp's own frame, used to place the real light.
inline const glm::vec3 kLampLightLocal{0.0f, 3.45f, 0.74f};

inline void drawFencePost() {
    furnitureBox({0.0f, 0.1f, 0.0f}, {0.34f, 0.2f, 0.34f}, kMetal);
    furnitureBox({0.0f, 0.82f, 0.0f}, {0.12f, 1.44f, 0.12f}, kMetal);
    furnitureBox({0.0f, 1.58f, 0.0f}, {0.18f, 0.12f, 0.18f}, kCream);
}
}  // namespace team26
