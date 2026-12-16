#include "Primitives.h"

#include <cmath>

namespace team29::prim {
namespace {

constexpr float kTwoPi = 6.28318530718f;

void emit(const glm::vec3& v) { glVertex3f(v.x, v.y, v.z); }

// The normal of a face whose corners a, b, c run counter-clockwise.
void faceNormal(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c) {
    const glm::vec3 n = glm::normalize(glm::cross(b - a, c - a));
    glNormal3f(n.x, n.y, n.z);
}

// One face inside glBegin(GL_QUADS).
void quad(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& d) {
    faceNormal(a, b, c);
    emit(a);
    emit(b);
    emit(c);
    emit(d);
}

// One face inside glBegin(GL_TRIANGLES).
void triangle(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c) {
    faceNormal(a, b, c);
    emit(a);
    emit(b);
    emit(c);
}

// The six faces of a convex hexahedron. Corner k sits on the side
// (k & 4 ? +x : -x, k & 2 ? +y : -y, k & 1 ? +z : -z), as in a box.
void hexahedron(const glm::vec3 (&c)[8]) {
    glBegin(GL_QUADS);
    quad(c[1], c[5], c[7], c[3]);  // +z
    quad(c[4], c[0], c[2], c[6]);  // -z
    quad(c[5], c[4], c[6], c[7]);  // +x
    quad(c[0], c[1], c[3], c[2]);  // -x
    quad(c[3], c[7], c[6], c[2]);  // +y
    quad(c[0], c[4], c[5], c[1]);  // -y
    glEnd();
}

float side(int corner, int bit) { return (corner & bit) ? 1.0f : -1.0f; }

}  // namespace

void block(float width, float height, float depth) {
    glPushMatrix();
    glScalef(width, height, depth);
    citylab::shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void blockOnGround(float width, float height, float depth) {
    glPushMatrix();
    glTranslatef(0.0f, 0.5f * height, 0.0f);
    block(width, height, depth);
    glPopMatrix();
}

void sawtoothRoof(float width, float depth, float toothHeight, int teeth, const Rgb& roof, const Rgb& glazing) {
    const float toothWidth = width / static_cast<float>(teeth);
    const float left = -0.5f * width, zf = 0.5f * depth, zb = -0.5f * depth;
    const float h = toothHeight;

    glBegin(GL_QUADS);
    for (int i = 0; i < teeth; ++i) {
        const float x0 = left + toothWidth * static_cast<float>(i), x1 = x0 + toothWidth;
        paint(roof);
        quad({x0, 0, zf}, {x1, h, zf}, {x1, h, zb}, {x0, 0, zb});  // sloping sheet
        paint(glazing);
        quad({x1, 0, zf}, {x1, 0, zb}, {x1, h, zb}, {x1, h, zf});  // vertical north light
    }
    paint(roof);
    quad({left, 0, zb}, {-left, 0, zb}, {-left, 0, zf}, {left, 0, zf});  // underside
    glEnd();

    glBegin(GL_TRIANGLES);  // the saw-tooth profile on the two gable ends
    for (int i = 0; i < teeth; ++i) {
        const float x0 = left + toothWidth * static_cast<float>(i), x1 = x0 + toothWidth;
        triangle({x0, 0, zf}, {x1, 0, zf}, {x1, h, zf});
        triangle({x1, 0, zb}, {x0, 0, zb}, {x1, h, zb});
    }
    glEnd();
}

void wedge(float width, float height, float length) {
    const float x = 0.5f * width, zb = -0.5f * length, zf = 0.5f * length;
    const glm::vec3 b0{-x, 0, zb}, b1{x, 0, zb}, b2{x, 0, zf}, b3{-x, 0, zf};  // base corners
    const glm::vec3 t0{-x, height, zb}, t1{x, height, zb};                    // the high edge

    glBegin(GL_QUADS);
    quad(b3, b2, t1, t0);  // slope, facing up and towards +z
    quad(b1, b0, t0, t1);  // high end, facing -z
    quad(b0, b1, b2, b3);  // base, facing -y
    glEnd();
    glBegin(GL_TRIANGLES);
    triangle(b0, b3, t0);  // side, facing -x
    triangle(b2, b1, t1);  // side, facing +x
    glEnd();
}

void trapezoidPrism(float bottomLength, float topLength, float height, float width) {
    glm::vec3 c[8];
    for (int k = 0; k < 8; ++k) {
        const bool top = (k & 2) != 0;
        const float halfLength = 0.5f * (top ? topLength : bottomLength);
        c[k] = {side(k, 4) * halfLength, top ? height : 0.0f, side(k, 1) * 0.5f * width};
    }
    hexahedron(c);
}

void arrowHead(float baseWidth, float length, float thickness) {
    const float h = 0.5f * baseWidth, zf = 0.5f * thickness, zb = -0.5f * thickness;
    const glm::vec3 f0{0, -h, zf}, f1{length, 0, zf}, f2{0, h, zf};  // front triangle
    const glm::vec3 k0{0, -h, zb}, k1{length, 0, zb}, k2{0, h, zb};  // back triangle

    glBegin(GL_TRIANGLES);
    triangle(f0, f1, f2);  // front, +z
    triangle(k0, k2, k1);  // back, -z
    glEnd();
    glBegin(GL_QUADS);
    quad(k0, f0, f2, k2);  // base, -x
    quad(f2, f1, k1, k2);  // upper slant
    quad(f1, f0, k0, k1);  // lower slant
    glEnd();
}

void taperedBeam(float length, float rootHeight, float rootWidth, float tipHeight, float tipWidth) {
    glm::vec3 c[8];
    for (int k = 0; k < 8; ++k) {
        const bool root = (k & 4) != 0;  // the +x end
        const float h = root ? rootHeight : tipHeight;
        const float w = root ? rootWidth : tipWidth;
        c[k] = {side(k, 4) * 0.5f * length, side(k, 2) * 0.5f * h, side(k, 1) * 0.5f * w};
    }
    hexahedron(c);
}

RevolvedMesh revolve(const std::vector<glm::vec2>& profile, int slices) {
    RevolvedMesh mesh;
    mesh.slices = slices;
    mesh.rings = static_cast<int>(profile.size());

    // Outward normal of each profile segment: (dr, dy) -> (dy, -dr).
    std::vector<glm::vec2> segmentNormals;
    for (size_t i = 0; i + 1 < profile.size(); ++i) {
        const glm::vec2 d = profile[i + 1] - profile[i];
        segmentNormals.push_back(glm::normalize(glm::vec2(d.y, -d.x)));
    }

    for (size_t i = 0; i < profile.size(); ++i) {
        // A smooth normal: the mean of the two segments that meet here.
        glm::vec2 n(0.0f);
        if (i > 0) n += segmentNormals[i - 1];
        if (i < segmentNormals.size()) n += segmentNormals[i];
        n = glm::normalize(n);

        for (int j = 0; j <= slices; ++j) {
            const float theta = kTwoPi * static_cast<float>(j) / static_cast<float>(slices);
            const float c = std::cos(theta), s = std::sin(theta);
            //         | c  0  s |
            // Ry    = | 0  1  0 |   (glm::mat3 takes the columns)
            //         |-s  0  c |
            const glm::mat3 ry(c, 0.0f, -s, 0.0f, 1.0f, 0.0f, s, 0.0f, c);
            mesh.positions.push_back(ry * glm::vec3(profile[i].x, profile[i].y, 0.0f));
            mesh.normals.push_back(ry * glm::vec3(n.x, n.y, 0.0f));
        }
    }
    return mesh;
}

void drawRevolved(const RevolvedMesh& mesh) {
    const int stride = mesh.slices + 1;
    for (int ring = 0; ring + 1 < mesh.rings; ++ring) {
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= mesh.slices; ++j) {
            // The upper ring first keeps each quad counter-clockwise from outside.
            for (const int r : {ring + 1, ring}) {
                const glm::vec3& n = mesh.normals[r * stride + j];
                const glm::vec3& p = mesh.positions[r * stride + j];
                glNormal3f(n.x, n.y, n.z);
                glVertex3f(p.x, p.y, p.z);
            }
        }
        glEnd();
    }
}

}  // namespace team29::prim
