#include "ChildrenExterior.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

#include <array>

namespace team03 {

namespace {

constexpr Color Yellow{0.95f, 0.74f, 0.30f};
constexpr Color Blue{0.40f, 0.65f, 0.82f};
constexpr Color Coral{0.90f, 0.43f, 0.36f};
constexpr Color Green{0.48f, 0.72f, 0.48f};
constexpr Color Purple{0.65f, 0.48f, 0.76f};

constexpr Color DarkTeal{0.19f, 0.34f, 0.32f};
constexpr Color Cream{0.98f, 0.94f, 0.84f};
constexpr Color PencilWood{0.82f, 0.65f, 0.43f};

constexpr Color AccentColors[] = {Yellow, Blue, Coral, Green, Purple};

constexpr float PencilOffsetX = 2.75f;
constexpr float PencilOffsetZ = 0.80f;
constexpr float PencilGround = 0.025f;
constexpr float PencilHeight = 2.90f;

// ============================================================
// Common helpers
// ============================================================

void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform{};

    transform.position = position;
    transform.scale = dimensions;

    drawing::drawBox(transform, color);
}

void drawFrontQuad(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d, const Color& color) {
    drawing::setColor(color);

    glNormal3f(0.0f, 0.0f, 1.0f);

    glBegin(GL_QUADS);

    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glVertex3f(c.x, c.y, c.z);
    glVertex3f(d.x, d.y, d.z);

    glEnd();
}

// ============================================================
// Geometric lettering
// ============================================================

// Each character is represented by a 5x7 bit mask.
using Glyph = std::array<unsigned char, 7>;

Glyph getGlyph(char character) {
    switch (character) {
        case 'K': return {0b10001, 0b10010, 0b10100, 0b11000, 0b10100, 0b10010, 0b10001};

        case 'I': return {0b11111, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b11111};

        case 'D': return {0b11110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b11110};

        case 'S': return {0b01111, 0b10000, 0b10000, 0b01110, 0b00001, 0b00001, 0b11110};

        case 'L': return {0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b11111};

        case 'B': return {0b11110, 0b10001, 0b10001, 0b11110, 0b10001, 0b10001, 0b11110};

        case 'R': return {0b11110, 0b10001, 0b10001, 0b11110, 0b10100, 0b10010, 0b10001};

        case 'A': return {0b01110, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001};

        case 'Y': return {0b10001, 0b10001, 0b01010, 0b00100, 0b00100, 0b00100, 0b00100};

        default: return {};
    }
}

void drawGlyph(char character, float x, float y, float z, float cellSize, const Color& color) {
    const Glyph glyph = getGlyph(character);

    constexpr int Rows = 7;
    constexpr int Columns = 5;

    const float pixelSize = cellSize * 0.94f;

    drawing::setColor(color);

    glNormal3f(0.0f, 0.0f, 1.0f);

    glBegin(GL_QUADS);

    for (int row = 0; row < Rows; ++row) {
        for (int col = 0; col < Columns; ++col) {
            const bool enabled = glyph[row] & (1 << (4 - col));

            if (!enabled) {
                continue;
            }

            const float px = x + col * cellSize;

            const float py = y - row * cellSize;

            glVertex3f(px, py - pixelSize, z);

            glVertex3f(px + pixelSize, py - pixelSize, z);

            glVertex3f(px + pixelSize, py, z);

            glVertex3f(px, py, z);
        }
    }

    glEnd();
}

void drawLibrarySign(float frontZ, float centerY) {
    constexpr char Text[] = "KIDS LIBRARY";

    constexpr int CharacterCount = sizeof(Text) - 1;

    constexpr float CellSize = 0.14f;

    constexpr float CharacterAdvance = 6.0f * CellSize;

    constexpr float TextWidth = (CharacterCount * 6.0f - 1.0f) * CellSize;

    // Main sign background.
    drawLocalBox({0.0f, centerY, frontZ + 0.08f}, {11.80f, 1.45f, 0.16f}, DarkTeal);

    // Upper decorative border.
    drawLocalBox({0.0f, centerY + 0.68f, frontZ + 0.18f}, {11.80f, 0.08f, 0.06f}, Yellow);

    // Lower decorative border.
    drawLocalBox({0.0f, centerY - 0.68f, frontZ + 0.18f}, {11.80f, 0.08f, 0.06f}, Blue);

    const float startX = -TextWidth / 2.0f;

    const float startY = centerY + 7.0f * CellSize / 2.0f;

    for (int i = 0; i < CharacterCount; ++i) {
        const float x = startX + i * CharacterAdvance;

        const Color color = i < 4 ? AccentColors[i] : Cream;

        drawGlyph(Text[i], x, startY, frontZ + 0.17f, CellSize, color);
    }
}

// ============================================================
// Open-book facade symbols
// ============================================================

void drawOpenBookSymbol(float x, float y, float frontZ, const Color& coverColor) {
    glPushMatrix();

    glTranslatef(x, y, frontZ);

    // Book-shaped sign backing.
    drawLocalBox({0.0f, 0.0f, 0.06f}, {2.10f, 1.35f, 0.12f}, DarkTeal);

    // Left book cover.
    drawFrontQuad({-0.92f, -0.44f, 0.14f}, {0.00f, -0.58f, 0.14f}, {0.00f, 0.38f, 0.14f}, {-0.92f, 0.52f, 0.14f},
                  coverColor);

    // Right book cover.
    drawFrontQuad({0.00f, -0.58f, 0.14f}, {0.92f, -0.44f, 0.14f}, {0.92f, 0.52f, 0.14f}, {0.00f, 0.38f, 0.14f},
                  coverColor);

    // Left page.
    drawFrontQuad({-0.82f, -0.34f, 0.16f}, {-0.04f, -0.47f, 0.16f}, {-0.04f, 0.32f, 0.16f}, {-0.82f, 0.45f, 0.16f},
                  Cream);

    // Right page.
    drawFrontQuad({0.04f, -0.47f, 0.16f}, {0.82f, -0.34f, 0.16f}, {0.82f, 0.45f, 0.16f}, {0.04f, 0.32f, 0.16f}, Cream);

    // Page lines.
    for (int i = 0; i < 3; ++i) {
        const float lineY = 0.22f - i * 0.19f;

        drawFrontQuad({-0.67f, lineY - 0.04f, 0.18f}, {-0.18f, lineY - 0.12f, 0.18f}, {-0.18f, lineY - 0.08f, 0.18f},
                      {-0.67f, lineY, 0.18f}, DarkTeal);

        drawFrontQuad({0.18f, lineY - 0.12f, 0.18f}, {0.67f, lineY - 0.04f, 0.18f}, {0.67f, lineY, 0.18f},
                      {0.18f, lineY - 0.08f, 0.18f}, DarkTeal);
    }

    glPopMatrix();
}

// ============================================================
// Pencil-shaped entrance columns
// ============================================================

void drawPencilTip() {
    constexpr float BaseY = 2.44f;
    constexpr float LeadY = 2.77f;
    constexpr float TopY = PencilHeight;

    constexpr float BaseRadius = 0.21f;
    constexpr float LeadRadius = 0.06f;

    const Vec3 corners[] = {{-1.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 1.0f}, {1.0f, 0.0f, -1.0f}, {-1.0f, 0.0f, -1.0f}};

    const Vec3 normals[] = {{0.0f, 0.40f, 0.92f}, {0.92f, 0.40f, 0.0f}, {0.0f, 0.40f, -0.92f}, {-0.92f, 0.40f, 0.0f}};

    // Wooden sharpened section.
    drawing::setColor(PencilWood);

    glBegin(GL_QUADS);

    for (int i = 0; i < 4; ++i) {
        const int next = (i + 1) % 4;

        const auto& a = corners[i];
        const auto& b = corners[next];

        const auto& n = normals[i];

        glNormal3f(n.x, n.y, n.z);

        glVertex3f(a.x * BaseRadius, BaseY, a.z * BaseRadius);

        glVertex3f(b.x * BaseRadius, BaseY, b.z * BaseRadius);

        glVertex3f(b.x * LeadRadius, LeadY, b.z * LeadRadius);

        glVertex3f(a.x * LeadRadius, LeadY, a.z * LeadRadius);
    }

    glEnd();

    // Graphite tip.
    drawing::setColor(colors::Metal);

    glBegin(GL_TRIANGLES);

    for (int i = 0; i < 4; ++i) {
        const int next = (i + 1) % 4;

        const auto& a = corners[i];
        const auto& b = corners[next];

        const auto& n = normals[i];

        glNormal3f(n.x, n.y, n.z);

        glVertex3f(a.x * LeadRadius, LeadY, a.z * LeadRadius);

        glVertex3f(b.x * LeadRadius, LeadY, b.z * LeadRadius);

        glVertex3f(0.0f, TopY, 0.0f);
    }

    glEnd();
}

void drawPencilColumn(float x, float frontZ, const Color& color) {
    glPushMatrix();

    glTranslatef(x, PencilGround, frontZ + PencilOffsetZ);

    // Foundation.
    drawLocalBox({0.0f, 0.09f, 0.0f}, {0.60f, 0.18f, 0.60f}, colors::Concrete);

    // Colored pencil body.
    drawLocalBox({0.0f, 1.26f, 0.0f}, {0.42f, 2.16f, 0.42f}, color);

    // Lower decorative band.
    drawLocalBox({0.0f, 0.30f, 0.0f}, {0.46f, 0.14f, 0.46f}, Cream);

    // Upper decorative band.
    drawLocalBox({0.0f, 2.39f, 0.0f}, {0.46f, 0.10f, 0.46f}, DarkTeal);

    drawPencilTip();

    glPopMatrix();
}

// ============================================================
// Colorful roof trim
// ============================================================

void drawRoofTrim(float halfWidth, float halfDepth, float height) {
    constexpr int FrontSections = 14;
    constexpr int SideSections = 10;

    const float trimY = height - 0.29f;

    const float frontStep = 2.0f * halfWidth / FrontSections;

    const float sideStep = 2.0f * halfDepth / SideSections;

    // Front colored panels.
    for (int i = 0; i < FrontSections; ++i) {
        const float x = -halfWidth + (i + 0.5f) * frontStep;

        drawLocalBox({x, trimY, halfDepth + 0.05f}, {frontStep - 0.025f, 0.20f, 0.10f}, AccentColors[i % 5]);
    }

    // Colored panels along both sides.
    for (float side : {-1.0f, 1.0f}) {
        for (int i = 0; i < SideSections; ++i) {
            const float z = -halfDepth + (i + 0.5f) * sideStep;

            drawLocalBox({side * (halfWidth + 0.05f), trimY, z}, {0.10f, 0.20f, sideStep - 0.025f},
                         AccentColors[i % 5]);
        }
    }
}

// ============================================================
// Front window decorations
// ============================================================

void drawWindowAccents(float halfWidth, float frontZ) {
    constexpr float HalfDoor = 2.0f;
    constexpr float WallThickness = 0.30f;

    const float bayWidth = (halfWidth - WallThickness - HalfDoor) / 2.0f;

    for (float side : {-1.0f, 1.0f}) {
        for (int i = 0; i < 2; ++i) {
            const float x = side * (HalfDoor + (i + 0.5f) * bayWidth);

            const int colorIndex = side < 0.0f ? i : i + 2;

            // Colorful panel below each window.
            drawLocalBox({x, 0.56f, frontZ + 0.05f}, {bayWidth * 0.72f, 0.38f, 0.10f}, AccentColors[colorIndex]);

            // Thin lower trim.
            drawLocalBox({x, 0.32f, frontZ + 0.07f}, {bayWidth * 0.72f, 0.06f, 0.14f}, DarkTeal);
        }
    }
}

// ============================================================
// Side wall book murals
// ============================================================

void drawBookMural(float wallX, float centerZ, float side) {
    constexpr float BookHeights[] = {1.35f, 1.90f, 1.65f, 2.15f, 1.50f};

    constexpr float BookWidths[] = {0.62f, 0.48f, 0.72f, 0.56f, 0.66f};

    constexpr float BottomY = 0.62f;

    // Mural background.
    drawLocalBox({wallX + side * 0.05f, 1.70f, centerZ}, {0.10f, 2.65f, 4.65f}, Cream);

    // Decorative shelf.
    drawLocalBox({wallX + side * 0.11f, 0.55f, centerZ}, {0.22f, 0.14f, 4.40f}, DarkTeal);

    for (int i = 0; i < 5; ++i) {
        const float z = centerZ + (i - 2) * 0.79f;

        const float height = BookHeights[i];

        const float width = BookWidths[i];

        // Stylized large book spine.
        drawLocalBox({wallX + side * 0.13f, BottomY + height / 2.0f, z}, {0.16f, height, width}, AccentColors[i]);

        // Decorative upper stripe.
        drawLocalBox({wallX + side * 0.22f, BottomY + height - 0.20f, z}, {0.04f, 0.09f, width * 0.82f}, Cream);

        // Decorative lower stripe.
        drawLocalBox({wallX + side * 0.22f, BottomY + 0.18f, z}, {0.04f, 0.08f, width * 0.82f}, DarkTeal);
    }
}

}  // namespace

// ============================================================
// Complete exterior decorations
// ============================================================

void drawChildrenExterior(const BuildingPlacement& placement) {
    const float halfWidth = placement.dimensions.x / 2.0f;

    const float halfDepth = placement.dimensions.z / 2.0f;

    const float height = placement.dimensions.y;

    const float signY = height - 1.30f;

    glPushMatrix();

    glTranslatef(placement.position.x, placement.position.y, placement.position.z);

    // 1. Main library sign.
    drawLibrarySign(halfDepth, signY);

    // 2. Open-book symbols.
    drawOpenBookSymbol(-halfWidth * 0.66f, signY, halfDepth, Coral);

    drawOpenBookSymbol(halfWidth * 0.66f, signY, halfDepth, Blue);

    // 3. Pencil entrance columns.
    drawPencilColumn(-PencilOffsetX, halfDepth, Coral);

    drawPencilColumn(PencilOffsetX, halfDepth, Blue);

    // 4. Colorful roof borders.
    drawRoofTrim(halfWidth, halfDepth, height);

    // 5. Window decorations.
    drawWindowAccents(halfWidth, halfDepth);

    // 6. Book murals on both side walls.
    for (float side : {-1.0f, 1.0f}) {
        for (float z : {-5.0f, 5.0f}) {
            drawBookMural(side * halfWidth, z, side);
        }
    }

    glPopMatrix();
}

// ============================================================
// Entrance column collision boxes
// ============================================================

void registerChildrenExteriorColliders(citylab::Context& ctx, const BuildingPlacement& placement) {
    const float frontZ = placement.position.z + placement.dimensions.z / 2.0f + PencilOffsetZ;

    const float groundY = placement.position.y + PencilGround;

    constexpr float HalfFootprint = 0.30f;

    for (float side : {-1.0f, 1.0f}) {
        const float x = placement.position.x + side * PencilOffsetX;

        ctx.addCollider({x - HalfFootprint, groundY, frontZ - HalfFootprint},
                        {x + HalfFootprint, groundY + PencilHeight, frontZ + HalfFootprint});
    }
}

}  // namespace team03
