#include "CustomShapes.h"

#include <cmath>

namespace team14 {

namespace {

constexpr float kPi = 3.14159265358979323846f;

// The circle through the two arc ends (+-span/2, 0) and the crown (0, rise).
struct Arc {
    float radius;     // R
    float centreY;    // the centre is at (0, centreY), below the ground line
    float halfAngle;  // the arc runs from -halfAngle to +halfAngle around the vertical
};

Arc makeArc(float span, float rise) {
    const float half = span * 0.5f;
    const float radius = (half * half + rise * rise) / (2.0f * rise);
    return {radius, rise - radius, std::asin(half / radius)};
}

glm::vec2 arcPoint(const Arc& arc, float radius, float angle) {
    return {radius * std::sin(angle), arc.centreY + radius * std::cos(angle)};
}

void vertex(const glm::vec2& p, float z) { glVertex3f(p.x, p.y, z); }

}  // namespace

void vaultRoof(float span, float rise, float length, float thickness, int segments) {
    const Arc arc = makeArc(span, rise);
    const float zf = length * 0.5f, zb = -length * 0.5f;
    std::vector<glm::vec2> outer, inner;
    for (int i = 0; i <= segments; ++i) {
        const float a = -arc.halfAngle + 2.0f * arc.halfAngle * static_cast<float>(i) / static_cast<float>(segments);
        outer.push_back(arcPoint(arc, arc.radius, a));
        inner.push_back(arcPoint(arc, arc.radius - thickness, a));
    }

    glNormal3f(0.0f, 1.0f, 0.0f);  // one normal for the whole shape: an even colour
    glBegin(GL_QUADS);
    for (int i = 0; i < segments; ++i) {
        // Outer skin, seen from above.
        vertex(outer[i], zf); vertex(outer[i + 1], zf); vertex(outer[i + 1], zb); vertex(outer[i], zb);
        // Inner skin, seen from below.
        vertex(inner[i], zf); vertex(inner[i], zb); vertex(inner[i + 1], zb); vertex(inner[i + 1], zf);
        // Front cap (+z) and back cap (-z).
        vertex(inner[i], zf); vertex(inner[i + 1], zf); vertex(outer[i + 1], zf); vertex(outer[i], zf);
        vertex(outer[i], zb); vertex(outer[i + 1], zb); vertex(inner[i + 1], zb); vertex(inner[i], zb);
    }
    // The two long edges where the shell meets the walls.
    vertex(outer[0], zf); vertex(outer[0], zb); vertex(inner[0], zb); vertex(inner[0], zf);
    vertex(outer[segments], zf); vertex(inner[segments], zf); vertex(inner[segments], zb); vertex(outer[segments], zb);
    glEnd();
}

void archInfill(float span, float rise, int segments) {
    const Arc arc = makeArc(span, rise);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= segments; ++i) {  // right to left: counter-clockwise from +z
        const float a = arc.halfAngle - 2.0f * arc.halfAngle * static_cast<float>(i) / static_cast<float>(segments);
        vertex(arcPoint(arc, arc.radius, a), 0.0f);
    }
    glEnd();
}

void steppedPrism(int steps, float stepHeight, float stepDepth, float width) {
    const float xl = -width * 0.5f, xr = width * 0.5f;
    const float zBack = -stepDepth * static_cast<float>(steps);
    const float top = stepHeight * static_cast<float>(steps);

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int i = 0; i < steps; ++i) {
        const float y0 = stepHeight * static_cast<float>(i), y1 = y0 + stepHeight;
        const float z0 = -stepDepth * static_cast<float>(i), z1 = z0 - stepDepth;
        // Riser (+z) and tread (+y).
        glVertex3f(xl, y0, z0); glVertex3f(xr, y0, z0); glVertex3f(xr, y1, z0); glVertex3f(xl, y1, z0);
        glVertex3f(xl, y1, z0); glVertex3f(xr, y1, z0); glVertex3f(xr, y1, z1); glVertex3f(xl, y1, z1);
        // The column of the side walls under this step: right (+x) and left (-x).
        glVertex3f(xr, 0.0f, z0); glVertex3f(xr, 0.0f, z1); glVertex3f(xr, y1, z1); glVertex3f(xr, y1, z0);
        glVertex3f(xl, 0.0f, z1); glVertex3f(xl, 0.0f, z0); glVertex3f(xl, y1, z0); glVertex3f(xl, y1, z1);
    }
    // Back (-z) and bottom (-y).
    glVertex3f(xr, 0.0f, zBack); glVertex3f(xl, 0.0f, zBack); glVertex3f(xl, top, zBack); glVertex3f(xr, top, zBack);
    glVertex3f(xl, 0.0f, zBack); glVertex3f(xr, 0.0f, zBack); glVertex3f(xr, 0.0f, 0.0f); glVertex3f(xl, 0.0f, 0.0f);
    glEnd();
}

void wedgePrism(float width, float length, float backHeight, float frontHeight) {
    const float x = width * 0.5f, z = length * 0.5f;
    // b = bottom corners, t = top corners; 0,1 at the back, 2,3 at the front.
    const glm::vec3 b0{-x, 0, -z}, b1{x, 0, -z}, b2{x, 0, z}, b3{-x, 0, z};
    const glm::vec3 t0{-x, backHeight, -z}, t1{x, backHeight, -z}, t2{x, frontHeight, z}, t3{-x, frontHeight, z};
    const glm::vec3 faces[6][4] = {
        {b3, b2, t2, t3},  // front
        {b1, b0, t0, t1},  // back
        {b2, b1, t1, t2},  // right
        {b0, b3, t3, t0},  // left
        {t3, t2, t1, t0},  // sloped top
        {b0, b1, b2, b3},  // bottom
    };
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (const auto& face : faces)
        for (const glm::vec3& v : face) glVertex3f(v.x, v.y, v.z);
    glEnd();
}

namespace {

// Ry(angle) * (r, y, 0), written out as the matrix product:
//   | cos a  0  sin a |   | r |
//   |   0    1    0   | * | y |
//   |-sin a  0  cos a |   | 0 |
glm::vec3 rotateProfilePoint(const ProfilePoint& p, float angle) {
    const float c = std::cos(angle), s = std::sin(angle);
    const float m[3][3] = {{c, 0.0f, s}, {0.0f, 1.0f, 0.0f}, {-s, 0.0f, c}};
    const float v[3] = {p.r, p.y, 0.0f};
    glm::vec3 out{0.0f};
    for (int row = 0; row < 3; ++row) out[row] = m[row][0] * v[0] + m[row][1] * v[1] + m[row][2] * v[2];
    return out;
}

}  // namespace

void revolvedSurface(const std::vector<ProfilePoint>& profile, int slices) {
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (size_t k = 0; k + 1 < profile.size(); ++k) {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= slices; ++i) {
            // Turning by -angle keeps the strip counter-clockwise from outside.
            const float angle = -2.0f * kPi * static_cast<float>(i) / static_cast<float>(slices);
            const glm::vec3 a = rotateProfilePoint(profile[k], angle);
            const glm::vec3 b = rotateProfilePoint(profile[k + 1], angle);
            glVertex3f(a.x, a.y, a.z);
            glVertex3f(b.x, b.y, b.z);
        }
        glEnd();
    }
}

}  // namespace team14
