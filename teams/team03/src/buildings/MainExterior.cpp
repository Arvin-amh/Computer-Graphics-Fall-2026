#include "MainExterior.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

#include <array>

namespace team03 {

namespace {

constexpr Color Timber{0.64f, 0.45f, 0.28f};

constexpr Color LightTimber{0.76f, 0.59f, 0.38f};

constexpr Color DarkMetal{0.23f, 0.30f, 0.33f};

constexpr Color DarkTeal{0.17f, 0.28f, 0.30f};

constexpr Color Stone{0.76f, 0.74f, 0.69f};

constexpr Color Cream{0.97f, 0.94f, 0.85f};

constexpr float EntranceColumnX = 2.70f;
constexpr float EntranceColumnZ = 1.25f;

constexpr float EntranceGroundY = 0.025f;
constexpr float EntranceTopY = 3.35f;

constexpr float WallThickness = 0.40f;
constexpr float HalfDoorWidth = 2.0f;

// ============================================================
// Common drawing helper
// ============================================================

void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform{};

    transform.position = position;
    transform.scale = dimensions;

    drawing::drawBox(transform, color);
}

// ============================================================
// Geometric signage
// ============================================================

using Glyph = std::array<unsigned char, 7>;

Glyph getGlyph(char ch) {
    switch (ch) {
        case 'P': return {30, 17, 17, 30, 16, 16, 16};

        case 'U': return {17, 17, 17, 17, 17, 17, 14};

        case 'B': return {30, 17, 17, 30, 17, 17, 30};

        case 'L': return {16, 16, 16, 16, 16, 16, 31};

        case 'I': return {31, 4, 4, 4, 4, 4, 31};

        case 'C': return {15, 16, 16, 16, 16, 16, 15};

        case 'R': return {30, 17, 17, 30, 20, 18, 17};

        case 'A': return {14, 17, 17, 31, 17, 17, 17};

        case 'Y': return {17, 17, 10, 4, 4, 4, 4};

        default: return {};
    }
}

void drawMainSign(float frontZ, float height) {
    constexpr char Text[] = "PUBLIC LIBRARY";

    constexpr int Count = sizeof(Text) - 1;

    constexpr float Cell = 0.115f;
    constexpr float Pixel = Cell * 0.95f;

    constexpr float TextWidth = (Count * 6.0f - 1.0f) * Cell;

    const float y = height - 0.40f;
    const float z = frontZ + 0.24f;

    // Main sign background.
    drawLocalBox({0.0f, y, z}, {11.50f, 0.96f, 0.18f}, DarkTeal);

    // Upper and lower timber borders.
    for (float side : {-1.0f, 1.0f}) {
        drawLocalBox({0.0f, y + side * 0.45f, z + 0.10f}, {11.50f, 0.06f, 0.04f}, LightTimber);
    }

    // Two mounting supports.
    for (float side : {-1.0f, 1.0f}) {
        drawLocalBox({side * 4.50f, y, frontZ + 0.075f}, {0.25f, 0.65f, 0.15f}, DarkMetal);
    }

    const float startX = -TextWidth / 2.0f;

    const float startY = y + 3.5f * Cell;

    const float textZ = z + 0.105f;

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

                glVertex3f(px, py - Pixel, textZ);

                glVertex3f(px + Pixel, py - Pixel, textZ);

                glVertex3f(px + Pixel, py, textZ);

                glVertex3f(px, py, textZ);
            }
        }
    }

    glEnd();
}

// ============================================================
// Entrance architecture
// ============================================================

void drawEntrance(float frontZ) {
    const float columnZ = frontZ + EntranceColumnZ;

    for (float side : {-1.0f, 1.0f}) {
        const float x = side * EntranceColumnX;

        // Stone column base.
        drawLocalBox({x, EntranceGroundY + 0.09f, columnZ}, {0.64f, 0.18f, 0.64f}, Stone);

        // Timber column.
        const float bottom = EntranceGroundY + 0.18f;

        const float height = EntranceTopY - bottom;

        drawLocalBox({x, bottom + height / 2.0f, columnZ}, {0.44f, height, 0.44f}, Timber);

        // Upper metal collar.
        drawLocalBox({x, EntranceTopY - 0.08f, columnZ}, {0.50f, 0.16f, 0.50f}, DarkMetal);
    }

    // Decorative front fascia of the existing canopy.
    drawLocalBox({0.0f, 3.50f, frontZ + 1.64f}, {6.10f, 0.30f, 0.12f}, Timber);

    // Thin metal band.
    drawLocalBox({0.0f, 3.65f, frontZ + 1.67f}, {6.20f, 0.07f, 0.13f}, DarkMetal);

    // Decorative underside strips.
    for (float x : {-2.1f, 0.0f, 2.1f}) {
        drawLocalBox({x, 3.33f, frontZ + 0.90f}, {0.12f, 0.04f, 1.20f}, LightTimber);
    }
}

// ============================================================
// Horizontal facade bands
// ============================================================

void drawFacadeBands(float halfWidth, float halfDepth, float height) {
    const float floorHeight = (height - 1.0f) / 2.0f;

    const float bandLevels[] = {floorHeight, height - 0.76f};

    for (float y : bandLevels) {
        // Front and rear bands.
        for (float side : {-1.0f, 1.0f}) {
            drawLocalBox({0.0f, y, side * (halfDepth + 0.08f)}, {halfWidth * 2.0f, 0.20f, 0.16f}, DarkMetal);
        }

        // Side wall bands.
        for (float side : {-1.0f, 1.0f}) {
            drawLocalBox({side * (halfWidth + 0.08f), y, 0.0f}, {0.16f, 0.20f, halfDepth * 2.0f}, DarkMetal);
        }
    }
}

// ============================================================
// Front timber fins
// ============================================================

void drawFrontFins(float halfWidth, float halfDepth, float height) {
    constexpr int WindowBays = 3;

    const float bayWidth = (halfWidth - WallThickness - HalfDoorWidth) / WindowBays;

    const float finBottom = 0.28f;
    const float finTop = height - 1.05f;

    const float finHeight = finTop - finBottom;

    for (float side : {-1.0f, 1.0f}) {
        for (int i = 1; i <= WindowBays; ++i) {
            const float x = side * (HalfDoorWidth + i * bayWidth);

            // Align fins with existing window frames.
            drawLocalBox({x, finBottom + finHeight / 2.0f, halfDepth + 0.11f}, {0.24f, finHeight, 0.22f}, Timber);

            // Lighter decorative front surface.
            drawLocalBox({x, finBottom + finHeight / 2.0f, halfDepth + 0.23f}, {0.15f, finHeight, 0.04f}, LightTimber);
        }
    }
}

// ============================================================
// Window ledges
// ============================================================

void drawWindowLedges(float halfWidth, float halfDepth, float height) {
    constexpr int WindowBays = 3;

    const float floorHeight = (height - 1.0f) / 2.0f;

    const float bayWidth = (halfWidth - WallThickness - HalfDoorWidth) / WindowBays;

    for (int floor = 0; floor < 2; ++floor) {
        for (float side : {-1.0f, 1.0f}) {
            for (int i = 0; i < WindowBays; ++i) {
                const float x = side * (HalfDoorWidth + (i + 0.5f) * bayWidth);

                // Below the existing glass panels.
                drawLocalBox({x, floor * floorHeight + 0.88f, halfDepth + 0.10f}, {bayWidth - 0.62f, 0.12f, 0.20f},
                             DarkMetal);
            }
        }
    }
}

// ============================================================
// Side and rear wall treatments
// ============================================================

void drawSideWallDetails(float halfWidth, float halfDepth, float height) {
    const float floorHeight = (height - 1.0f) / 2.0f;

    constexpr int GroupCount = 4;
    constexpr int SlatsPerGroup = 5;

    const float spacing = 2.0f * halfDepth / GroupCount;

    for (float side : {-1.0f, 1.0f}) {
        for (int group = 0; group < GroupCount; ++group) {
            const float centerZ = -halfDepth + (group + 0.5f) * spacing;

            for (int floor = 0; floor < 2; ++floor) {
                const float y = floor * floorHeight + floorHeight / 2.0f;

                // Stone architectural panel.
                drawLocalBox({side * (halfWidth + 0.04f), y, centerZ}, {0.08f, 3.30f, 2.70f}, Stone);

                // Vertical decorative timber slats.
                for (int i = 0; i < SlatsPerGroup; ++i) {
                    const float z = centerZ + (i - 2) * 0.48f;

                    drawLocalBox({side * (halfWidth + 0.13f), y, z}, {0.10f, 3.10f, 0.22f},
                                 i % 2 == 0 ? Timber : LightTimber);
                }
            }
        }
    }
}

void drawRearWallDetails(float halfWidth, float halfDepth, float height) {
    const float finHeight = height - 1.50f;

    for (int i = -3; i <= 3; ++i) {
        const float x = halfWidth * i / 4.0f;

        drawLocalBox({x, 0.30f + finHeight / 2.0f, -halfDepth - 0.10f}, {0.30f, finHeight, 0.20f}, Timber);
    }
}

}  // namespace

// ============================================================
// Complete exterior
// ============================================================

void drawMainExterior(const BuildingPlacement& placement) {
    const float halfWidth = placement.dimensions.x / 2.0f;

    const float halfDepth = placement.dimensions.z / 2.0f;

    const float height = placement.dimensions.y;

    glPushMatrix();

    glTranslatef(placement.position.x, placement.position.y, placement.position.z);

    drawMainSign(halfDepth, height);

    drawEntrance(halfDepth);

    drawFacadeBands(halfWidth, halfDepth, height);

    drawFrontFins(halfWidth, halfDepth, height);

    drawWindowLedges(halfWidth, halfDepth, height);

    drawSideWallDetails(halfWidth, halfDepth, height);

    drawRearWallDetails(halfWidth, halfDepth, height);

    glPopMatrix();
}

// ============================================================
// Entrance collision
// ============================================================

void registerMainExteriorColliders(citylab::Context& ctx, const BuildingPlacement& placement) {
    constexpr float HalfFootprint = 0.32f;

    const float frontZ = placement.position.z + placement.dimensions.z / 2.0f;

    const float z = frontZ + EntranceColumnZ;

    for (float side : {-1.0f, 1.0f}) {
        const float x = placement.position.x + side * EntranceColumnX;

        ctx.addCollider({x - HalfFootprint, placement.position.y + EntranceGroundY, z - HalfFootprint},
                        {x + HalfFootprint, placement.position.y + EntranceTopY, z + HalfFootprint});
    }
}

}  // namespace team03
