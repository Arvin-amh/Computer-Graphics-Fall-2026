#include "CustomShapes.h"

#include "Common.h"

#include <cmath>

namespace team11::handmade {
namespace {

using Vec = glm::vec3;

// The corners of one face are given counter-clockwise seen from outside, so the
// cross product of its two diagonals points out of the solid. That vector is
// the face normal (it is only used for the lighting).
void sendNormal(const Vec& normal) {
    const float length = glm::length(normal);
    const Vec n = length > 1.0e-6f ? normal / length : Vec(0.0f, 1.0f, 0.0f);
    glNormal3f(n.x, n.y, n.z);
}

// Call between glBegin(GL_QUADS) and glEnd().
void quad(const Vec& a, const Vec& b, const Vec& c, const Vec& d) {
    sendNormal(glm::cross(c - a, d - b));
    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glVertex3f(c.x, c.y, c.z);
    glVertex3f(d.x, d.y, d.z);
}

// Call between glBegin(GL_TRIANGLES) and glEnd().
void triangle(const Vec& a, const Vec& b, const Vec& c) {
    sendNormal(glm::cross(b - a, c - a));
    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glVertex3f(c.x, c.y, c.z);
}

}  // namespace

// ---------------------------------------------------------------------------
void taperedBlock(float baseLength, float baseWidth, float topLength, float topWidth, float height, float topShiftX) {
    const float bl = 0.5f * baseLength, bw = 0.5f * baseWidth;
    const float tl = 0.5f * topLength, tw = 0.5f * topWidth;

    // bottom rectangle (y = 0) and top rectangle (y = height)
    const Vec b0(-bl, 0.0f, -bw), b1(bl, 0.0f, -bw), b2(bl, 0.0f, bw), b3(-bl, 0.0f, bw);
    const Vec t0(topShiftX - tl, height, -tw), t1(topShiftX + tl, height, -tw);
    const Vec t2(topShiftX + tl, height, tw), t3(topShiftX - tl, height, tw);

    glBegin(GL_QUADS);
    quad(b0, b1, b2, b3);  // bottom, faces -y
    quad(t3, t2, t1, t0);  // top, faces +y
    quad(b2, b1, t1, t2);  // front, faces +x (the windscreen)
    quad(b0, b3, t3, t0);  // back, faces -x (the rear window)
    quad(b3, b2, t2, t3);  // side, faces +z
    quad(b1, b0, t0, t1);  // side, faces -z
    glEnd();
}

// ---------------------------------------------------------------------------
void wedge(float length, float height, float width) {
    const float l = 0.5f * length, d = 0.5f * width;
    // the triangle (x, y): A = (-l, 0), B = (l, 0), C = (l, height), at z = +d and z = -d
    const Vec aF(-l, 0.0f, d), bF(l, 0.0f, d), cF(l, height, d);
    const Vec aB(-l, 0.0f, -d), bB(l, 0.0f, -d), cB(l, height, -d);

    glBegin(GL_QUADS);
    quad(aB, bB, bF, aF);  // bottom, faces -y
    quad(bF, bB, cB, cF);  // the high end, faces +x
    quad(aF, cF, cB, aB);  // the slope, faces up and towards -x
    glEnd();

    glBegin(GL_TRIANGLES);
    triangle(aF, bF, cF);  // side, faces +z
    triangle(aB, cB, bB);  // side, faces -z
    glEnd();
}

// ---------------------------------------------------------------------------
void sawtoothRoof(float width, float depth, float slabHeight, int teeth, float toothHeight) {
    const float d = 0.5f * depth;
    const float toothWidth = width / static_cast<float>(teeth);
    const float x0 = -0.5f * width, xN = 0.5f * width;
    const float top = slabHeight + toothHeight;

    glBegin(GL_QUADS);
    // The two ends of the slab.
    quad({x0, 0.0f, -d}, {x0, 0.0f, d}, {x0, slabHeight, d}, {x0, slabHeight, -d});        // left end, -x
    quad({xN, 0.0f, d}, {xN, 0.0f, -d}, {xN, slabHeight, -d}, {xN, slabHeight, d});        // right end, +x

    for (int i = 0; i < teeth; ++i) {
        const float xa = x0 + toothWidth * static_cast<float>(i);  // where tooth i starts (the valley)
        const float xb = xa + toothWidth;                           // where the slope reaches the next valley
        // the bottom below this tooth, faces -y
        quad({xa, 0.0f, -d}, {xb, 0.0f, -d}, {xb, 0.0f, d}, {xa, 0.0f, d});
        // the slab below this tooth, on the front (+z) and on the back (-z)
        quad({xa, 0.0f, d}, {xb, 0.0f, d}, {xb, slabHeight, d}, {xa, slabHeight, d});
        quad({xa, 0.0f, -d}, {xa, slabHeight, -d}, {xb, slabHeight, -d}, {xb, 0.0f, -d});
        // glazed vertical side, faces -x
        quad({xa, slabHeight, -d}, {xa, slabHeight, d}, {xa, top, d}, {xa, top, -d});
        // the slope from the top of the glazing down to the next valley, faces up and +x
        quad({xa, top, d}, {xb, slabHeight, d}, {xb, slabHeight, -d}, {xa, top, -d});
    }
    glEnd();

    // The three-cornered ends of every tooth, on the front (+z) and the back (-z).
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < teeth; ++i) {
        const float xa = x0 + toothWidth * static_cast<float>(i);
        const float xb = xa + toothWidth;
        triangle({xa, slabHeight, d}, {xb, slabHeight, d}, {xa, top, d});
        triangle({xa, slabHeight, -d}, {xa, top, -d}, {xb, slabHeight, -d});
    }
    glEnd();
}

// ---------------------------------------------------------------------------
void revolvedSurface(const std::vector<glm::vec2>& profile, int segments) {
    if (profile.size() < 2 || segments < 3) return;
    const Vec axis(0.0f, 1.0f, 0.0f);

    glBegin(GL_QUADS);
    for (int k = 0; k < segments; ++k) {
        // Ry(a0) and Ry(a1): the two meridians that bound this slice of the surface
        const float a0 = 2.0f * kPi * static_cast<float>(k) / static_cast<float>(segments);
        const float a1 = 2.0f * kPi * static_cast<float>(k + 1) / static_cast<float>(segments);
        const glm::mat4 r0 = glm::rotate(glm::mat4(1.0f), a0, axis);
        const glm::mat4 r1 = glm::rotate(glm::mat4(1.0f), a1, axis);
        for (size_t i = 0; i + 1 < profile.size(); ++i) {
            const glm::vec4 lower(profile[i].x, profile[i].y, 0.0f, 1.0f);
            const glm::vec4 upper(profile[i + 1].x, profile[i + 1].y, 0.0f, 1.0f);
            quad(Vec(r0 * lower), Vec(r1 * lower), Vec(r1 * upper), Vec(r0 * upper));
        }
    }
    glEnd();
}

}  // namespace team11::handmade
