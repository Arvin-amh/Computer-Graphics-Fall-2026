#include "GalleryGeometry.h"

#include <array>
#include <cmath>

namespace team06 {
namespace {

using namespace palette;

void vertex(const Vec& point) {
    glVertex3f(point.x, point.y, point.z);
}

void normal(const Vec& a, const Vec& b, const Vec& c) {
    const Vec n = glm::normalize(glm::cross(b - a, c - a));
    glNormal3f(n.x, n.y, n.z);
}

void quad(const Vec& a, const Vec& b, const Vec& c, const Vec& d) {
    normal(a, b, c);
    vertex(a);
    vertex(b);
    vertex(c);
    vertex(d);
}

void triangle(const Vec& a, const Vec& b, const Vec& c) {
    normal(a, b, c);
    vertex(a);
    vertex(b);
    vertex(c);
}

// Extrude a counter-clockwise polygon in its local XY plane.
template <std::size_t N>
void extrusion(const std::array<glm::vec2, N>& profile, float halfDepth) {
    const auto at = [&](std::size_t i, float z) {
        return Vec{profile[i].x, profile[i].y, z};
    };
    glBegin(GL_TRIANGLES);
    for (std::size_t i = 1; i + 1 < N; ++i) {
        triangle(at(0, halfDepth), at(i, halfDepth), at(i + 1, halfDepth));
        triangle(at(0, -halfDepth), at(i + 1, -halfDepth), at(i, -halfDepth));
    }
    glEnd();
    glBegin(GL_QUADS);
    for (std::size_t i = 0; i < N; ++i) {
        const auto j = (i + 1) % N;
        quad(at(i, -halfDepth), at(j, -halfDepth), at(j, halfDepth), at(i, halfDepth));
    }
    glEnd();
}

constexpr int kRibbonSections = 48;
constexpr float kFullTurn = 6.28318530718f;

std::array<Vec, 4> ribbonSection(int index) {
    const float angle = kFullTurn * static_cast<float>(index) / kRibbonSections;
    const Vec radial{std::cos(angle), std::sin(angle), 0.0f};
    const Vec center = Vec{0.0f, 5.10f, 0.0f}
        + radial * Vec{5.25f, 4.55f, 0.0f}
        + Vec{0.0f, 0.0f, 1.10f * std::sin(2.0f * angle) + 0.45f * std::cos(angle)};
    const Vec axis{0.0f, 0.0f, 1.0f};
    const float twist = 0.52f + 0.90f * std::cos(angle + 0.38f);
    const float breadth = 0.93f + 0.18f * std::sin(angle + 0.25f);
    const Vec width = breadth * (std::cos(twist) * radial + std::sin(twist) * axis);
    const Vec thickness = 0.075f * (-std::sin(twist) * radial + std::cos(twist) * axis);
    return {center - width - thickness, center + width - thickness,
            center + width + thickness, center - width + thickness};
}

constexpr int kTreeDepth = 3;
constexpr int kLeavesPerSpray = 9;
constexpr Vec kBark{0.34f, 0.23f, 0.17f};
constexpr Vec kTwig{0.37f, 0.27f, 0.17f};

struct Branch {
    float length;
    float radius;
    float bend;

    Vec center(float t) const { return {bend * t * t, length * t, 0.0f}; }
    Vec across(float t) const { return glm::normalize(Vec{length, -2.0f * bend * t, 0.0f}); }
};

void taperedBark(const Branch& shape, bool trunk) {
    constexpr std::array<float, 3> levels{0.0f, 0.34f, 1.0f};
    const std::array<float, 3> radii{trunk ? 1.23f : 1.0f, 0.75f, 0.43f};
    const int sides = trunk ? 8 : 6;
    const auto barkVertex = [&](std::size_t ring, int side) {
        const float t = levels[ring];
        const float a = (side % sides) * kFullTurn / sides;
        const Vec outward = shape.across(t) * std::cos(a) - Vec{0, 0, std::sin(a)};
        const float shade = 0.83f + 0.07f * (side % sides % 3) + 0.10f * t;
        color(kBark * shade);
        glNormal3f(outward.x, outward.y, outward.z);
        vertex(shape.center(t) + outward * (shape.radius * radii[ring]));
    };
    for (std::size_t ring = 0; ring + 1 < levels.size(); ++ring) {
        glBegin(GL_QUAD_STRIP);
        for (int side = 0; side <= sides; ++side) {
            barkVertex(ring + 1, side);
            barkVertex(ring, side);
        }
        glEnd();
    }
    for (const std::size_t ring : {std::size_t{0}, levels.size() - 1}) {
        const float t = levels[ring];
        const Vec across = shape.across(t);
        const Vec up{-across.y, across.x, 0.0f};
        const Vec axis = ring == 0 ? -up : up;
        const float radius = shape.radius * radii[ring];
        glBegin(GL_TRIANGLE_FAN);
        color(kBark * 0.94f);
        glNormal3f(axis.x, axis.y, axis.z);
        vertex(shape.center(t));
        for (int side = 0; side <= sides; ++side) {
            const float a = (ring == 0 ? -1.0f : 1.0f) * side * kFullTurn / sides;
            vertex(shape.center(t) + radius * (across * std::cos(a) - Vec{0, 0, std::sin(a)}));
        }
        glEnd();
    }
}

void mapleLeaf(const Vec& tint) {
    // Two shaded halves share the ridge from the stem to the central tip.
    constexpr std::array<Vec, 10> edge{{
        {0, 0, -0.77f}, {-0.54f, 0.01f, -0.43f}, {-0.80f, 0.04f, 0.29f},
        {-0.35f, -0.06f, 0.23f}, {-0.49f, 0.03f, 0.67f}, {0, 0.14f, 1.0f},
        {0.49f, 0.03f, 0.67f}, {0.35f, -0.06f, 0.23f}, {0.80f, 0.04f, 0.29f},
        {0.54f, 0.01f, -0.43f},
    }};
    constexpr std::array<int, 5> left{4, 5, 0, 1, 2};
    constexpr std::array<int, 5> right{8, 9, 0, 5, 6};
    glBegin(GL_TRIANGLES);
    for (std::size_t i = 0; i + 1 < left.size(); ++i) {
        color(tint * 0.86f);
        triangle(edge[3], edge[left[i]], edge[left[i + 1]]);
        color(tint);
        triangle(edge[7], edge[right[i]], edge[right[i + 1]]);
    }
    glEnd();
}

void foliageSpray(const Branch& tip, Foliage foliage, float variation) {
    constexpr std::array<Vec, 5> copper{{
        {0.48f, 0.13f, 0.10f}, {0.64f, 0.20f, 0.12f}, {0.77f, 0.31f, 0.15f},
        {0.86f, 0.46f, 0.22f}, {0.92f, 0.57f, 0.27f},
    }};
    constexpr std::array<Vec, 5> sage{{
        {0.22f, 0.35f, 0.17f}, {0.30f, 0.43f, 0.20f}, {0.42f, 0.53f, 0.25f},
        {0.56f, 0.60f, 0.31f}, {0.69f, 0.65f, 0.34f},
    }};
    const auto& shades = foliage == Foliage::Copper ? copper : sage;
    for (int i = 0; i < kLeavesPerSpray; ++i) {
        const float degrees = 137.51f * i + 31.0f * variation;
        const float a = glm::radians(degrees);
        const float radius = 0.70f * std::sqrt((i + 0.5f) / kLeavesPerSpray);
        const Vec anchor = tip.center(0.57f + 0.087f * (i % 5));
        const Vec petiole = anchor + Vec{radius * std::cos(a), 0.26f - 0.18f * radius,
                                         0.86f * radius * std::sin(a)};
        color(kTwig);
        glBegin(GL_LINES);
        glNormal3f(0, 1, 0);
        vertex(anchor);
        vertex(petiole);
        glEnd();

        MatrixFrame leaf;
        glTranslatef(petiole.x, petiole.y, petiole.z);
        glRotatef(90.0f - degrees, 0, 1, 0);
        glRotatef(-27.0f + 11.0f * (i % 6), 1, 0, 0);
        glRotatef(8.0f * (i % 5 - 2), 0, 0, 1);
        const float size = 0.20f + 0.029f * ((i * 3) % 5);
        glScalef(size * 0.93f, size, size);
        glTranslatef(0, 0, 0.77f);
        mapleLeaf(shades[(i * 2 + static_cast<int>((variation + 1.0f) * 2.0f)) % shades.size()]);
    }
}

void branch(const Branch& shape, int depth, Foliage foliage, float variation) {
    taperedBark(shape, depth == kTreeDepth);
    if (depth == 1) {
        foliageSpray(shape, foliage, variation);
        return;
    }

    // Alternate a sweeping lateral shoot with a steeper leader.
    for (const bool leader : {false, true}) {
        MatrixFrame fork;
        const Vec origin = shape.center(leader ? 0.95f : 0.67f);
        glTranslatef(origin.x, origin.y, origin.z);
        glRotatef((leader ? 118.0f : -44.0f) + 18.0f * variation + 13.0f * depth, 0, 1, 0);
        glRotatef((leader ? 20.0f : 43.0f) - 7.0f * variation, 0, 0, 1);
        const float length = shape.length * (leader ? 0.75f : 0.68f);
        branch({length, shape.radius * (leader ? 0.52f : 0.48f), length * (leader ? 0.16f : -0.21f)},
               depth - 1, foliage, leader ? -variation * 0.53f : variation * 0.74f);
    }
}

}  // namespace

void Placement::apply() const {
    glTranslatef(position.x, position.y, position.z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    glScalef(scale.x, scale.y, scale.z);
}

void color(const Vec& rgb) {
    glColor3f(rgb.r, rgb.g, rgb.b);
}

void block(const Vec& center, const Vec& size, const Vec& rgb) {
    MatrixFrame part;
    glTranslatef(center.x, center.y, center.z);
    glScalef(size.x, size.y, size.z);
    color(rgb);
    citylab::shapes::box(1.0f, 1.0f, 1.0f);
}

void beam(const Vec& from, const Vec& to, float width, float depth, const Vec& rgb) {
    const Vec direction = to - from;
    const Vec middle = (from + to) * 0.5f;
    MatrixFrame part;
    glTranslatef(middle.x, middle.y, middle.z);
    glRotatef(glm::degrees(std::atan2(-direction.x, direction.y)), 0.0f, 0.0f, 1.0f);
    block({}, {width, glm::length(direction), depth}, rgb);
}

void surface(float x, float y, float z, float width, float depth, const Vec& rgb) {
    MatrixFrame part;
    glTranslatef(x, y, z);
    color(rgb);
    citylab::shapes::plane(width, depth);
}

void medallion(float x, float y, float z, float radius, const Vec& rgb, int slices) {
    MatrixFrame part;
    glTranslatef(x, y, z);
    color(rgb);
    citylab::shapes::disk(radius, slices);
}

// A framed study of folded paper. The surface and relief are separate geometry.
void artwork(int edition) {
    constexpr std::array<Vec, 4> grounds{teal, ink, clay, sand};
    constexpr std::array<Vec, 4> papers{amber, glaze, limestone, clay};
    block({0.0f, 0.0f, -0.08f}, {2.16f, 1.66f, 0.16f}, ink);
    block({0.0f, 0.0f, 0.02f}, {2.04f, 1.54f, 0.08f}, porcelain);
    block({0.0f, 0.0f, 0.075f}, {1.88f, 1.38f, 0.04f}, grounds[edition]);

    MatrixFrame paper;
    glTranslatef(0.0f, 0.0f, 0.14f);
    glRotatef(11.0f * edition - 13.0f, 0.0f, 0.0f, 1.0f);
    glBegin(GL_TRIANGLES);
    const Vec left{-0.74f, -0.28f, 0.0f}, top{-0.14f, 0.49f, 0.0f};
    const Vec right{0.74f, 0.24f, 0.0f}, base{0.30f, -0.48f, 0.0f};
    const Vec fold{0.02f, 0.04f, 0.15f};
    color(papers[edition]);
    triangle(left, fold, top);
    color(porcelain);
    triangle(top, fold, right);
    color(papers[(edition + 1) % papers.size()]);
    triangle(right, fold, base);
    color(bronze);
    triangle(base, fold, left);
    glEnd();
}

void seat() {
    for (const float x : {-0.96f, 0.96f}) {
        block({x, 0.22f, 0.0f}, {0.22f, 0.44f, 0.68f}, ink);
    }
    for (const float z : {-0.25f, 0.0f, 0.25f}) {
        block({0.0f, 0.48f, z}, {2.72f, 0.12f, 0.20f}, bronze);
    }
    block({0.0f, 0.14f, 0.0f}, {2.0f, 0.08f, 0.11f}, ink);
}

void bollard() {
    block({0.0f, 0.035f, 0.0f}, {0.32f, 0.07f, 0.32f}, bronze);
    block({0.0f, 0.37f, 0.0f}, {0.18f, 0.68f, 0.19f}, ink);
    block({0.0f, 0.73f, 0.0f}, {0.16f, 0.10f, 0.17f}, porcelain);
    block({0.0f, 0.81f, 0.0f}, {0.24f, 0.06f, 0.24f}, bronze);
}

void galleryDoor() {
    constexpr std::array<glm::vec2, 6> outline{{
        {-1.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 2.50f}, {0.70f, 2.80f},
        {-0.70f, 2.80f}, {-1.0f, 2.50f},
    }};
    color(teal);
    extrusion(outline, 0.075f);
    for (const float face : {-1.0f, 1.0f}) {
        const float z = face * 0.085f;
        block({0.0f, 1.44f, z}, {1.63f, 2.30f, 0.02f}, glaze);
        for (const float x : {-0.55f, 0.0f, 0.55f}) {
            block({x, 1.44f, face * 0.101f}, {0.025f, 2.30f, 0.025f}, teal);
        }
        block({0.0f, 1.12f, face * 0.125f}, {1.38f, 0.055f, 0.06f}, amber);
    }
}

void foldedRoof(const Vec& accent) {
    constexpr std::array<glm::vec2, 4> profile{{
        {-0.5f, 0.0f}, {0.5f, 0.0f}, {0.5f, 1.0f}, {-0.5f, 0.20f},
    }};
    color(porcelain);
    extrusion(profile, 0.5f);

    const auto onRoof = [](float x, float z, float clearance) {
        return Vec{x, 0.60f + 0.80f * x + clearance, z};
    };
    // Alternating standing-seam panels follow the slope of the folded roof.
    glBegin(GL_QUADS);
    for (int panel = 0; panel < 10; ++panel) {
        const float a = -0.495f + panel * 0.099f;
        const float b = a + 0.088f;
        color(panel < 2 ? accent : limestone * (0.89f + 0.04f * (panel % 3)));
        quad(onRoof(a, -0.495f, 0.006f), onRoof(a, 0.495f, 0.006f),
             onRoof(b, 0.495f, 0.006f), onRoof(b, -0.495f, 0.006f));
        color(panel < 2 ? ink : sand);
        quad(onRoof(b, -0.495f, 0.013f), onRoof(b, 0.495f, 0.013f),
             onRoof(b + 0.004f, 0.495f, 0.013f), onRoof(b + 0.004f, -0.495f, 0.013f));
    }
    glEnd();
}

void ribbon() {
    constexpr std::array<Vec, 4> faces{clay, bronze, amber, porcelain};
    glBegin(GL_QUADS);
    for (int i = 0; i < kRibbonSections; ++i) {
        const auto current = ribbonSection(i);
        const auto next = ribbonSection((i + 1) % kRibbonSections);
        for (std::size_t face = 0; face < faces.size(); ++face) {
            const auto adjacent = (face + 1) % faces.size();
            color(faces[face] * (1.0f - 0.045f * (i % 4)));
            quad(current[face], next[face], next[adjacent], current[adjacent]);
        }
    }
    glEnd();
}

void paperSail(const Vec& tint) {
    constexpr std::array<Vec, 6> edge{{
        {-0.27f, 0.0f, 0.0f}, {0.34f, 0.0f, 0.0f}, {0.63f, 0.56f, -0.09f},
        {0.29f, 1.0f, 0.16f}, {-0.35f, 0.87f, -0.08f}, {-0.59f, 0.39f, -0.17f},
    }};
    constexpr Vec crease{-0.08f, 0.48f, 0.29f};
    constexpr Vec thickness{0.0f, 0.0f, 0.026f};
    constexpr std::array<float, 6> shades{0.92f, 1.0f, 0.80f, 0.66f, 0.71f, 0.86f};
    glBegin(GL_TRIANGLES);
    for (std::size_t i = 0; i < edge.size(); ++i) {
        const Vec a = edge[i];
        const Vec b = edge[(i + 1) % edge.size()];
        color(tint * shades[i]);
        triangle(crease, a, b);
        triangle(crease - thickness, b - thickness, a - thickness);
    }
    glEnd();
    color(tint * 0.65f);
    glBegin(GL_QUADS);
    for (std::size_t i = 0; i < edge.size(); ++i) {
        const Vec a = edge[i];
        const Vec b = edge[(i + 1) % edge.size()];
        quad(a, a - thickness, b - thickness, b);
    }
    glEnd();
}

void ceramicVessel(int sides, const Vec& body, const Vec& slip) {
    // Radius and height of the stepped ceramic profile.
    constexpr std::array<glm::vec2, 9> profile{{
        {0.41f, 0.0f}, {0.55f, 0.16f}, {0.76f, 0.43f}, {0.84f, 0.80f},
        {0.63f, 1.19f}, {0.36f, 1.44f}, {0.43f, 1.60f}, {0.35f, 1.60f},
        {0.28f, 1.28f},
    }};
    const auto rotated = [&](std::size_t row, int side) {
        const float a = side % sides * kFullTurn / sides;
        const glm::vec2 p = profile[row];
        return Vec{p.x * std::cos(a), p.y, -p.x * std::sin(a)};
    };
    glBegin(GL_QUADS);
    for (std::size_t row = 0; row + 1 < profile.size(); ++row) {
        color(row == 6 ? amber : (row % 2 == 0 ? body : slip));
        for (int i = 0; i < sides; ++i) {
            quad(rotated(row, i), rotated(row, i + 1),
                 rotated(row + 1, i + 1), rotated(row + 1, i));
        }
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    const std::size_t interior = profile.size() - 1;
    for (int i = 0; i < sides; ++i) {
        color(body);
        triangle({0.0f, 0.0f, 0.0f}, rotated(0, i + 1), rotated(0, i));
        color(ink);
        triangle({0.0f, profile.back().y, 0.0f}, rotated(interior, i), rotated(interior, i + 1));
    }
    glEnd();
}

void gardenTree(Foliage foliage, float lean) {
    branch({1.86f, 0.15f, 0.20f * lean}, kTreeDepth, foliage, lean);
}

}  // namespace team06
