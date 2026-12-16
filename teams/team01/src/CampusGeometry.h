#pragma once

#include <algorithm>
#include <cmath>

#include <citylab/CityLab.h>

namespace team01::mesh {

constexpr float pi = 3.14159265358979323846f;

struct Color {
    float r, g, b;
};

constexpr Color limestone{0.70f, 0.69f, 0.62f};
constexpr Color navy{0.14f, 0.22f, 0.31f};
constexpr Color bronze{0.65f, 0.44f, 0.21f};
constexpr Color teal{0.23f, 0.52f, 0.58f};

inline void tint(Color color) { glColor3f(color.r, color.g, color.b); }

inline void box(float x, float y, float z, float w, float h, float d) {
    glPushMatrix();
    glTranslatef(x, y, z);
    citylab::shapes::box(w, h, d);
    glPopMatrix();
}

inline void disk(float x, float y, float z, float radius, int sides = 32) {
    glPushMatrix();
    glTranslatef(x, y, z);
    citylab::shapes::disk(radius, sides);
    glPopMatrix();
}

inline void ring(float inner, float outer, float y, int sides = 36) {
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i <= sides; ++i) {
        const float a = 2.0f * pi * i / sides;
        const float x = std::sin(a), z = std::cos(a);
        glVertex3f(inner * x, y, inner * z);
        glVertex3f(outer * x, y, outer * z);
    }
    glEnd();
}

inline void stroke(float ax, float az, float bx, float bz, float y, float width) {
    const float factor = 0.5f * width / std::hypot(bx - ax, bz - az);
    const float x = (bz - az) * factor;
    const float z = (ax - bx) * factor;
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(ax + x, y, az + z);
    glVertex3f(ax - x, y, az - z);
    glVertex3f(bx - x, y, bz - z);
    glVertex3f(bx + x, y, bz + z);
    glEnd();
}

// The gap is centered on +z. Use the same angle samples for the drawn wall and collision.
struct ArcWall {
    float outer, inner, gap, bottom, top;
    int segments;

    float angle(int i) const { return gap + (2.0f * pi - 2.0f * gap) * i / segments; }

    void draw() const {
        glBegin(GL_QUADS);
        for (int i = 0; i < segments; ++i) {
            const float a = angle(i), b = angle(i + 1);
            const float ax = std::sin(a), az = std::cos(a);
            const float bx = std::sin(b), bz = std::cos(b);
            glNormal3f(ax, 0.0f, az);
            glVertex3f(outer * ax, bottom, outer * az);
            glVertex3f(outer * bx, bottom, outer * bz);
            glVertex3f(outer * bx, top, outer * bz);
            glVertex3f(outer * ax, top, outer * az);
            glNormal3f(-ax, 0.0f, -az);
            glVertex3f(inner * bx, bottom, inner * bz);
            glVertex3f(inner * ax, bottom, inner * az);
            glVertex3f(inner * ax, top, inner * az);
            glVertex3f(inner * bx, top, inner * bz);
            glNormal3f(0.0f, 1.0f, 0.0f);
            glVertex3f(inner * ax, top, inner * az);
            glVertex3f(outer * ax, top, outer * az);
            glVertex3f(outer * bx, top, outer * bz);
            glVertex3f(inner * bx, top, inner * bz);
        }
        for (int edge = 0; gap > 0.0f && edge <= segments; edge += segments) {
            const float x = std::sin(angle(edge)), z = std::cos(angle(edge));
            const float direction = edge == 0 ? -1.0f : 1.0f;
            glNormal3f(direction * z, 0.0f, -direction * x);
            const float a = edge == 0 ? inner : outer;
            const float b = edge == 0 ? outer : inner;
            glVertex3f(a * x, bottom, a * z);
            glVertex3f(b * x, bottom, b * z);
            glVertex3f(b * x, top, b * z);
            glVertex3f(a * x, top, a * z);
        }
        glEnd();
    }

    void addColliders(citylab::Context& ctx, float x, float z) const {
        for (int i = 0; i < segments; ++i) {
            const float a = angle(i), b = angle(i + 1);
            const float ax = std::sin(a), az = std::cos(a);
            const float bx = std::sin(b), bz = std::cos(b);
            ctx.addCollider({x + std::min({ax * inner, ax * outer, bx * inner, bx * outer}),
                             bottom, z + std::min({az * inner, az * outer, bz * inner, bz * outer})},
                            {x + std::max({ax * inner, ax * outer, bx * inner, bx * outer}),
                             top, z + std::max({az * inner, az * outer, bz * inner, bz * outer})});
        }
    }
};

inline void collider(citylab::Context& ctx, float x, float z, float w, float d,
                     float top, float bottom = 0.0f) {
    ctx.addCollider({x - w * 0.5f, bottom, z - d * 0.5f},
                    {x + w * 0.5f, top, z + d * 0.5f});
}

}  // namespace team01::mesh
