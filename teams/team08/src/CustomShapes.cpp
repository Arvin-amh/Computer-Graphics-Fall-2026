#include "CustomShapes.h"

#include <cmath>

#include <citylab/OpenGL.h>

namespace team08 {

namespace {
constexpr float kPi = 3.14159265358979f;

void vertex(const glm::vec3& v) { glVertex3f(v.x, v.y, v.z); }
}  // namespace

void wedge(float width, float height, float depth) {
    const float x = width * 0.5f, z = depth * 0.5f, h = height;
    // Six corners: A, B on the front bottom edge; C, D on the back bottom
    // edge; E, F on the back top edge.
    const glm::vec3 A{-x, 0, z}, B{x, 0, z}, C{-x, 0, -z}, D{x, 0, -z}, E{-x, h, -z}, F{x, h, -z};
    const glm::vec3 slope = glm::normalize(glm::vec3(0.0f, depth, height));

    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);  // bottom
    vertex(A); vertex(C); vertex(D); vertex(B);
    glNormal3f(0.0f, 0.0f, -1.0f);  // back
    vertex(D); vertex(C); vertex(E); vertex(F);
    glNormal3f(slope.x, slope.y, slope.z);  // slope
    vertex(A); vertex(B); vertex(F); vertex(E);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(-1.0f, 0.0f, 0.0f);  // left side
    vertex(A); vertex(E); vertex(C);
    glNormal3f(1.0f, 0.0f, 0.0f);   // right side
    vertex(B); vertex(D); vertex(F);
    glEnd();
}

void barrelVault(float radius, float length, int segments) {
    const float z = length * 0.5f;
    // Point of the arch at angle a: a = 0 is +x, a = pi is -x.
    auto arch = [radius](float a) { return glm::vec2(radius * std::cos(a), radius * std::sin(a)); };

    // Curved roof: one quad per segment, normals point away from the axis.
    glBegin(GL_QUADS);
    for (int i = 0; i < segments; ++i) {
        const float a0 = kPi * static_cast<float>(i) / static_cast<float>(segments);
        const float a1 = kPi * static_cast<float>(i + 1) / static_cast<float>(segments);
        const glm::vec2 p0 = arch(a0), p1 = arch(a1);
        glNormal3f(std::cos(a0), std::sin(a0), 0.0f);
        glVertex3f(p0.x, p0.y, z);
        glVertex3f(p0.x, p0.y, -z);
        glNormal3f(std::cos(a1), std::sin(a1), 0.0f);
        glVertex3f(p1.x, p1.y, -z);
        glVertex3f(p1.x, p1.y, z);
    }
    // Flat base.
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(radius, 0.0f, z);
    glVertex3f(-radius, 0.0f, z);
    glVertex3f(-radius, 0.0f, -z);
    glVertex3f(radius, 0.0f, -z);
    glEnd();

    // End caps: half discs, as triangle fans around the centre of the base.
    glBegin(GL_TRIANGLE_FAN);  // front, facing +z
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, z);
    for (int i = 0; i <= segments; ++i) {
        const glm::vec2 p = arch(kPi * static_cast<float>(i) / static_cast<float>(segments));
        glVertex3f(p.x, p.y, z);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);  // back, facing -z
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(0.0f, 0.0f, -z);
    for (int i = segments; i >= 0; --i) {
        const glm::vec2 p = arch(kPi * static_cast<float>(i) / static_cast<float>(segments));
        glVertex3f(p.x, p.y, -z);
    }
    glEnd();
}

void RevolvedDome::build(float radius, float height, int slices, int stacks) {
    slices_ = slices;
    stacks_ = stacks;
    positions_.clear();
    normals_.clear();
    positions_.reserve(static_cast<size_t>((stacks + 1) * (slices + 1)));
    normals_.reserve(positions_.capacity());

    for (int i = 0; i <= stacks; ++i) {
        // The profile: a quarter ellipse from (radius, 0) up to (0, height).
        const float phi = 0.5f * kPi * static_cast<float>(i) / static_cast<float>(stacks);
        const glm::vec3 profile(radius * std::cos(phi), height * std::sin(phi), 0.0f);
        const glm::vec3 profileNormal =
            glm::normalize(glm::vec3(height * std::cos(phi), radius * std::sin(phi), 0.0f));

        for (int j = 0; j <= slices; ++j) {
            const float theta = 2.0f * kPi * static_cast<float>(j) / static_cast<float>(slices);
            const float c = std::cos(theta), s = std::sin(theta);
            // Ry(theta), written out; glm::mat3 takes columns:
            //     | c  0  s |
            //     | 0  1  0 |
            //     |-s  0  c |
            const glm::mat3 Ry(glm::vec3(c, 0.0f, -s), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(s, 0.0f, c));
            positions_.push_back(Ry * profile);
            normals_.push_back(Ry * profileNormal);
        }
    }
}

void RevolvedDome::draw() const {
    // One quad strip per band between two rings of the profile.
    for (int i = 0; i < stacks_; ++i) {
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= slices_; ++j) {
            const glm::vec3& nu = normalAt(i + 1, j);
            const glm::vec3& nl = normalAt(i, j);
            glNormal3f(nu.x, nu.y, nu.z);
            vertex(at(i + 1, j));
            glNormal3f(nl.x, nl.y, nl.z);
            vertex(at(i, j));
        }
        glEnd();
    }
    // Close the bottom with a disc facing -y.
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int j = slices_; j >= 0; --j) vertex(at(0, j));
    glEnd();
}

}  // namespace team08
