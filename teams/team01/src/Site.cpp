#include "Plot.h"

#include <array>
#include <cmath>

namespace team01 {
namespace {

using namespace citylab;

constexpr float grassY = 0.0f;
constexpr float curbY = 0.025f;
constexpr float pavingY = 0.04f;
constexpr float junctionHalfDepth = 2.1f;
constexpr float wallHeight = 0.95f;
constexpr float wallThickness = 0.50f;
constexpr float pi = 3.14159265358979323846f;
constexpr float gardenX = -22.0f;
constexpr float gardenSetback = 14.5f;
constexpr float gardenHalfWidth = 8.85f;
constexpr float gardenHalfDepth = 6.0f;
constexpr float gardenPathHalfWidth = 1.8f;
constexpr float sculptureX = gardenX + 3.65f;
constexpr float sculptureSetback = gardenSetback - 1.4f;
constexpr float sculptureCenterY = 2.55f;
constexpr float sculptureHalfWidth = 3.1f;
constexpr float sculptureHalfDepth = 2.65f;
constexpr float sculptureHeight = 4.4f;
constexpr float fountainX = gardenX - 3.55f;
constexpr float fountainSetback = gardenSetback - 0.2f;
constexpr float fountainRadius = 2.65f;
constexpr float fountainRimY = 0.68f;
constexpr float waterY = 0.51f;

struct WallSection {
    float left;
    float right;
    float back;
    float front;
};

std::array<WallSection, 5> boundarySections(const PlotLayout& layout) {
    constexpr float setback = 0.30f;
    const float x = layout.halfWidth - setback;
    const float z = layout.halfDepth - setback;
    const float gate = layout.gateWidth * 0.5f + setback;
    return {{{-x, x, -z, -z + wallThickness},
             {-x, -x + wallThickness, -z + wallThickness, z - wallThickness},
             {x - wallThickness, x, -z + wallThickness, z - wallThickness},
             {-x, -gate, z - wallThickness, z},
             {gate, x, z - wallThickness, z}}};
}

void drawBoundary(const PlotLayout& layout) {
    for (const auto& section : boundarySections(layout)) {
        const float width = section.right - section.left;
        const float depth = section.front - section.back;
        glPushMatrix();
        glTranslatef((section.left + section.right) * 0.5f, 0.0f,
                     (section.back + section.front) * 0.5f);
        glTranslatef(0.0f, 0.40f, 0.0f);
        glColor3f(0.62f, 0.66f, 0.69f);
        shapes::box(width, 0.80f, depth);
        glTranslatef(0.0f, 0.475f, 0.0f);
        glColor3f(0.23f, 0.29f, 0.36f);
        shapes::box(width, 0.15f, depth);
        glPopMatrix();
    }
}

void surface(float x, float y, float z, float width, float depth) {
    glPushMatrix();
    glTranslatef(x, y, z);
    shapes::plane(width, depth);
    glPopMatrix();
}

void paving(float left, float right, float back, float front) {
    const float centerX = (left + right) * 0.5f;
    const float width = right - left;
    constexpr float edge = 0.22f;
    constexpr float joint = 0.035f;
    constexpr float slabDepth = 2.0f;

    glColor3f(0.47f, 0.51f, 0.56f);
    surface(centerX, curbY, (back + front) * 0.5f, width, front - back);

    const int rows = static_cast<int>(std::ceil((front - back) / slabDepth));
    const float rowDepth = (front - back) / static_cast<float>(rows);
    for (int row = 0; row < rows; ++row) {
        const float shade = row % 2 == 0 ? 0.59f : 0.56f;
        glColor3f(shade, shade + 0.015f, shade - 0.015f);
        surface(centerX, pavingY, back + (static_cast<float>(row) + 0.5f) * rowDepth,
                width - 2.0f * edge, rowDepth - joint);
    }
}

void drawPathLight(float x, float z, float yaw) {
    glPushMatrix();
    glTranslatef(x, grassY, z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    glColor3f(0.18f, 0.22f, 0.29f);
    shapes::cylinder(0.27f, 0.14f, 10);
    shapes::cylinder(0.09f, 1.15f, 10);
    glTranslatef(0.0f, 1.15f, 0.0f);
    glColor3f(0.93f, 0.83f, 0.56f);
    shapes::box(0.30f, 0.18f, 0.24f);
    glTranslatef(0.0f, 0.11f, 0.035f);
    glColor3f(0.18f, 0.22f, 0.29f);
    shapes::box(0.39f, 0.10f, 0.37f);
    glPopMatrix();
}

void drawSolarSystemSculpture(float x, float z) {
    struct Planet {
        float orbit;
        float angle;
        float radius;
        std::array<float, 3> color;
    };
    constexpr std::array<Planet, 8> planets{{
        {0.76f, 160.0f, 0.10f, {0.65f, 0.61f, 0.54f}},  // Mercury
        {1.01f,  35.0f, 0.15f, {0.91f, 0.68f, 0.36f}},  // Venus
        {1.27f, 225.0f, 0.16f, {0.23f, 0.55f, 0.88f}},  // Earth
        {1.54f, 105.0f, 0.12f, {0.82f, 0.33f, 0.21f}},  // Mars
        {1.85f, 325.0f, 0.25f, {0.83f, 0.57f, 0.41f}},  // Jupiter
        {2.19f, 195.0f, 0.20f, {0.87f, 0.75f, 0.51f}},  // Saturn
        {2.53f,  70.0f, 0.16f, {0.44f, 0.78f, 0.78f}},  // Uranus
        {2.86f, 275.0f, 0.16f, {0.28f, 0.42f, 0.80f}},  // Neptune
    }};

    glPushMatrix();
    glTranslatef(x, grassY, z);
    glColor3f(0.28f, 0.34f, 0.41f);
    shapes::cylinder(1.26f, 0.28f);
    glTranslatef(0.0f, 0.28f, 0.0f);
    glColor3f(0.62f, 0.66f, 0.69f);
    shapes::cylinder(1.12f, 0.38f);
    glColor3f(0.29f, 0.35f, 0.42f);
    shapes::cylinder(0.14f, sculptureCenterY - 0.28f, 12);

    glTranslatef(0.0f, sculptureCenterY - 0.28f, 0.0f);
    glRotatef(32.0f, 1.0f, 0.0f, 0.0f);
    glColor3f(0.52f, 0.43f, 0.28f);
    for (const float angle : {0.0f, 120.0f, 240.0f}) {
        glPushMatrix();
        glRotatef(angle, 0.0f, 1.0f, 0.0f);
        glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
        shapes::cylinder(0.03f, planets.back().orbit, 8);
        glPopMatrix();
    }

    glColor3f(0.99f, 0.67f, 0.16f);
    shapes::sphere(0.52f, 16, 10);
    for (const auto& planet : planets) {
        glColor3f(0.73f, 0.62f, 0.43f);
        shapes::torus(planet.orbit, 0.035f, 32, 4);
        glPushMatrix();
        glRotatef(planet.angle, 0.0f, 1.0f, 0.0f);
        glTranslatef(planet.orbit, 0.0f, 0.0f);
        glColor3fv(planet.color.data());
        shapes::sphere(planet.radius, 10, 6);
        glPopMatrix();
    }

    const auto& saturn = planets[5];
    glRotatef(saturn.angle, 0.0f, 1.0f, 0.0f);
    glTranslatef(saturn.orbit, 0.0f, 0.0f);
    glRotatef(25.0f, 0.0f, 0.0f, 1.0f);
    glColor3f(0.78f, 0.68f, 0.49f);
    shapes::torus(0.28f, 0.032f, 20, 4);
    glPopMatrix();
}

void drawFountainJet() {
    constexpr int segments = 9;
    constexpr int sides = 5;
    constexpr float reach = 2.04f;
    constexpr float startY = 1.15f;
    constexpr float rise = 1.05f;
    constexpr float radius = 0.046f;

    for (int side = 0; side < sides; ++side) {
        glBegin(GL_QUAD_STRIP);
        for (int segment = 0; segment <= segments; ++segment) {
            const float t = static_cast<float>(segment) / segments;
            const float x = 0.11f + reach * t;
            const float y = (1.0f - t) * startY + t * waterY + 4.0f * rise * t * (1.0f - t);
            const float slope = waterY - startY + 4.0f * rise * (1.0f - 2.0f * t);
            const float length = std::hypot(reach, slope);
            for (const int edge : {side, side + 1}) {
                const float angle = 2.0f * pi * edge / sides;
                const float nx = -slope * std::cos(angle) / length;
                const float ny = reach * std::cos(angle) / length;
                const float nz = std::sin(angle);
                glNormal3f(nx, ny, nz);
                glVertex3f(x + radius * nx, y + radius * ny, radius * nz);
            }
        }
        glEnd();
    }
}

void drawFountain(float z) {
    glPushMatrix();
    glTranslatef(fountainX, pavingY, z);
    glColor3f(0.37f, 0.45f, 0.49f);
    shapes::cylinder(fountainRadius, 0.15f, 40);
    glTranslatef(0.0f, 0.15f, 0.0f);
    glColor3f(0.60f, 0.66f, 0.68f);
    shapes::cylinder(2.54f, fountainRimY - 0.15f, 40, false);
    glTranslatef(0.0f, waterY - 0.15f, 0.0f);
    glColor3f(0.12f, 0.52f, 0.66f);
    shapes::disk(2.49f, 40);
    glColor3f(0.43f, 0.77f, 0.84f);
    for (const float radius : {0.8f, 1.42f, 2.35f}) {
        shapes::torus(radius, 0.022f, 24, 4);
    }
    glColor3f(0.40f, 0.48f, 0.51f);
    shapes::cylinder(0.29f, 0.59f, 16);
    glTranslatef(0.0f, fountainRimY - waterY, 0.0f);
    glColor3f(0.75f, 0.79f, 0.78f);
    shapes::torus(2.49f, 0.15f, 36, 6);
    glTranslatef(0.0f, 0.43f, 0.0f);
    glColor3f(0.63f, 0.48f, 0.27f);
    shapes::cylinder(0.23f, 0.09f, 16);
    glTranslatef(0.0f, -1.11f, 0.0f);

    for (int jet = 0; jet < 6; ++jet) {
        glPushMatrix();
        glRotatef(15.0f + 60.0f * jet, 0.0f, 1.0f, 0.0f);
        glColor3f(0.55f, 0.83f, 0.92f);
        drawFountainJet();
        glTranslatef(2.15f, waterY, 0.0f);
        glColor3f(0.76f, 0.91f, 0.95f);
        shapes::torus(0.16f, 0.023f, 10, 4);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawShrub(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0.43f, z);
    glColor3f(0.19f, 0.37f, 0.16f);
    shapes::sphere(0.52f, 12, 7);
    glTranslatef(-0.30f, -0.12f, 0.13f);
    glColor3f(0.25f, 0.46f, 0.20f);
    shapes::sphere(0.34f, 10, 6);
    glTranslatef(0.63f, 0.04f, -0.04f);
    glColor3f(0.29f, 0.49f, 0.21f);
    shapes::sphere(0.39f, 10, 6);
    glPopMatrix();
}

void drawFlower(float x, float z, float height, const std::array<float, 3>& color) {
    glPushMatrix();
    glTranslatef(x, curbY, z);
    glColor3f(0.24f, 0.43f, 0.17f);
    shapes::cylinder(0.025f, height, 5, false);
    glTranslatef(0.0f, height, 0.0f);
    glColor3fv(color.data());
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int point = 0; point <= 10; ++point) {
        const float angle = 2.0f * pi * point / 10;
        const float radius = point % 2 == 0 ? 0.18f : 0.09f;
        glVertex3f(radius * std::cos(angle), 0.035f, -radius * std::sin(angle));
    }
    glEnd();
    glTranslatef(0.0f, 0.04f, 0.0f);
    glColor3f(0.98f, 0.72f, 0.19f);
    shapes::disk(0.065f, 8);
    glPopMatrix();
}

void drawFlowerBed(float x, float z, float width, int flowerCount) {
    constexpr std::array<std::array<float, 3>, 3> colors{{
        {0.92f, 0.34f, 0.49f}, {0.61f, 0.42f, 0.83f}, {1.0f, 0.87f, 0.46f},
    }};
    glColor3f(0.43f, 0.47f, 0.47f);
    surface(x, pavingY + 0.02f, z, width, 1.62f);
    glColor3f(0.29f, 0.23f, 0.17f);
    surface(x, pavingY + 0.03f, z, width - 0.20f, 1.42f);
    drawShrub(x - width * 0.5f + 0.88f, z);
    drawShrub(x + width * 0.5f - 0.88f, z);
    const float flowerWidth = width - 3.4f;
    for (int i = 0; i < flowerCount; ++i) {
        const float fraction = (static_cast<float>(i) + 0.5f) / flowerCount;
        const float flowerX = x + (fraction - 0.5f) * flowerWidth;
        drawFlower(flowerX, z - 0.38f + (i % 5) * 0.19f, 0.29f + (i % 4) * 0.055f,
                   colors[(i / 2) % colors.size()]);
    }
}

void drawEntranceGarden(const PlotLayout& layout, float entryHalfWidth) {
    const float gateZ = layout.halfDepth;
    const float gardenZ = gateZ - gardenSetback;
    paving(gardenX - gardenHalfWidth, gardenX + gardenHalfWidth,
           gardenZ - gardenHalfDepth, gardenZ + gardenHalfDepth);
    paving(gardenX + gardenHalfWidth, -entryHalfWidth,
           gardenZ - gardenPathHalfWidth, gardenZ + gardenPathHalfWidth);
    drawSolarSystemSculpture(sculptureX, gateZ - sculptureSetback);
    drawFountain(gateZ - fountainSetback);
    drawFlowerBed(gardenX - 1.05f, gardenZ - 5.0f, 13.8f, 24);
    drawFlowerBed(fountainX, gardenZ + 5.0f, 8.8f, 14);
}

void drawCampusPaths(const PlotLayout& layout, float entryHalfWidth,
                     float junctionBack, float junctionFront, float branchHalfWidth) {
    constexpr float sidePathHalfWidth = 1.25f;
    const float west = -layout.halfWidth + 3.0f;
    const float east = layout.halfWidth - 3.0f;
    const float rearBack = layout.pavilionZ + 3.05f;
    const float rearFront = layout.pavilionZ + 5.75f;
    const float gardenZ = layout.halfDepth - gardenSetback;

    // Central promenade, then the return paths around both buildings.
    paving(-entryHalfWidth, entryHalfWidth, rearFront, junctionBack);
    paving(west - sidePathHalfWidth, east + sidePathHalfWidth, rearBack, rearFront);
    for (const float x : {west, east}) {
        paving(x - sidePathHalfWidth, x + sidePathHalfWidth, rearFront, junctionBack);
    }
    paving(west - sidePathHalfWidth, layout.observatoryX - branchHalfWidth, junctionBack, junctionFront);
    paving(layout.planetariumX + branchHalfWidth, east + sidePathHalfWidth, junctionBack, junctionFront);

    // Link the front courtyards back into the side walks.
    paving(west - sidePathHalfWidth, west + sidePathHalfWidth, junctionFront, gardenZ - gardenPathHalfWidth);
    paving(west - sidePathHalfWidth, gardenX - gardenHalfWidth,
           gardenZ - gardenPathHalfWidth, gardenZ + gardenPathHalfWidth);
    paving(east - sidePathHalfWidth, east + sidePathHalfWidth, junctionFront,
           layout.courtZ - gardenPathHalfWidth);
    paving(entryHalfWidth, layout.courtX - PlotLayout::courtHalfWidth,
           layout.courtZ - gardenPathHalfWidth, layout.courtZ + gardenPathHalfWidth);
    paving(layout.courtX + PlotLayout::courtHalfWidth, east + sidePathHalfWidth,
           layout.courtZ - gardenPathHalfWidth, layout.courtZ + gardenPathHalfWidth);

    paving(layout.sundialX - 1.12f, layout.sundialX + 1.12f, junctionFront, gardenZ - gardenHalfDepth);
    for (const float x : {layout.observatoryX - 7.1f, layout.observatoryX + 4.5f}) {
        paving(x - 1.12f, x + 1.12f, layout.pavilionZ + 1.78f, rearBack);
    }
}

}  // namespace

void addSiteColliders(citylab::Context& ctx, const PlotLayout& layout) {
    for (const auto& section : boundarySections(layout)) {
        ctx.addCollider({section.left, 0.0f, section.back},
                        {section.right, wallHeight, section.front});
    }

    const float sculptureZ = layout.halfDepth - sculptureSetback;
    ctx.addCollider({sculptureX - sculptureHalfWidth, grassY, sculptureZ - sculptureHalfDepth},
                    {sculptureX + sculptureHalfWidth, sculptureHeight, sculptureZ + sculptureHalfDepth});

    const float fountainZ = layout.halfDepth - fountainSetback;
    ctx.addCollider({fountainX - fountainRadius, grassY, fountainZ - fountainRadius},
                    {fountainX + fountainRadius, pavingY + fountainRimY + 0.15f,
                     fountainZ + fountainRadius});
}

void drawSite(const PlotLayout& layout) {
    constexpr int grassStripes = 16;
    const float stripeWidth = 2.0f * layout.halfWidth / grassStripes;
    for (int i = 0; i < grassStripes; ++i) {
        const float shade = i % 2 == 0 ? 0.0f : 0.011f;
        glColor3f(0.235f + shade, 0.382f + shade, 0.24f + shade);
        surface(-layout.halfWidth + (static_cast<float>(i) + 0.5f) * stripeWidth,
                grassY, 0.0f, stripeWidth, 2.0f * layout.halfDepth);
    }

    constexpr float junctionFront = PlotLayout::junctionZ + junctionHalfDepth;
    constexpr float junctionBack = PlotLayout::junctionZ - junctionHalfDepth;
    const float entryHalfWidth = layout.gateWidth * 0.24f;
    paving(-entryHalfWidth, entryHalfWidth, junctionFront, layout.halfDepth);
    constexpr float branchHalfWidth = 1.8f;
    paving(layout.observatoryX - branchHalfWidth, layout.planetariumX + branchHalfWidth,
           junctionBack, junctionFront);

    paving(layout.observatoryX - branchHalfWidth, layout.observatoryX + branchHalfWidth,
           layout.observatoryZ + PlotLayout::observatoryRadius + PlotLayout::entranceDepth, junctionBack);
    paving(layout.planetariumX - branchHalfWidth, layout.planetariumX + branchHalfWidth,
           layout.planetariumZ + PlotLayout::planetariumHalfDepth, junctionBack);

    drawCampusPaths(layout, entryHalfWidth, junctionBack, junctionFront, branchHalfWidth);
    drawBoundary(layout);
    drawEntranceGarden(layout, entryHalfWidth);

    for (const float side : {-1.0f, 1.0f}) {
        for (int i = 1; i <= 3; ++i) {
            const float plazaZ = side < 0.0f ? layout.halfDepth - gardenSetback : layout.courtZ;
            const float z = i == 2 ? plazaZ + gardenPathHalfWidth + 0.7f
                : junctionFront + (layout.halfDepth - junctionFront) * (0.25f * i);
            drawPathLight(side * (entryHalfWidth + 0.7f), z, side * 90.0f);
        }
    }
}

}  // namespace team01
