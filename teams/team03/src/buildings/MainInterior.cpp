#include "MainInterior.h"

#include "common/Drawing.h"

#include <citylab/CityLab.h>

#include <array>

namespace team03 {

namespace {

// ============================================================
// Materials and dimensions
// ============================================================

constexpr float FloorSurface = 0.20f;
constexpr float WallThickness = 0.40f;

constexpr float StairLeft = 9.50f;
constexpr float StairRight = 12.50f;
constexpr float StairStartZ = 7.00f;
constexpr float StairEndZ = -4.25f;

constexpr Color Oak{0.72f, 0.58f, 0.40f};

constexpr Color LightOak{0.80f, 0.68f, 0.50f};

constexpr Color OakJoint{0.52f, 0.40f, 0.27f};

constexpr Color Walnut{0.35f, 0.24f, 0.16f};

constexpr Color Sage{0.43f, 0.55f, 0.46f};

constexpr Color DarkSage{0.24f, 0.37f, 0.31f};

constexpr Color SlateBlue{0.35f, 0.47f, 0.57f};

constexpr Color DarkBlue{0.24f, 0.34f, 0.44f};

constexpr Color Cream{0.96f, 0.93f, 0.86f};

constexpr Color Gold{0.80f, 0.65f, 0.37f};

constexpr Color Metal{0.23f, 0.27f, 0.29f};

constexpr Color Screen{0.34f, 0.52f, 0.62f};

// ============================================================
// Lightweight geometry helpers
// ============================================================

void vertex(const Vec3& p) {
    glVertex3f(p.x, p.y, p.z);
}

void drawQuad(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d, const Vec3& normal, const Color& color) {
    drawing::setColor(color);

    glNormal3f(normal.x, normal.y, normal.z);

    glBegin(GL_QUADS);

    vertex(a);
    vertex(b);
    vertex(c);
    vertex(d);

    glEnd();
}

// Horizontal rectangle facing upward.
void drawHorizontal(float minX, float maxX, float minZ, float maxZ, float y, const Color& color) {
    drawQuad({minX, y, maxZ}, {maxX, y, maxZ}, {maxX, y, minZ}, {minX, y, minZ}, {0.0f, 1.0f, 0.0f}, color);
}

// Vertical rectangle facing +Z.
void drawVertical(float minX, float maxX, float minY, float maxY, float z, const Color& color) {
    drawQuad({minX, minY, z}, {maxX, minY, z}, {maxX, maxY, z}, {minX, maxY, z}, {0.0f, 0.0f, 1.0f}, color);
}

// Simple closed box using 24 submitted vertices.
void drawLightBox(const Vec3& position, const Vec3& size, const Color& color) {
    const float l = position.x - size.x / 2.0f;
    const float r = position.x + size.x / 2.0f;

    const float b = position.y - size.y / 2.0f;
    const float t = position.y + size.y / 2.0f;

    const float n = position.z - size.z / 2.0f;
    const float f = position.z + size.z / 2.0f;

    // Front.
    drawQuad({l, b, f}, {r, b, f}, {r, t, f}, {l, t, f}, {0.0f, 0.0f, 1.0f}, color);

    // Back.
    drawQuad({r, b, n}, {l, b, n}, {l, t, n}, {r, t, n}, {0.0f, 0.0f, -1.0f}, color);

    // Left.
    drawQuad({l, b, n}, {l, b, f}, {l, t, f}, {l, t, n}, {-1.0f, 0.0f, 0.0f}, color);

    // Right.
    drawQuad({r, b, f}, {r, b, n}, {r, t, n}, {r, t, f}, {1.0f, 0.0f, 0.0f}, color);

    // Top.
    drawQuad({l, t, f}, {r, t, f}, {r, t, n}, {l, t, n}, {0.0f, 1.0f, 0.0f}, color);

    // Bottom.
    drawQuad({l, b, n}, {r, b, n}, {r, b, f}, {l, b, f}, {0.0f, -1.0f, 0.0f}, color);
}

// ============================================================
// Wooden flooring
// ============================================================

void drawWoodFloorPatch(float minX, float maxX, float minZ, float maxZ) {
    constexpr float SurfaceY = FloorSurface + 0.002f;

    constexpr float JointY = FloorSurface + 0.003f;

    constexpr float PlankWidth = 1.30f;
    constexpr float JointWidth = 0.018f;

    // Main wooden surface.
    drawHorizontal(minX, maxX, minZ, maxZ, SurfaceY, Oak);

    // Low-cost floorboard separation lines.
    for (float x = minX + PlankWidth; x < maxX - 0.05f; x += PlankWidth) {
        drawHorizontal(x - JointWidth / 2.0f, x + JointWidth / 2.0f, minZ, maxZ, JointY, OakJoint);
    }
}

void drawWoodFloor(float halfWidth, float halfDepth, int floor) {
    const float left = -halfWidth + WallThickness;

    const float right = halfWidth - WallThickness;

    const float back = -halfDepth + WallThickness;

    const float front = halfDepth - WallThickness;

    if (floor == 0) {
        // Full ground floor.
        drawWoodFloorPatch(left, right, back, front);

        return;
    }

    // Upper floor: preserve the staircase opening.

    // Left section.
    drawWoodFloorPatch(left, StairLeft, back, front);

    // Right section.
    drawWoodFloorPatch(StairRight, right, back, front);

    // Rear landing.
    drawWoodFloorPatch(StairLeft, StairRight, back, StairEndZ);

    // Front section.
    drawWoodFloorPatch(StairLeft, StairRight, StairStartZ, front);
}

// ============================================================
// Reading area carpets
// ============================================================

void drawCarpet(float x, float z, float width, float depth, const Color& border, const Color& interior) {
    constexpr float CarpetY = FloorSurface + 0.005f;

    constexpr float Border = 0.12f;

    const float hx = width / 2.0f;
    const float hz = depth / 2.0f;

    // Outer carpet.
    drawHorizontal(x - hx, x + hx, z - hz, z + hz, CarpetY, border);

    // Inner carpet.
    drawHorizontal(x - hx + Border, x + hx - Border, z - hz + Border, z + hz - Border, CarpetY + 0.001f, interior);
}

void drawFloorCarpets(int floor) {
    if (floor == 0) {
        // Six ground-floor reading areas.
        for (float x : {-6.5f, 6.5f}) {
            for (float z : {-5.5f, -1.0f, 3.5f}) {
                drawCarpet(x, z, 5.10f, 3.65f, DarkSage, Sage);
            }
        }

        // Entrance carpet.
        drawCarpet(0.0f, 11.75f, 3.60f, 2.40f, Walnut, LightOak);

    } else {
        // Four quiet study areas.
        // Right-side carpets end before the staircase.
        for (float x : {-7.0f, 6.0f}) {
            for (float z : {3.0f, 8.0f}) {
                drawCarpet(x, z, 4.80f, 3.40f, DarkBlue, SlateBlue);
            }
        }
    }
}

// ============================================================
// Geometric signage
// ============================================================

using Glyph = std::array<unsigned char, 7>;

Glyph getGlyph(char ch) {
    switch (ch) {
        case 'A': return {14, 17, 17, 31, 17, 17, 17};

        case 'D': return {30, 17, 17, 17, 17, 17, 30};

        case 'E': return {31, 16, 16, 30, 16, 16, 31};

        case 'F': return {31, 16, 16, 30, 16, 16, 16};

        case 'G': return {14, 17, 16, 23, 17, 17, 15};

        case 'H': return {17, 17, 17, 31, 17, 17, 17};

        case 'I': return {31, 4, 4, 4, 4, 4, 31};

        case 'L': return {16, 16, 16, 16, 16, 16, 31};

        case 'M': return {17, 27, 21, 21, 17, 17, 17};

        case 'N': return {17, 25, 21, 19, 17, 17, 17};

        case 'O': return {14, 17, 17, 17, 17, 17, 14};

        case 'Q': return {14, 17, 17, 17, 21, 18, 13};

        case 'R': return {30, 17, 17, 30, 20, 18, 17};

        case 'S': return {15, 16, 16, 14, 1, 1, 30};

        case 'T': return {31, 4, 4, 4, 4, 4, 4};

        case 'U': return {17, 17, 17, 17, 17, 17, 14};

        case 'Y': return {17, 17, 10, 4, 4, 4, 4};

        default: return {};
    }
}

void drawText(const char* text, float centerY, float z, float cellSize, const Color& color) {
    int count = 0;

    while (text[count] != '\0') {
        ++count;
    }

    const float textWidth = (count * 6.0f - 1.0f) * cellSize;

    const float startX = -textWidth / 2.0f;

    const float startY = centerY + 3.5f * cellSize;

    drawing::setColor(color);
    glNormal3f(0.0f, 0.0f, 1.0f);

    glBegin(GL_QUADS);

    for (int i = 0; i < count; ++i) {
        const Glyph glyph = getGlyph(text[i]);

        for (int row = 0; row < 7; ++row) {
            int col = 0;

            while (col < 5) {
                if (!(glyph[row] & (1 << (4 - col)))) {
                    ++col;
                    continue;
                }

                // Merge adjacent pixels into one quad.
                const int start = col;

                while (col < 5 && (glyph[row] & (1 << (4 - col)))) {
                    ++col;
                }

                const float left = startX + (i * 6.0f + start) * cellSize;

                const float right = startX + (i * 6.0f + col) * cellSize;

                const float top = startY - row * cellSize;

                const float bottom = top - cellSize * 0.98f;

                glVertex3f(left, bottom, z);
                glVertex3f(right, bottom, z);
                glVertex3f(right, top, z);
                glVertex3f(left, top, z);
            }
        }
    }

    glEnd();
}

// ============================================================
// Interior wall decoration
// ============================================================

void drawWallSign(int floor, float backZ) {
    glPushMatrix();

    glTranslatef(0.0f, 3.45f, backZ);

    const Color background = floor == 0 ? DarkSage : DarkBlue;

    // Main sign background.
    drawVertical(-4.50f, 4.50f, -0.48f, 0.48f, 0.008f, background);

    // Decorative border lines.
    for (float side : {-1.0f, 1.0f}) {
        const float y = side * 0.43f;

        drawVertical(-4.50f, 4.50f, y - 0.018f, y + 0.018f, 0.010f, Gold);
    }

    drawText(floor == 0 ? "READING HALL" : "QUIET STUDY", 0.0f, 0.012f, 0.095f, Cream);

    glPopMatrix();
}

// Decorative artwork with a stylized book motif.
void drawWallArtwork(float x, float z, float rotation, int floor) {
    glPushMatrix();

    glTranslatef(x, 3.05f, z);

    glRotatef(rotation, 0.0f, 1.0f, 0.0f);

    const Color accent = floor == 0 ? Sage : SlateBlue;

    // Timber frame.
    drawVertical(-1.65f, 1.65f, -0.58f, 0.58f, 0.005f, Walnut);

    // Inner artwork background.
    drawVertical(-1.55f, 1.55f, -0.48f, 0.48f, 0.008f, Cream);

    // Decorative horizontal baseline.
    drawVertical(-1.35f, 1.35f, -0.40f, -0.32f, 0.010f, Walnut);

    constexpr float Heights[] = {0.56f, 0.73f, 0.62f, 0.77f, 0.51f, 0.68f};

    for (int i = 0; i < 6; ++i) {
        const float left = -1.24f + i * 0.43f;

        const Color color = i % 3 == 0 ? accent : i % 3 == 1 ? Gold : LightOak;

        // Stylized book spine.
        drawVertical(left, left + 0.34f, -0.32f, -0.32f + Heights[i], 0.012f, color);

        // Decorative spine stripe.
        drawVertical(left + 0.04f, left + 0.30f, Heights[i] - 0.47f, Heights[i] - 0.42f, 0.014f, Cream);
    }

    glPopMatrix();
}

void drawSideWallPanel(float x, float z, float rotation, int floor) {
    glPushMatrix();

    glTranslatef(x, 0.0f, z);

    glRotatef(rotation, 0.0f, 1.0f, 0.0f);

    const Color accent = floor == 0 ? DarkSage : DarkBlue;

    // Lower wall cladding.
    drawVertical(-5.70f, 5.70f, FloorSurface, 1.05f, 0.005f, LightOak);

    // Upper edge of wooden cladding.
    drawVertical(-5.70f, 5.70f, 1.02f, 1.10f, 0.008f, Walnut);

    // Vertical wooden accent strips.
    for (int i = 0; i < 8; ++i) {
        const float left = -5.10f + i * 1.45f;

        drawVertical(left, left + 0.12f, 1.10f, 3.85f, 0.010f, accent);
    }

    glPopMatrix();
}

void drawWallDecoration(float halfWidth, float halfDepth, int floor) {
    const float innerX = halfWidth - WallThickness;

    const float backZ = -halfDepth + WallThickness;

    // Rear wall identification.
    drawWallSign(floor, backZ);

    for (float side : {-1.0f, 1.0f}) {
        const float x = side * innerX;

        const float rotation = side < 0.0f ? 90.0f : -90.0f;

        // Side wall cladding.
        for (float z : {-6.5f, 6.5f}) {
            drawSideWallPanel(x, z, rotation, floor);
        }

        // One artwork per side wall.
        drawWallArtwork(x, 0.0f, rotation, floor);
    }
}

// ============================================================
// Decorative ceiling fixtures
// ============================================================

void drawCeilingFixture(float x, float z, float ceilingY) {
    constexpr float Length = 2.70f;
    constexpr float Width = 0.38f;

    const float bottom = ceilingY - 0.10f;

    // Lightweight metal housing.
    drawLightBox({x, ceilingY - 0.05f, z}, {Length, 0.10f, Width}, Metal);

    // Downward-facing diffuser.
    // Decorative geometry, not an OpenGL light.
    drawQuad({x - Length / 2.0f + 0.08f, bottom - 0.002f, z - Width / 2.0f + 0.05f},
             {x + Length / 2.0f - 0.08f, bottom - 0.002f, z - Width / 2.0f + 0.05f},
             {x + Length / 2.0f - 0.08f, bottom - 0.002f, z + Width / 2.0f - 0.05f},
             {x - Length / 2.0f + 0.08f, bottom - 0.002f, z + Width / 2.0f - 0.05f}, {0.0f, -1.0f, 0.0f}, Cream);
}

void drawCeilingDetails(float floorHeight) {
    // All fixtures remain away from the staircase.
    for (float x : {-6.5f, 6.0f}) {
        for (float z : {-4.0f, 4.0f}) {
            drawCeilingFixture(x, z, floorHeight);
        }
    }
}

// ============================================================
// Reception desk accessories
// ============================================================

void drawComputer(float x, float y, float z) {
    glPushMatrix();

    glTranslatef(x, y, z);

    // Screen faces the librarian, toward -Z.
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);

    // Monitor base.
    drawLightBox({0.0f, 0.015f, 0.0f}, {0.30f, 0.03f, 0.20f}, Metal);

    // Monitor support.
    drawLightBox({0.0f, 0.105f, 0.0f}, {0.055f, 0.15f, 0.06f}, Metal);

    // Monitor body.
    drawLightBox({0.0f, 0.34f, 0.0f}, {0.49f, 0.31f, 0.045f}, Metal);

    // Screen surface.
    drawVertical(-0.225f, 0.225f, 0.205f, 0.475f, 0.024f, Screen);

    // Simple interface lines.
    for (int i = 0; i < 3; ++i) {
        const float lineY = 0.40f - i * 0.045f;

        drawVertical(-0.18f, 0.06f + (i % 2) * 0.10f, lineY, lineY + 0.012f, 0.026f, Cream);
    }

    // Keyboard.
    drawLightBox({0.0f, 0.014f, 0.32f}, {0.43f, 0.028f, 0.16f}, Metal);

    // Keyboard detail.
    for (int i = 0; i < 3; ++i) {
        const float keyZ = 0.27f + i * 0.045f;

        drawHorizontal(-0.18f, 0.18f, keyZ, keyZ + 0.020f, 0.029f, Cream);
    }

    glPopMatrix();
}

void drawReceptionBook(const Vec3& position, float angle, const Color& cover) {
    glPushMatrix();

    glTranslatef(position.x, position.y, position.z);

    glRotatef(angle, 0.0f, 1.0f, 0.0f);

    // Lower cover.
    drawLightBox({0.0f, 0.004f, 0.0f}, {0.22f, 0.008f, 0.29f}, cover);

    // Paper pages.
    drawLightBox({0.0f, 0.023f, 0.0f}, {0.20f, 0.030f, 0.27f}, Cream);

    // Upper cover.
    drawLightBox({0.0f, 0.042f, 0.0f}, {0.22f, 0.008f, 0.29f}, cover);

    glPopMatrix();
}

void drawInformationSign(float floorHeight) {
    constexpr float CenterY = 3.55f;
    constexpr float CenterZ = 9.40f;

    // Hanging information board.
    drawLightBox({0.0f, CenterY, CenterZ}, {4.50f, 0.72f, 0.12f}, DarkSage);

    // Ceiling mounting rods.
    const float rodBottom = CenterY + 0.36f;

    const float rodHeight = floorHeight - rodBottom;

    for (float x : {-1.65f, 1.65f}) {
        drawLightBox({x, rodBottom + rodHeight / 2.0f, CenterZ}, {0.06f, rodHeight, 0.06f}, Metal);
    }

    // Sign text in the local board coordinates.
    glPushMatrix();

    glTranslatef(0.0f, CenterY, CenterZ + 0.062f);

    drawText("INFORMATION", 0.0f, 0.0f, 0.058f, Cream);

    glPopMatrix();
}

void drawReceptionDetails(float floorHeight) {
    // Existing desk: position (0, 0.20, 8.8)
    // Existing desk height: 1.20 m.
    constexpr float DeskTop = 1.40f;

    drawComputer(-1.45f, DeskTop, 8.65f);

    drawComputer(1.45f, DeskTop, 8.65f);

    drawReceptionBook({0.35f, DeskTop, 9.05f}, 12.0f, DarkBlue);

    drawReceptionBook({-0.30f, DeskTop, 9.05f}, -18.0f, DarkSage);

    drawInformationSign(floorHeight);
}

}  // namespace

// ============================================================
// Complete interior decoration
// ============================================================

void drawMainInteriorDetails(const MainLibraryModel& library) {
    const auto& placement = library.placement;

    const float halfWidth = placement.dimensions.x / 2.0f;

    const float halfDepth = placement.dimensions.z / 2.0f;

    glPushMatrix();

    // Building coordinate system.
    glTranslatef(placement.position.x, placement.position.y, placement.position.z);

    for (int floor = 0; floor < 2; ++floor) {
        glPushMatrix();

        // Floor coordinate system.
        glTranslatef(0.0f, floor * library.floorHeight, 0.0f);

        // Wooden floor and carpets.
        drawWoodFloor(halfWidth, halfDepth, floor);

        drawFloorCarpets(floor);

        // Wall cladding and signage.
        drawWallDecoration(halfWidth, halfDepth, floor);

        // Ceiling details.
        drawCeilingDetails(library.floorHeight);

        // Reception is only on the ground floor.
        if (floor == 0) {
            drawReceptionDetails(library.floorHeight);
        }

        glPopMatrix();
    }

    glPopMatrix();
}

}  // namespace team03
