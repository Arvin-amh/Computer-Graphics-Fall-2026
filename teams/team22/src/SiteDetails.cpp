#include "SiteDetails.h"
#include "Drawing.h"
#include "PlantingLayout.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace team22 {
namespace {
using namespace drawing;
using namespace citylab;

constexpr int treeDepth = 2;
constexpr float trunkRadius = .20f;
constexpr float trunkLength = 2.45f;

void branch(int depth, float radius, float length) {
    color({.38f, .27f, .17f});
    shapes::cylinder(radius, length, 8);
    glTranslatef(0, length, 0);
    if (depth == 0) {
        color({.31f, .51f, .23f});
        shapes::sphere(.82f, 8, 4);
        return;
    }

    for (float side : {-1.f, 1.f}) {
        glPushMatrix();
        glRotatef(side * 44.f, 0, 1, 0);
        glRotatef(side * 29.f, 0, 0, 1);
        branch(depth - 1, radius * .57f, length * .64f);
        glPopMatrix();
    }
}

struct TankRing { float radius, height; };
constexpr std::array<TankRing, 7> tankProfile{{
    {1.06f, 0}, {1.30f, .25f}, {1.34f, .62f}, {1.34f, 2.50f},
    {1.25f, 2.77f}, {.77f, 3.04f}, {.34f, 3.10f}
}};
constexpr int tankSlices = 16;

glm::vec3 rotateProfilePoint(float radius, float height, int slice) {
    const float angle = 6.28318530718f * (slice % tankSlices) / tankSlices;
    // Ry(angle) applied to (radius, height, 0).
    return {radius * std::cos(angle), height, -radius * std::sin(angle)};
}

void tankVertex(TankRing ring, int slice) {
    const auto p = rotateProfilePoint(ring.radius, ring.height, slice);
    glVertex3f(p.x, p.y, p.z);
}

void tankCap(TankRing ring, int direction) {
    glNormal3f(0, static_cast<float>(direction), 0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0, ring.height, 0);
    for (int slice = 0; slice <= tankSlices; ++slice)
        tankVertex(ring, tankSlices + direction * slice);
    glEnd();
}

void tankShell() {
    for (std::size_t row = 1; row < tankProfile.size(); ++row) {
        const auto lower = tankProfile[row - 1];
        const auto upper = tankProfile[row];
        color(row % 2 == 0 ? Color{.76f, .79f, .76f} : Color{.84f, .86f, .81f});
        glBegin(GL_QUAD_STRIP);
        for (int slice = 0; slice <= tankSlices; ++slice) {
            const auto normal = glm::normalize(rotateProfilePoint(
                upper.height - lower.height, lower.radius - upper.radius, slice));
            glNormal3f(normal.x, normal.y, normal.z);
            tankVertex(upper, slice);
            tankVertex(lower, slice);
        }
        glEnd();
    }
    color({.81f, .83f, .79f});
    tankCap(tankProfile.front(), -1);
    tankCap(tankProfile.back(), 1);
}
}  // namespace

void drawBranchingTree(citylab::Context& ctx, float x, float z, float heading) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(heading, 0, 1, 0);
    branch(treeDepth, trunkRadius, trunkLength);
    glPopMatrix();
    ctx.addCollider({x - trunkRadius, 0, z - trunkRadius},
                    {x + trunkRadius, trunkLength, z + trunkRadius});
}

void drawWaterTank(citylab::Context& ctx, float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    block(0, .13f, 0, 3.15f, .26f, 3.15f, {.59f, .61f, .57f});
    glTranslatef(0, .26f, 0);
    tankShell();
    block(0, 1.53f, 1.37f, .80f, .26f, .09f, {.07f, .44f, .36f});
    for (float y : {1.47f, 1.58f})
        block(0, y, 1.419f, .48f, .025f, .012f, {.92f, .94f, .87f});
    glPopMatrix();
    ctx.addCollider({x - 1.36f, .26f, z - 1.36f},
                    {x + 1.36f, .26f + tankProfile.back().height, z + 1.43f});
}

namespace {
// A closed rounded crown follows the original topiary design.
void roundShrub(glm::vec3 base, float radius, float height, unsigned variant) {
    glPushAttrib(GL_LIGHTING_BIT | GL_ENABLE_BIT | GL_CURRENT_BIT);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);
    glPushMatrix();
    glTranslatef(base.x, base.y + height * .5f, base.z);
    glScalef(radius, height * .5f, radius);
    constexpr std::array<Color, 3> foliage{{
        {.23f, .43f, .19f}, {.30f, .50f, .22f}, {.35f, .54f, .23f}
    }};
    color(foliage[variant % foliage.size()]);
    constexpr int crownSlices = 12, crownStacks = 6;
    shapes::sphere(1, crownSlices, crownStacks);
    glPopMatrix();
    glPopAttrib();
}
}

void drawMixedPlanting(float x, float y, float z, float w, float d, unsigned theme) {
    if (w <= .25f || d <= .25f) return;
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_CULL_FACE);
    paving(x, y + .003f, z, w - .25f, d - .25f, {.32f, .49f, .29f});
    const auto layout = planting::makeLayout(w, d);
    for (int i = -1; i <= 1; ++i) {
        const float offset = i * layout.spacing;
        const float size = layout.radius * (i == 0 ? 1.f : .96f);
        const glm::vec3 base{x + (layout.alongZ ? 0 : offset), y,
                             z + (layout.alongZ ? offset : 0)};
        roundShrub(base, size, size * 1.82f, theme + i + 1);
    }
    glPopAttrib();
}
}
