#include "HandShapes.h"

#include <cmath>

#include <citylab/CityLab.h>

namespace team09 {
namespace {
constexpr float kPi = 3.14159265f;
constexpr int kStarPoints = 10;   // 5 tips + 5 inner corners
constexpr float kStarInner = 0.42f;
constexpr float kStarHalfDepth = 0.15f;
constexpr int kCanopySegments = 10;  // steps around y
constexpr int kCanopyRings = 3;      // pieces of the profile
}  

void drawWedge() {
    const float a[3] = {-0.5f, 0.0f, 0.5f};
    const float b[3] = {0.5f, 0.0f, 0.5f};
    const float c[3] = {0.5f, 0.0f, -0.5f};
    const float d[3] = {-0.5f, 0.0f, -0.5f};
    const float e[3] = {-0.5f, 1.0f, -0.5f};
    const float f[3] = {0.5f, 1.0f, -0.5f};

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3fv(a); glVertex3fv(d); glVertex3fv(c); glVertex3fv(b);  // bottom
    glVertex3fv(c); glVertex3fv(d); glVertex3fv(e); glVertex3fv(f);  // back
    glVertex3fv(a); glVertex3fv(b); glVertex3fv(f); glVertex3fv(e);  // slope
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex3fv(d); glVertex3fv(a); glVertex3fv(e);  // left side
    glVertex3fv(b); glVertex3fv(c); glVertex3fv(f);  // right side
    glEnd();
}

void drawStar() {
    float x[kStarPoints], y[kStarPoints];
    for (int i = 0; i < kStarPoints; ++i) {
        const float angle = kPi / 2.0f + 2.0f * kPi * i / kStarPoints;
        const float radius = (i % 2 == 0) ? 1.0f : kStarInner;
        x[i] = radius * std::cos(angle);
        y[i] = radius * std::sin(angle);
    }

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);  // front face
    glVertex3f(0.0f, 0.0f, kStarHalfDepth);
    for (int i = 0; i <= kStarPoints; ++i) glVertex3f(x[i % kStarPoints], y[i % kStarPoints], kStarHalfDepth);
    glEnd();
    glBegin(GL_TRIANGLE_FAN);  // back face, reversed order
    glVertex3f(0.0f, 0.0f, -kStarHalfDepth);
    for (int i = kStarPoints; i >= 0; --i) glVertex3f(x[i % kStarPoints], y[i % kStarPoints], -kStarHalfDepth);
    glEnd();
    glBegin(GL_QUADS);  // 10 side faces
    for (int i = 0; i < kStarPoints; ++i) {
        const int j = (i + 1) % kStarPoints;
        glVertex3f(x[i], y[i], -kStarHalfDepth);
        glVertex3f(x[j], y[j], -kStarHalfDepth);
        glVertex3f(x[j], y[j], kStarHalfDepth);
        glVertex3f(x[i], y[i], kStarHalfDepth);
    }
    glEnd();
}

void drawCanopy() {
    // The 2D profile (radius, height) that is turned about the y axis.
    const float radius[kCanopyRings + 1] = {1.0f, 0.72f, 0.38f, 0.03f};
    const float height[kCanopyRings + 1] = {0.0f, 0.22f, 0.38f, 0.45f};

    auto vertex = [&](int r, int s) {
        const glm::vec4 profile(radius[r], height[r], 0.0f, 1.0f);
        const float angle = 2.0f * kPi * s / kCanopySegments;
        const glm::mat4 ry = glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0.0f, 1.0f, 0.0f));
        const glm::vec4 p = ry * profile;
        glVertex3f(p.x, p.y, p.z);
    };

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int r = 0; r < kCanopyRings; ++r) {
        for (int s = 0; s < kCanopySegments; ++s) {
            vertex(r, s);
            vertex(r, s + 1);
            vertex(r + 1, s + 1);
            vertex(r + 1, s);
        }
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);  // underside, closes the solid
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int s = kCanopySegments; s >= 0; --s) vertex(0, s);
    glEnd();
    glBegin(GL_TRIANGLE_FAN); 
    glVertex3f(0.0f, height[kCanopyRings], 0.0f);
    for (int s = 0; s <= kCanopySegments; ++s) vertex(kCanopyRings, s);
    glEnd();
}

} 
