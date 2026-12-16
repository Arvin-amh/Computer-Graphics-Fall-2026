#include "ReadingPavilion.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

#include <array>
#include <cmath>

namespace team03 {

namespace {

// ============================================================
// Constants and materials
// ============================================================

constexpr float Pi = 3.14159265f;

constexpr float FloorSurface = 0.15f;
constexpr float FurnitureY = FloorSurface + 0.002f;

constexpr float TableRadius = 0.85f;
constexpr float TableHeight = 0.76f;
constexpr int CylinderSegments = 16;

constexpr float ChairDistance = 1.35f;

constexpr Color Timber{0.56f, 0.39f, 0.24f};
constexpr Color LightTimber{0.75f, 0.58f, 0.39f};
constexpr Color FloorTimber{0.68f, 0.52f, 0.35f};
constexpr Color FloorJoint{0.48f, 0.35f, 0.23f};
constexpr Color DarkTimber{0.32f, 0.23f, 0.16f};

constexpr Color SageGreen{0.42f, 0.55f, 0.43f};
constexpr Color DarkGreen{0.19f, 0.33f, 0.28f};
constexpr Color LeafGreen{0.30f, 0.48f, 0.24f};
constexpr Color LightLeaf{0.43f, 0.60f, 0.30f};

constexpr Color Cream{0.96f, 0.93f, 0.85f};
constexpr Color Stone{0.68f, 0.66f, 0.60f};

// ============================================================
// Shared local positions
// ============================================================

constexpr std::array<Vec3, 4> TablePositions{
    {{-4.5f, FurnitureY, -3.7f}, {4.5f, FurnitureY, -3.7f}, {-4.5f, FurnitureY, 3.7f}, {4.5f, FurnitureY, 3.7f}}};

constexpr std::array<Vec3, 4> PlanterPositions{{{-10.8f, FurnitureY, -10.6f},
                                                {10.8f, FurnitureY, -10.6f},
                                                {-10.8f, FurnitureY, 10.6f},
                                                {10.8f, FurnitureY, 10.6f}}};

constexpr std::array<Vec3, 4> BenchPositions{
    {{-9.0f, FurnitureY, -8.0f}, {9.0f, FurnitureY, -8.0f}, {-9.0f, FurnitureY, 8.0f}, {9.0f, FurnitureY, 8.0f}}};

// ============================================================
// Drawing helpers
// ============================================================

void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform{};

    transform.position = position;
    transform.scale = dimensions;

    drawing::drawBox(transform, color);
}

FurnitureInstance makeFurniture(FurnitureKind kind, const Vec3& position, const Vec3& dimensions, float rotation,
                                const Color& primary, const Color& secondary) {
    FurnitureInstance item{};

    item.kind = kind;
    item.transform.position = position;
    item.transform.scale = dimensions;

    item.rotationY = rotation;
    item.primaryColor = primary;
    item.secondaryColor = secondary;
    item.collidable = true;

    return item;
}

// ============================================================
// Pavilion architecture
// ============================================================

void addFloor(SecondaryBuildingModel& model, float halfWidth, float halfDepth) {
    using buildingParts::addBlock;

    // Stone foundation.
    addBlock(model, -halfWidth, halfWidth, 0.0f, 0.08f, -halfDepth, halfDepth, Stone);

    // Wooden floor.
    addBlock(model, -halfWidth, halfWidth, 0.08f, FloorSurface, -halfDepth, halfDepth, FloorTimber);
}

void addColumns(SecondaryBuildingModel& model, float halfWidth, float halfDepth, float beamBottom) {
    using buildingParts::addBlock;

    const float columnX = halfWidth - 1.40f;
    const float columnZ = halfDepth - 1.40f;

    for (float side : {-1.0f, 1.0f}) {
        for (float z : {-columnZ, 0.0f, columnZ}) {
            const float x = side * columnX;

            // Stone column foundation.
            addBlock(model, x - 0.36f, x + 0.36f, FloorSurface, 0.43f, z - 0.36f, z + 0.36f, Stone);

            // Main timber column.
            addBlock(model, x - 0.23f, x + 0.23f, 0.43f, beamBottom, z - 0.23f, z + 0.23f, Timber);

            // Decorative upper collar.
            addBlock(model, x - 0.27f, x + 0.27f, beamBottom - 0.18f, beamBottom, z - 0.27f, z + 0.27f, DarkTimber,
                     false);
        }
    }
}

void addPergolaRoof(SecondaryBuildingModel& model, float halfWidth, float halfDepth, float height) {
    using buildingParts::addBlock;

    const float beamBottom = height - 0.95f;
    const float beamTop = height - 0.60f;

    const float slatBottom = beamTop;
    const float slatTop = height - 0.32f;

    const float columnX = halfWidth - 1.40f;
    const float columnZ = halfDepth - 1.40f;

    // Long side beams.
    for (float side : {-1.0f, 1.0f}) {
        const float x = side * columnX;

        addBlock(model, x - 0.30f, x + 0.30f, beamBottom, beamTop, -halfDepth, halfDepth, DarkTimber);
    }

    // Three transverse beams.
    for (float z : {-columnZ, 0.0f, columnZ}) {
        addBlock(model, -halfWidth, halfWidth, beamBottom, beamTop, z - 0.30f, z + 0.30f, Timber);
    }

    // Repeated timber roof slats.
    constexpr int SlatCount = 22;

    const float spacing = 2.0f * halfWidth / SlatCount;

    for (int i = 0; i < SlatCount; ++i) {
        const float x = -halfWidth + (i + 0.5f) * spacing;

        addBlock(model, x - 0.15f, x + 0.15f, slatBottom, slatTop, -halfDepth, halfDepth, LightTimber, false);
    }

    // Solid shade panels above the reading areas.
    // The central strip remains visually open.
    for (float side : {-1.0f, 1.0f}) {
        const float centerX = side * halfWidth * 0.55f;

        const float panelHalfWidth = halfWidth * 0.36f;

        addBlock(model, centerX - panelHalfWidth, centerX + panelHalfWidth, slatTop, height - 0.12f, -halfDepth + 0.55f,
                 halfDepth - 0.55f, SageGreen, false);
    }

    // Front and rear roof fascia.
    for (float side : {-1.0f, 1.0f}) {
        const float z = side * (halfDepth - 0.10f);

        addBlock(model, -halfWidth, halfWidth, slatTop, height, z - 0.10f, z + 0.10f, Timber, false);
    }
}

void addTimberScreens(SecondaryBuildingModel& model, float halfWidth) {
    using buildingParts::addBlock;

    const float screenX = halfWidth - 1.40f;

    constexpr float ScreenHeight = 2.35f;
    constexpr float ScreenLength = 3.40f;
    constexpr int SlatCount = 7;

    for (float side : {-1.0f, 1.0f}) {
        for (float centerZ : {-5.5f, 5.5f}) {
            const float x = side * screenX;

            const float minZ = centerZ - ScreenLength / 2.0f;

            const float maxZ = centerZ + ScreenLength / 2.0f;

            // Lower timber rail.
            addBlock(model, x - 0.13f, x + 0.13f, FloorSurface, 0.30f, minZ, maxZ, DarkTimber);

            // Upper timber rail.
            addBlock(model, x - 0.13f, x + 0.13f, ScreenHeight - 0.12f, ScreenHeight, minZ, maxZ, DarkTimber);

            const float spacing = ScreenLength / SlatCount;

            // Vertical screen slats.
            for (int i = 0; i < SlatCount; ++i) {
                const float z = minZ + (i + 0.5f) * spacing;

                addBlock(model, x - 0.07f, x + 0.07f, 0.30f, ScreenHeight - 0.12f, z - 0.09f, z + 0.09f, LightTimber);
            }
        }
    }
}

// ============================================================
// Floor detailing
// ============================================================

void drawFloorJoints(float halfWidth, float halfDepth) {
    constexpr float Spacing = 0.70f;
    constexpr float JointWidth = 0.018f;

    constexpr float Y = FloorSurface + 0.001f;

    drawing::setColor(FloorJoint);

    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_QUADS);

    for (float x = -halfWidth + Spacing; x < halfWidth - 0.20f; x += Spacing) {
        glVertex3f(x - JointWidth / 2.0f, Y, halfDepth - 0.15f);

        glVertex3f(x + JointWidth / 2.0f, Y, halfDepth - 0.15f);

        glVertex3f(x + JointWidth / 2.0f, Y, -halfDepth + 0.15f);

        glVertex3f(x - JointWidth / 2.0f, Y, -halfDepth + 0.15f);
    }

    glEnd();
}

// ============================================================
// Geometric signage
// ============================================================

using Glyph = std::array<unsigned char, 7>;

Glyph getGlyph(char ch) {
    switch (ch) {
        case 'R': return {30, 17, 17, 30, 20, 18, 17};

        case 'E': return {31, 16, 16, 30, 16, 16, 31};

        case 'A': return {14, 17, 17, 31, 17, 17, 17};

        case 'D': return {30, 17, 17, 17, 17, 17, 30};

        case 'I': return {31, 4, 4, 4, 4, 4, 31};

        case 'N': return {17, 25, 21, 19, 17, 17, 17};

        case 'G': return {14, 17, 16, 23, 17, 17, 15};

        case 'P': return {30, 17, 17, 30, 16, 16, 16};

        case 'V': return {17, 17, 17, 17, 17, 10, 4};

        case 'L': return {16, 16, 16, 16, 16, 16, 31};

        case 'O': return {14, 17, 17, 17, 17, 17, 14};

        default: return {};
    }
}

void drawPavilionSign(float halfDepth, float height) {
    constexpr char Text[] = "READING PAVILION";

    constexpr int Count = sizeof(Text) - 1;
    constexpr float Cell = 0.12f;
    constexpr float Pixel = Cell * 0.94f;

    constexpr float TextWidth = (Count * 6.0f - 1.0f) * Cell;

    const float y = height - 1.15f;

    // Attach the sign to the front roof beam.
    const float z = halfDepth - 1.02f;

    // Main sign board.
    drawLocalBox({0.0f, y, z}, {12.60f, 1.10f, 0.16f}, DarkGreen);

    // Timber borders.
    for (float side : {-1.0f, 1.0f}) {
        drawLocalBox({0.0f, y + side * 0.51f, z + 0.09f}, {12.60f, 0.08f, 0.04f}, LightTimber);
    }

    const float startX = -TextWidth / 2.0f;
    const float startY = y + 3.5f * Cell;

    drawing::setColor(Cream);

    glNormal3f(0.0f, 0.0f, 1.0f);

    glBegin(GL_QUADS);

    for (int i = 0; i < Count; ++i) {
        const Glyph glyph = getGlyph(Text[i]);

        for (int row = 0; row < 7; ++row) {
            for (int col = 0; col < 5; ++col) {
                if (!(glyph[row] & (1 << (4 - col)))) {
                    continue;
                }

                const float px = startX + i * 6.0f * Cell + col * Cell;

                const float py = startY - row * Cell;

                const float frontZ = z + 0.09f;

                glVertex3f(px, py - Pixel, frontZ);

                glVertex3f(px + Pixel, py - Pixel, frontZ);

                glVertex3f(px + Pixel, py, frontZ);

                glVertex3f(px, py, frontZ);
            }
        }
    }

    glEnd();
}

// ============================================================
// True circular table geometry
// ============================================================

void drawCylinder(float radius, float bottomY, float height, const Color& color) {
    const float topY = bottomY + height;

    drawing::setColor(color);

    // Cylindrical side.
    glBegin(GL_QUADS);

    for (int i = 0; i < CylinderSegments; ++i) {
        const float a = 2.0f * Pi * i / CylinderSegments;

        const float b = 2.0f * Pi * (i + 1) / CylinderSegments;

        const float ax = std::cos(a);
        const float az = -std::sin(a);

        const float bx = std::cos(b);
        const float bz = -std::sin(b);

        glNormal3f(ax, 0.0f, az);
        glVertex3f(radius * ax, bottomY, radius * az);

        glNormal3f(bx, 0.0f, bz);
        glVertex3f(radius * bx, bottomY, radius * bz);

        glVertex3f(radius * bx, topY, radius * bz);

        glNormal3f(ax, 0.0f, az);
        glVertex3f(radius * ax, topY, radius * az);
    }

    glEnd();

    // Top surface.
    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, topY, 0.0f);

    for (int i = 0; i <= CylinderSegments; ++i) {
        const float angle = 2.0f * Pi * i / CylinderSegments;

        glVertex3f(radius * std::cos(angle), topY, -radius * std::sin(angle));
    }

    glEnd();

    // Bottom surface.
    glNormal3f(0.0f, -1.0f, 0.0f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, bottomY, 0.0f);

    for (int i = CylinderSegments; i >= 0; --i) {
        const float angle = 2.0f * Pi * i / CylinderSegments;

        glVertex3f(radius * std::cos(angle), bottomY, -radius * std::sin(angle));
    }

    glEnd();
}

void drawClosedBook(const Vec3& position, float rotation, const Color& coverColor) {
    glPushMatrix();

    glTranslatef(position.x, position.y, position.z);

    glRotatef(rotation, 0.0f, 1.0f, 0.0f);

    // Lower cover.
    drawLocalBox({0.0f, 0.004f, 0.0f}, {0.19f, 0.008f, 0.25f}, coverColor);

    // Paper pages.
    drawLocalBox({0.0f, 0.023f, 0.0f}, {0.18f, 0.030f, 0.24f}, Cream);

    // Upper cover.
    drawLocalBox({0.0f, 0.042f, 0.0f}, {0.19f, 0.008f, 0.25f}, coverColor);

    // Book spine.
    drawLocalBox({-0.090f, 0.023f, 0.0f}, {0.010f, 0.046f, 0.25f}, coverColor);

    glPopMatrix();
}

void drawRoundTable(const Vec3& position, int index) {
    glPushMatrix();

    glTranslatef(position.x, position.y, position.z);

    // Circular base.
    drawCylinder(0.36f, 0.0f, 0.07f, DarkTimber);

    // Central pedestal.
    drawCylinder(0.10f, 0.07f, 0.61f, colors::Metal);

    // Circular tabletop.
    drawCylinder(TableRadius, TableHeight - 0.08f, 0.08f, LightTimber);

    constexpr Color BookColors[] = {
        {0.35f, 0.49f, 0.66f}, {0.66f, 0.32f, 0.28f}, {0.34f, 0.50f, 0.36f}, {0.72f, 0.56f, 0.28f}};

    // Realistically scaled books on the table.
    drawClosedBook({-0.27f, TableHeight, 0.20f}, 18.0f, BookColors[index % 4]);

    drawClosedBook({0.26f, TableHeight, -0.18f}, -25.0f, BookColors[(index + 1) % 4]);

    glPopMatrix();
}

// ============================================================
// Chairs and benches
// ============================================================

void addPavilionFurniture(SecondaryBuildingModel& model) {
    for (const auto& table : TablePositions) {
        // Two chairs along Z.
        for (float side : {-1.0f, 1.0f}) {
            model.furniture.push_back(
                makeFurniture(FurnitureKind::Chair, {table.x, FurnitureY, table.z + side * ChairDistance},
                              {0.58f, 0.90f, 0.58f}, side > 0.0f ? 180.0f : 0.0f, SageGreen, DarkTimber));
        }

        // Two chairs along X.
        for (float side : {-1.0f, 1.0f}) {
            model.furniture.push_back(
                makeFurniture(FurnitureKind::Chair, {table.x + side * ChairDistance, FurnitureY, table.z},
                              {0.58f, 0.90f, 0.58f}, side > 0.0f ? -90.0f : 90.0f, SageGreen, DarkTimber));
        }
    }

    // Comfortable perimeter benches.
    for (const auto& position : BenchPositions) {
        model.furniture.push_back(makeFurniture(FurnitureKind::ReadingBench, position, {3.20f, 0.91f, 0.85f},
                                                position.x < 0.0f ? 90.0f : -90.0f, LightTimber, DarkTimber));
    }
}

// ============================================================
// Decorative plants
// ============================================================

void addPlanterBoxes(SecondaryBuildingModel& model) {
    using buildingParts::addBlock;

    for (const auto& position : PlanterPositions) {
        const float x = position.x;
        const float y = position.y;
        const float z = position.z;

        // Main wooden planter.
        addBlock(model, x - 0.52f, x + 0.52f, y, y + 0.48f, z - 0.52f, z + 0.52f, Timber);

        // Dark soil surface.
        addBlock(model, x - 0.45f, x + 0.45f, y + 0.48f, y + 0.50f, z - 0.45f, z + 0.45f, DarkTimber, false);

        // Planter rim.
        for (float side : {-1.0f, 1.0f}) {
            const float rimX = x + side * 0.49f;

            addBlock(model, rimX - 0.045f, rimX + 0.045f, y + 0.48f, y + 0.56f, z - 0.535f, z + 0.535f, LightTimber,
                     false);

            const float rimZ = z + side * 0.49f;

            addBlock(model, x - 0.445f, x + 0.445f, y + 0.48f, y + 0.56f, rimZ - 0.045f, rimZ + 0.045f, LightTimber,
                     false);
        }
    }
}

// Draw a low-poly leaf with eight triangular faces.
void drawLeaf(float rotationY, float tilt, const Color& color) {
    glPushMatrix();

    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);

    glRotatef(tilt, 0.0f, 0.0f, 1.0f);

    constexpr Vec3 Top{0.0f, 0.85f, 0.0f};

    constexpr Vec3 Bottom{0.0f, 0.0f, 0.0f};

    constexpr Vec3 Ring[] = {{0.17f, 0.44f, 0.0f}, {0.0f, 0.44f, -0.07f}, {-0.17f, 0.44f, 0.0f}, {0.0f, 0.44f, 0.07f}};

    drawing::setColor(color);

    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_TRIANGLES);

    for (int i = 0; i < 4; ++i) {
        const auto& a = Ring[i];
        const auto& b = Ring[(i + 1) % 4];

        // Upper face.
        glVertex3f(Top.x, Top.y, Top.z);
        glVertex3f(a.x, a.y, a.z);
        glVertex3f(b.x, b.y, b.z);

        // Lower face.
        glVertex3f(Bottom.x, Bottom.y, Bottom.z);
        glVertex3f(b.x, b.y, b.z);
        glVertex3f(a.x, a.y, a.z);
    }

    glEnd();

    glPopMatrix();
}

void drawPlant(const Vec3& position) {
    glPushMatrix();

    glTranslatef(position.x, position.y + 0.50f, position.z);

    constexpr int LeafCount = 5;

    for (int i = 0; i < LeafCount; ++i) {
        drawLeaf(i * 360.0f / LeafCount, 35.0f + (i % 2) * 12.0f, i % 2 == 0 ? LeafGreen : LightLeaf);
    }

    // Central upright leaf.
    drawLeaf(45.0f, 8.0f, LeafGreen);

    glPopMatrix();
}

}  // namespace

// ============================================================
// Create pavilion model
// ============================================================

SecondaryBuildingModel createReadingPavilion(const BuildingPlacement& placement) {
    SecondaryBuildingModel model{};

    model.placement = placement;

    const float halfWidth = placement.dimensions.x / 2.0f;

    const float halfDepth = placement.dimensions.z / 2.0f;

    const float height = placement.dimensions.y;

    addFloor(model, halfWidth, halfDepth);

    addColumns(model, halfWidth, halfDepth, height - 0.95f);

    addPergolaRoof(model, halfWidth, halfDepth, height);

    addTimberScreens(model, halfWidth);

    addPlanterBoxes(model);

    addPavilionFurniture(model);

    return model;
}

// ============================================================
// Draw complete pavilion
// ============================================================

void drawReadingPavilion(const SecondaryBuildingModel& model) {
    // Draw the architecture and standard furniture.
    buildingParts::draw(model);

    const auto& placement = model.placement;

    glPushMatrix();

    glTranslatef(placement.position.x, placement.position.y, placement.position.z);

    drawFloorJoints(placement.dimensions.x / 2.0f, placement.dimensions.z / 2.0f);

    drawPavilionSign(placement.dimensions.z / 2.0f, placement.dimensions.y);

    for (int i = 0; i < static_cast<int>(TablePositions.size()); ++i) {
        drawRoundTable(TablePositions[i], i);
    }

    for (const auto& position : PlanterPositions) {
        drawPlant(position);
    }

    glPopMatrix();
}

// ============================================================
// Register pavilion colliders
// ============================================================

void registerReadingPavilionColliders(citylab::Context& ctx, const SecondaryBuildingModel& model) {
    // Architecture, chairs, benches and planters.
    buildingParts::registerColliders(ctx, model);

    const auto& origin = model.placement.position;

    // Bounding boxes for the circular tables.
    for (const auto& table : TablePositions) {
        ctx.addCollider(
            {origin.x + table.x - TableRadius, origin.y + table.y, origin.z + table.z - TableRadius},
            {origin.x + table.x + TableRadius, origin.y + table.y + TableHeight, origin.z + table.z + TableRadius});
    }
}

}  // namespace team03
