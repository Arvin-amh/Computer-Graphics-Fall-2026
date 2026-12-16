#include "Landmark.h"
#include "CustomShapes.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

#include <cmath>

namespace team03 {

namespace {

constexpr float Pi = 3.14159265f;

constexpr float PlazaSurface = 0.025f;

constexpr Color CoverColor{0.28f, 0.17f, 0.10f};

constexpr Color PedestalColor{0.58f, 0.57f, 0.53f};

constexpr Color PlatformColor{0.68f, 0.66f, 0.61f};

constexpr Color SoilColor{0.36f, 0.26f, 0.17f};

constexpr Color LeafColor{0.22f, 0.43f, 0.19f};

// Book settings.
constexpr float BookTilt = 55.0f;

constexpr Vec3 BookPosition{0.0f, 3.48f, 0.0f};

// Circular platform settings.
constexpr int PlatformSegments = 32;

constexpr float LowerRadius = 3.10f;
constexpr float UpperRadius = 2.70f;

constexpr float LowerPlatformTop = 0.18f;
constexpr float UpperPlatformTop = 0.36f;

// Main pedestal.
constexpr Vec3 PedestalPosition{0.0f, 1.17f, 0.25f};

constexpr Vec3 PedestalDimensions{2.20f, 1.62f, 1.45f};

// Book support.
constexpr Vec3 SupportPosition{0.0f, 2.32f, 0.65f};

constexpr Vec3 SupportDimensions{1.50f, 0.68f, 1.20f};

// Plaza furniture positions.
constexpr float DecorationX = 15.0f;
constexpr float BenchZ = 4.0f;
constexpr float PlanterZ = -2.0f;

// Draw a box in the current coordinate system.
void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform;

    transform.position = position;
    transform.scale = dimensions;

    drawing::drawBox(transform, color);
}

// Draw a closed circular platform.
void drawRoundPlatform(float radius, float bottom, float top, const Color& color) {
    drawing::setColor(color);

    // Top surface.
    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, top, 0.0f);

    for (int i = PlatformSegments; i >= 0; --i) {
        const float angle = 2.0f * Pi * i / PlatformSegments;

        glVertex3f(radius * std::cos(angle), top, radius * std::sin(angle));
    }

    glEnd();

    // Bottom surface.
    glNormal3f(0.0f, -1.0f, 0.0f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, bottom, 0.0f);

    for (int i = 0; i <= PlatformSegments; ++i) {
        const float angle = 2.0f * Pi * i / PlatformSegments;

        glVertex3f(radius * std::cos(angle), bottom, radius * std::sin(angle));
    }

    glEnd();

    // Outer circular wall.
    for (int i = 0; i < PlatformSegments; ++i) {
        const float angle0 = 2.0f * Pi * i / PlatformSegments;

        const float angle1 = 2.0f * Pi * (i + 1) / PlatformSegments;

        const float x0 = radius * std::cos(angle0);

        const float z0 = radius * std::sin(angle0);

        const float x1 = radius * std::cos(angle1);

        const float z1 = radius * std::sin(angle1);

        const float middleAngle = (angle0 + angle1) / 2.0f;

        glNormal3f(std::cos(middleAngle), 0.0f, std::sin(middleAngle));

        glBegin(GL_QUADS);

        glVertex3f(x0, bottom, z0);
        glVertex3f(x0, top, z0);
        glVertex3f(x1, top, z1);
        glVertex3f(x1, bottom, z1);

        glEnd();
    }
}

// Draw one half of the open book.
void drawBookHalf(bool leftSide) {
    glPushMatrix();

    if (leftSide) {
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    }

    // Book cover.
    glPushMatrix();

    drawing::setColor(CoverColor);

    glTranslatef(0.0f, -0.075f, 0.0f);

    glScalef(2.85f, 1.0f, 2.90f);

    customShapes::drawCurvedPage();

    glPopMatrix();

    // Book pages.
    glPushMatrix();

    drawing::setColor(colors::Paper);

    glTranslatef(0.0f, -0.03f, 0.0f);

    glScalef(2.65f, 1.0f, 2.65f);

    customShapes::drawCurvedPage();

    // Decorative writing on the curved surface.
    customShapes::drawPageLines();

    glPopMatrix();

    glPopMatrix();
}

// Draw the complete book sculpture.
void drawOpenBook() {
    glPushMatrix();

    glTranslatef(BookPosition.x, BookPosition.y, BookPosition.z);

    // Tilt the pages toward the street.
    glRotatef(BookTilt, 1.0f, 0.0f, 0.0f);

    drawBookHalf(false);
    drawBookHalf(true);

    // Central book spine.
    drawLocalBox({0.0f, 0.02f, 0.0f}, {0.18f, 0.18f, 2.90f}, colors::DarkWood);

    glPopMatrix();
}

// Draw a bench facing the center of the plaza.
void drawBench(float x, float z) {
    glPushMatrix();

    glTranslatef(x, PlazaSurface, z);

    // Reverse the backrest for the opposite bench.
    const float side = x > 0.0f ? 1.0f : -1.0f;

    // Wooden seat.
    drawLocalBox({0.0f, 0.48f, 0.0f}, {0.65f, 0.10f, 2.40f}, colors::LightWood);

    // Two supporting legs.
    for (float legZ : {-0.85f, 0.85f}) {
        drawLocalBox({0.0f, 0.215f, legZ}, {0.45f, 0.43f, 0.15f}, colors::Metal);
    }

    // Backrest supports.
    for (float supportZ : {-0.85f, 0.85f}) {
        drawLocalBox({side * 0.28f, 0.72f, supportZ}, {0.08f, 0.50f, 0.08f}, colors::Metal);
    }

    // Wooden backrest.
    drawLocalBox({side * 0.30f, 0.85f, 0.0f}, {0.08f, 0.28f, 2.40f}, colors::DarkWood);

    glPopMatrix();
}

// Draw a raised decorative planter.
void drawPlanter(float x, float z) {
    glPushMatrix();

    glTranslatef(x, PlazaSurface, z);

    // Planter base.
    drawLocalBox({0.0f, 0.22f, 0.0f}, {1.80f, 0.44f, 1.80f}, PedestalColor);

    // Soil surface.
    drawLocalBox({0.0f, 0.455f, 0.0f}, {1.60f, 0.03f, 1.60f}, SoilColor);

    // Decorative shrub.
    glPushMatrix();

    drawing::setColor(LeafColor);

    glTranslatef(0.0f, 0.75f, 0.0f);

    glScalef(1.0f, 0.75f, 1.0f);

    citylab::shapes::sphere(0.70f, 12, 8);

    glPopMatrix();

    glPopMatrix();
}

// Register an axis-aligned box collider.
void registerBoxCollider(citylab::Context& ctx, const Vec3& origin, const Vec3& position, const Vec3& dimensions) {
    ctx.addCollider({origin.x + position.x - dimensions.x / 2.0f,

                     origin.y + position.y - dimensions.y / 2.0f,

                     origin.z + position.z - dimensions.z / 2.0f},
                    {origin.x + position.x + dimensions.x / 2.0f,

                     origin.y + position.y + dimensions.y / 2.0f,

                     origin.z + position.z + dimensions.z / 2.0f});
}

}  // namespace

void drawLandmark(const BuildingPlacement& placement) {
    glPushMatrix();

    // Landmark coordinate system.
    glTranslatef(placement.position.x, placement.position.y, placement.position.z);

    // Lower circular platform.
    drawRoundPlatform(LowerRadius, PlazaSurface, LowerPlatformTop, colors::Concrete);

    // Upper circular platform.
    drawRoundPlatform(UpperRadius, LowerPlatformTop, UpperPlatformTop, PlatformColor);

    // Main pedestal.
    drawLocalBox(PedestalPosition, PedestalDimensions, PedestalColor);

    // Book support.
    drawLocalBox(SupportPosition, SupportDimensions, colors::Metal);

    // Open-book sculpture.
    drawOpenBook();

    // Symmetrical benches.
    drawBench(-DecorationX, BenchZ);

    drawBench(DecorationX, BenchZ);

    // Symmetrical planters.
    drawPlanter(-DecorationX, PlanterZ);

    drawPlanter(DecorationX, PlanterZ);

    glPopMatrix();
}

void registerLandmarkColliders(citylab::Context& ctx, const BuildingPlacement& placement) {
    const auto& origin = placement.position;

    // Lower platform collider.
    registerBoxCollider(ctx, origin, {0.0f, (PlazaSurface + LowerPlatformTop) / 2.0f, 0.0f},
                        {LowerRadius * 2.0f, LowerPlatformTop - PlazaSurface, LowerRadius * 2.0f});

    // Upper platform collider.
    registerBoxCollider(ctx, origin, {0.0f, (LowerPlatformTop + UpperPlatformTop) / 2.0f, 0.0f},
                        {UpperRadius * 2.0f, UpperPlatformTop - LowerPlatformTop, UpperRadius * 2.0f});

    // Main pedestal collider.
    registerBoxCollider(ctx, origin, PedestalPosition, PedestalDimensions);

    // Book support collider.
    registerBoxCollider(ctx, origin, SupportPosition, SupportDimensions);

    // Plaza decoration colliders.
    for (float side : {-1.0f, 1.0f}) {
        // Bench.
        registerBoxCollider(ctx, origin, {side * DecorationX, PlazaSurface + 0.50f, BenchZ}, {0.72f, 1.0f, 2.40f});

        // Planter.
        registerBoxCollider(ctx, origin, {side * DecorationX, PlazaSurface + 0.65f, PlanterZ}, {1.80f, 1.30f, 1.80f});
    }
}

}  // namespace team03
