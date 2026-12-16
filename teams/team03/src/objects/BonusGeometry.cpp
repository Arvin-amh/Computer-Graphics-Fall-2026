#include "BonusGeometry.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

#include <cmath>

namespace team03 {

namespace {

constexpr float Pi = 3.14159265f;

constexpr float GroundSurface = 0.01f;
constexpr float PlazaSurface = 0.025f;

constexpr float ShearFactor = 0.45f;

constexpr int TreeDepth = 3;
constexpr float TrunkLength = 1.45f;
constexpr float TrunkWidth = 0.24f;

constexpr float BranchLengthRatio = 0.68f;
constexpr float BranchWidthRatio = 0.65f;
constexpr float BranchAngle = 32.0f;

constexpr int VaseSegments = 16;

constexpr Color LeafColor{0.24f, 0.46f, 0.20f};

constexpr Color VaseColor{0.62f, 0.40f, 0.25f};

constexpr Color VaseAccent{0.45f, 0.28f, 0.17f};

// ============================================================
// Common geometry helpers
// ============================================================

void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform;

    transform.position = position;
    transform.scale = dimensions;

    drawing::drawBox(transform, color);
}

Vec3 calculateNormal(const Vec3& a, const Vec3& b, const Vec3& c) {
    const Vec3 u{b.x - a.x, b.y - a.y, b.z - a.z};

    const Vec3 v{c.x - a.x, c.y - a.y, c.z - a.z};

    const Vec3 n{u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x};

    const float length = std::sqrt(n.x * n.x + n.y * n.y + n.z * n.z);

    return {n.x / length, n.y / length, n.z / length};
}

void emitVertex(const Vec3& vertex) {
    glVertex3f(vertex.x, vertex.y, vertex.z);
}

void drawQuad(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d) {
    const Vec3 n = calculateNormal(a, b, c);

    glNormal3f(n.x, n.y, n.z);

    glBegin(GL_QUADS);

    emitVertex(a);
    emitVertex(b);
    emitVertex(c);
    emitVertex(d);

    glEnd();
}

void drawTriangle(const Vec3& a, const Vec3& b, const Vec3& c) {
    const Vec3 n = calculateNormal(a, b, c);

    glNormal3f(n.x, n.y, n.z);

    glBegin(GL_TRIANGLES);

    emitVertex(a);
    emitVertex(b);
    emitVertex(c);

    glEnd();
}

// ============================================================
// BONUS 1: Shear transformation
// ============================================================

void applyShear(float factor) {
    // x' = x + factor * y
    // OpenGL column-major matrix.

    const float shearMatrix[16] = {1.0f, 0.0f, 0.0f, 0.0f, factor, 1.0f, 0.0f, 0.0f,
                                   0.0f, 0.0f, 1.0f, 0.0f, 0.0f,   0.0f, 0.0f, 1.0f};

    glMultMatrixf(shearMatrix);
}

void drawInformationStand(const Vec3& position) {
    glPushMatrix();

    glTranslatef(position.x, position.y, position.z);

    // Fixed foundation.
    drawLocalBox({0.0f, 0.06f, 0.0f}, {1.65f, 0.12f, 0.90f}, colors::Concrete);

    glPushMatrix();

    // Lean both stands toward the plaza center.
    const float shear = position.x > 0.0f ? -ShearFactor : ShearFactor;

    applyShear(shear);

    // Inclined wooden support.
    drawLocalBox({0.0f, 0.60f, 0.0f}, {0.28f, 0.96f, 0.40f}, colors::DarkWood);

    // Information desk panel.
    drawLocalBox({0.0f, 1.14f, 0.0f}, {1.35f, 0.12f, 0.70f}, colors::LightWood);

    // Decorative panel surface.
    drawLocalBox({0.0f, 1.21f, 0.0f}, {1.15f, 0.02f, 0.52f}, colors::Paper);

    // Decorative lines on the panel.
    for (int i = 0; i < 3; ++i) {
        drawLocalBox({0.0f, 1.225f, -0.15f + i * 0.15f}, {0.85f, 0.01f, 0.025f}, colors::DarkWood);
    }

    glPopMatrix();

    glPopMatrix();
}

// ============================================================
// BONUS 2: Recursive tree
// ============================================================

// Draw a closed branch with exactly 24 submitted vertices.
void drawBranchPrism(float length, float width) {
    const float h = width / 2.0f;

    const Vec3 a{-h, 0.0f, h};
    const Vec3 b{h, 0.0f, h};
    const Vec3 c{h, length, h};
    const Vec3 d{-h, length, h};

    const Vec3 e{-h, 0.0f, -h};
    const Vec3 f{h, 0.0f, -h};
    const Vec3 g{h, length, -h};
    const Vec3 k{-h, length, -h};

    drawing::setColor(colors::DarkWood);

    // Front.
    drawQuad(a, b, c, d);

    // Back.
    drawQuad(f, e, k, g);

    // Left.
    drawQuad(e, a, d, k);

    // Right.
    drawQuad(b, f, g, c);

    // Top.
    drawQuad(d, c, g, k);

    // Bottom.
    drawQuad(e, f, b, a);
}

// Draw a low-poly leaf cluster using eight triangles.
void drawLeafCluster() {
    constexpr float Radius = 0.42f;

    const Vec3 top{0.0f, Radius * 1.25f, 0.0f};

    const Vec3 bottom{0.0f, -Radius * 0.65f, 0.0f};

    const Vec3 ring[] = {{Radius, 0.0f, 0.0f}, {0.0f, 0.0f, -Radius}, {-Radius, 0.0f, 0.0f}, {0.0f, 0.0f, Radius}};

    drawing::setColor(LeafColor);

    for (int i = 0; i < 4; ++i) {
        const int next = (i + 1) % 4;

        drawTriangle(top, ring[i], ring[next]);

        drawTriangle(bottom, ring[next], ring[i]);
    }
}

// Recursively draw a branch and its children.
void drawRecursiveBranch(int depth, float length, float width) {
    // Draw the current branch.
    drawBranchPrism(length, width);

    glPushMatrix();

    // Move to the end of the current branch.
    glTranslatef(0.0f, length, 0.0f);

    // Base case.
    if (depth == 0) {
        drawLeafCluster();

        glPopMatrix();

        return;
    }

    // Child branch dimensions.
    const float childLength = length * BranchLengthRatio;

    const float childWidth = width * BranchWidthRatio;

    // Change the branching plane.
    glRotatef(55.0f, 0.0f, 1.0f, 0.0f);

    // Left child branch.
    glPushMatrix();

    glRotatef(BranchAngle, 0.0f, 0.0f, 1.0f);

    drawRecursiveBranch(depth - 1, childLength, childWidth);

    glPopMatrix();

    // Right child branch.
    glPushMatrix();

    glRotatef(-BranchAngle, 0.0f, 0.0f, 1.0f);

    drawRecursiveBranch(depth - 1, childLength, childWidth);

    glPopMatrix();

    glPopMatrix();
}

void drawRecursiveTree(const Vec3& position) {
    glPushMatrix();

    glTranslatef(position.x, position.y, position.z);

    drawRecursiveBranch(TreeDepth, TrunkLength, TrunkWidth);

    glPopMatrix();
}

// ============================================================
// BONUS 3: Surface of revolution
// ============================================================

struct ProfilePoint {
    float radius;
    float height;
};

constexpr ProfilePoint VaseProfile[] = {{0.42f, 0.00f}, {0.48f, 0.12f}, {0.65f, 0.42f}, {0.60f, 0.72f},
                                        {0.40f, 1.05f}, {0.44f, 1.20f}, {0.54f, 1.35f}, {0.52f, 1.45f}};

constexpr int ProfileCount = sizeof(VaseProfile) / sizeof(VaseProfile[0]);

// Rotate a 2D profile point around the Y axis.
Vec3 revolvePoint(const ProfilePoint& point, float angle) {
    // Apply Ry(angle) to (radius, height, 0).
    return {point.radius * std::cos(angle), point.height, -point.radius * std::sin(angle)};
}

void drawVaseSurface() {
    for (int row = 0; row < ProfileCount - 1; ++row) {
        drawing::setColor(row == 0 || row == ProfileCount - 2 ? VaseAccent : VaseColor);

        for (int i = 0; i < VaseSegments; ++i) {
            const float angle0 = 2.0f * Pi * i / VaseSegments;

            const float angle1 = 2.0f * Pi * (i + 1) / VaseSegments;

            const Vec3 a = revolvePoint(VaseProfile[row], angle0);

            const Vec3 b = revolvePoint(VaseProfile[row], angle1);

            const Vec3 c = revolvePoint(VaseProfile[row + 1], angle1);

            const Vec3 d = revolvePoint(VaseProfile[row + 1], angle0);

            drawQuad(a, b, c, d);
        }
    }

    drawing::setColor(VaseAccent);

    // Close the top surface.
    const auto& top = VaseProfile[ProfileCount - 1];

    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, top.height, 0.0f);

    for (int i = 0; i <= VaseSegments; ++i) {
        const float angle = 2.0f * Pi * i / VaseSegments;

        emitVertex(revolvePoint(top, angle));
    }

    glEnd();

    // Close the bottom surface.
    const auto& bottom = VaseProfile[0];

    glNormal3f(0.0f, -1.0f, 0.0f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, bottom.height, 0.0f);

    for (int i = VaseSegments; i >= 0; --i) {
        const float angle = 2.0f * Pi * i / VaseSegments;

        emitVertex(revolvePoint(bottom, angle));
    }

    glEnd();
}

void drawDecorativeVase(const Vec3& position) {
    glPushMatrix();

    glTranslatef(position.x, position.y, position.z);

    drawVaseSurface();

    glPopMatrix();
}

// ============================================================
// Collision helper
// ============================================================

void registerBounds(citylab::Context& ctx, const Vec3& position, float halfWidth, float height, float halfDepth) {
    ctx.addCollider({position.x - halfWidth, position.y, position.z - halfDepth},
                    {position.x + halfWidth, position.y + height, position.z + halfDepth});
}

}  // namespace

// ============================================================
// Scene placement
// ============================================================

BonusGeometryModel createBonusGeometry(const SceneLayout& layout) {
    BonusGeometryModel model{};

    const float plazaZ = layout.landmark.position.z;

    const float treeX = layout.halfWidth - 10.0f;

    // Two symmetrical information stands.
    model.informationStands = {{{-10.5f, PlazaSurface, plazaZ + 6.0f}, {10.5f, PlazaSurface, plazaZ + 6.0f}}};

    // Four recursive trees on the outer lawns.
    model.recursiveTrees = {{{-treeX, GroundSurface, plazaZ - 1.0f},
                             {treeX, GroundSurface, plazaZ - 1.0f},
                             {-treeX, GroundSurface, plazaZ + 9.0f},
                             {treeX, GroundSurface, plazaZ + 9.0f}}};

    // Two symmetrical decorative vases.
    model.decorativeVases = {{{-10.5f, PlazaSurface, plazaZ - 2.0f}, {10.5f, PlazaSurface, plazaZ - 2.0f}}};

    return model;
}

void drawBonusGeometry(const BonusGeometryModel& model) {
    for (const auto& position : model.informationStands) {
        drawInformationStand(position);
    }

    for (const auto& position : model.recursiveTrees) {
        drawRecursiveTree(position);
    }

    for (const auto& position : model.decorativeVases) {
        drawDecorativeVase(position);
    }
}

void registerBonusColliders(citylab::Context& ctx, const BonusGeometryModel& model) {
    // Conservative bounds for the sheared stands.
    for (const auto& position : model.informationStands) {
        registerBounds(ctx, position, 1.35f, 1.24f, 0.45f);
    }

    // Register the tree trunks.
    for (const auto& position : model.recursiveTrees) {
        registerBounds(ctx, position, TrunkWidth / 2.0f, TrunkLength, TrunkWidth / 2.0f);
    }

    // Bounding boxes for the vases.
    for (const auto& position : model.decorativeVases) {
        registerBounds(ctx, position, 0.65f, 1.45f, 0.65f);
    }
}

}  // namespace team03
