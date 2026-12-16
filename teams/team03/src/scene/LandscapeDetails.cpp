#include "LandscapeDetails.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

#include <array>
#include <cmath>

namespace team03 {

namespace {

// ============================================================
// Materials and constants
// ============================================================

constexpr float Pi = 3.14159265f;

constexpr Color PavingEdge{0.88f, 0.84f, 0.74f};

constexpr Color PavingJoint{0.46f, 0.43f, 0.38f};

constexpr Color DarkTeal{0.19f, 0.34f, 0.32f};

constexpr Color Timber{0.55f, 0.39f, 0.24f};

constexpr Color Cream{0.97f, 0.94f, 0.85f};

constexpr Color Gold{0.90f, 0.73f, 0.37f};

constexpr Color FlowerGreen{0.30f, 0.49f, 0.24f};

constexpr Color FlowerColors[] = {
    {0.91f, 0.53f, 0.47f}, {0.91f, 0.76f, 0.31f}, {0.63f, 0.48f, 0.77f}, {0.92f, 0.88f, 0.77f}};

constexpr float PathDetailY = 0.029f;
constexpr float PlazaDetailY = 0.050f;

constexpr float DirectoryX = 7.50f;

// Directory support dimensions and position.
constexpr float SupportOffsetX = 1.15f;
constexpr float SupportOffsetZ = -0.16f;

constexpr float SupportWidth = 0.16f;
constexpr float SupportDepth = 0.20f;
constexpr float SupportHeight = 1.40f;

// ============================================================
// Basic geometry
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

void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform{};

    transform.position = position;
    transform.scale = dimensions;

    drawing::drawBox(transform, color);
}

void drawHorizontal(float minX, float maxX, float minZ, float maxZ, float y, const Color& color) {
    drawQuad({minX, y, maxZ}, {maxX, y, maxZ}, {maxX, y, minZ}, {minX, y, minZ}, {0.0f, 1.0f, 0.0f}, color);
}

// ============================================================
// Pedestrian path details
// ============================================================

void drawPathDetails(const GroundPatch& patch) {
    const float width = patch.maxX - patch.minX;

    const float depth = patch.maxZ - patch.minZ;

    // Leave the main plaza for its own decoration.
    if (width > 10.0f && depth > 10.0f) {
        return;
    }

    constexpr float Inset = 0.14f;
    constexpr float EdgeWidth = 0.12f;
    constexpr float JointWidth = 0.025f;
    constexpr float JointSpacing = 2.40f;

    const float left = patch.minX + Inset;
    const float right = patch.maxX - Inset;

    const float back = patch.minZ + Inset;
    const float front = patch.maxZ - Inset;

    if (width < 1.0f || depth < 1.0f) {
        return;
    }

    if (depth >= width) {
        // Longitudinal path borders.
        drawHorizontal(left, left + EdgeWidth, back, front, PathDetailY, PavingEdge);

        drawHorizontal(right - EdgeWidth, right, back, front, PathDetailY, PavingEdge);

        // Transverse paving joints.
        for (float z = back + JointSpacing; z < front - 0.10f; z += JointSpacing) {
            drawHorizontal(left + EdgeWidth, right - EdgeWidth, z, z + JointWidth, PathDetailY, PavingJoint);
        }

    } else {
        // Horizontal path borders.
        drawHorizontal(left, right, back, back + EdgeWidth, PathDetailY, PavingEdge);

        drawHorizontal(left, right, front - EdgeWidth, front, PathDetailY, PavingEdge);

        // Transverse paving joints.
        for (float x = left + JointSpacing; x < right - 0.10f; x += JointSpacing) {
            drawHorizontal(x, x + JointWidth, back + EdgeWidth, front - EdgeWidth, PathDetailY, PavingJoint);
        }
    }
}

// ============================================================
// Landmark plaza decoration
// ============================================================

void drawPlazaPattern(const SceneLayout& layout) {
    const auto& center = layout.landmark.position;

    constexpr float InnerRadius = 4.80f;
    constexpr float OuterRadius = 4.98f;

    glPushMatrix();

    glTranslatef(center.x, 0.0f, center.z);

    // Diamond-shaped paving inlay.
    for (int i = 0; i < 4; ++i) {
        const float a = i * Pi / 2.0f;

        const float b = (i + 1) * Pi / 2.0f;

        const Vec3 outerA{OuterRadius * std::cos(a), PlazaDetailY, -OuterRadius * std::sin(a)};

        const Vec3 outerB{OuterRadius * std::cos(b), PlazaDetailY, -OuterRadius * std::sin(b)};

        const Vec3 innerA{InnerRadius * std::cos(a), PlazaDetailY, -InnerRadius * std::sin(a)};

        const Vec3 innerB{InnerRadius * std::cos(b), PlazaDetailY, -InnerRadius * std::sin(b)};

        drawQuad(innerA, outerA, outerB, innerB, {0.0f, 1.0f, 0.0f}, Gold);
    }

    // Small accent tiles around the landmark.
    for (float side : {-1.0f, 1.0f}) {
        for (float z : {-2.8f, 2.8f}) {
            drawHorizontal(side * 6.5f - 0.20f, side * 6.5f + 0.20f, z - 0.20f, z + 0.20f, PlazaDetailY, Cream);
        }
    }

    glPopMatrix();
}

// ============================================================
// Geometric directory lettering
// ============================================================

using Glyph = std::array<unsigned char, 7>;

Glyph getGlyph(char ch) {
    switch (ch) {
        case 'A': return {14, 17, 17, 31, 17, 17, 17};

        case 'B': return {30, 17, 17, 30, 17, 17, 30};

        case 'D': return {30, 17, 17, 17, 17, 17, 30};

        case 'E': return {31, 16, 16, 30, 16, 16, 31};

        case 'I': return {31, 4, 4, 4, 4, 4, 31};

        case 'K': return {17, 18, 20, 24, 20, 18, 17};

        case 'L': return {16, 16, 16, 16, 16, 16, 31};

        case 'M': return {17, 27, 21, 21, 17, 17, 17};

        case 'N': return {17, 25, 21, 19, 17, 17, 17};

        case 'R': return {30, 17, 17, 30, 20, 18, 17};

        case 'S': return {15, 16, 16, 14, 1, 1, 30};

        case 'Y': return {17, 17, 10, 4, 4, 4, 4};

        default: return {};
    }
}

void drawText(const char* text, float startX, float topY, float z, float cellSize, const Color& color) {
    drawing::setColor(color);

    glNormal3f(0.0f, 0.0f, 1.0f);

    glBegin(GL_QUADS);

    for (int i = 0; text[i] != '\0'; ++i) {
        const Glyph glyph = getGlyph(text[i]);

        for (int row = 0; row < 7; ++row) {
            int col = 0;

            while (col < 5) {
                if (!(glyph[row] & (1 << (4 - col)))) {
                    ++col;
                    continue;
                }

                const int start = col;

                // Merge adjacent pixels to reduce geometry.
                while (col < 5 && (glyph[row] & (1 << (4 - col)))) {
                    ++col;
                }

                const float left = startX + (i * 6.0f + start) * cellSize;

                const float right = startX + (i * 6.0f + col) * cellSize;

                const float top = topY - row * cellSize;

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
// Direction arrows
// ============================================================

void drawArrow(float x, float y, float z, float dx, float dy, const Color& color) {
    // Perpendicular vector.
    const float px = -dy;
    const float py = dx;

    constexpr float ShaftHalfWidth = 0.045f;
    constexpr float HeadHalfWidth = 0.13f;

    const float sx = x - dx * 0.20f;
    const float sy = y - dy * 0.20f;

    const float ex = x + dx * 0.035f;
    const float ey = y + dy * 0.035f;

    // Arrow shaft.
    drawQuad({sx + px * ShaftHalfWidth, sy + py * ShaftHalfWidth, z},
             {sx - px * ShaftHalfWidth, sy - py * ShaftHalfWidth, z},
             {ex - px * ShaftHalfWidth, ey - py * ShaftHalfWidth, z},
             {ex + px * ShaftHalfWidth, ey + py * ShaftHalfWidth, z}, {0.0f, 0.0f, 1.0f}, color);

    // Arrow head.
    drawing::setColor(color);

    glNormal3f(0.0f, 0.0f, 1.0f);

    glBegin(GL_TRIANGLES);

    glVertex3f(x + dx * 0.23f, y + dy * 0.23f, z);

    glVertex3f(ex + px * HeadHalfWidth, ey + py * HeadHalfWidth, z);

    glVertex3f(ex - px * HeadHalfWidth, ey - py * HeadHalfWidth, z);

    glEnd();
}

// ============================================================
// Main entrance directory
// ============================================================

void drawEntranceDirectory(const SceneLayout& layout) {
    const float directoryZ = layout.halfDepth - 5.50f;

    glPushMatrix();

    glTranslatef(DirectoryX, 0.0f, directoryZ);

    // Timber supports positioned behind the sign board.
    // They must not cover the front-facing letters or arrows.
    for (float side : {-1.0f, 1.0f}) {
        drawLocalBox({side * SupportOffsetX, SupportHeight / 2.0f, SupportOffsetZ},
                     {SupportWidth, SupportHeight, SupportDepth}, Timber);
    }

    // Main information board.
    drawLocalBox({0.0f, 1.90f, 0.0f}, {3.40f, 1.70f, 0.16f}, DarkTeal);

    constexpr float TextZ = 0.09f;

    // Heading.
    drawText("LIBRARY", -1.33f, 2.62f, TextZ, 0.065f, Cream);

    // Heading separator.
    drawQuad({-1.40f, 2.15f, TextZ}, {1.40f, 2.15f, TextZ}, {1.40f, 2.18f, TextZ}, {-1.40f, 2.18f, TextZ},
             {0.0f, 0.0f, 1.0f}, Gold);

    // Main library: straight ahead.
    drawText("MAIN", -1.32f, 2.10f, TextZ, 0.043f, Cream);

    drawArrow(1.05f, 1.95f, TextZ, 0.0f, 1.0f, Cream);

    // Children's library: right.
    drawText("KIDS", -1.32f, 1.75f, TextZ, 0.043f, FlowerColors[0]);

    drawArrow(1.05f, 1.60f, TextZ, 1.0f, 0.0f, FlowerColors[0]);

    // Reading pavilion: left.
    drawText("READ", -1.32f, 1.40f, TextZ, 0.043f, Gold);

    drawArrow(1.05f, 1.25f, TextZ, -1.0f, 0.0f, Gold);

    glPopMatrix();
}

// ============================================================
// Low-poly garden flowers
// ============================================================

void drawFlower(const Vec3& position, float height, const Color& color) {
    glPushMatrix();

    glTranslatef(position.x, position.y, position.z);

    // Stem.
    drawLocalBox({0.0f, height / 2.0f, 0.0f}, {0.035f, height, 0.035f}, FlowerGreen);

    // Two simple leaves.
    drawing::setColor(FlowerGreen);

    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_TRIANGLES);

    glVertex3f(0.0f, height * 0.45f, 0.0f);
    glVertex3f(0.10f, height * 0.65f, 0.05f);
    glVertex3f(0.20f, height * 0.75f, -0.02f);

    glVertex3f(0.0f, height * 0.40f, 0.0f);
    glVertex3f(-0.20f, height * 0.70f, -0.02f);
    glVertex3f(-0.10f, height * 0.60f, 0.05f);

    glEnd();

    constexpr int PetalCount = 6;
    constexpr float InnerRadius = 0.045f;
    constexpr float OuterRadius = 0.16f;

    // Six colored petals.
    drawing::setColor(color);

    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_TRIANGLES);

    for (int i = 0; i < PetalCount; ++i) {
        const float angle = 2.0f * Pi * i / PetalCount;

        const float a = angle - 0.43f;
        const float b = angle + 0.43f;

        glVertex3f(InnerRadius * std::cos(a), height, -InnerRadius * std::sin(a));

        glVertex3f(OuterRadius * std::cos(angle), height + 0.035f, -OuterRadius * std::sin(angle));

        glVertex3f(InnerRadius * std::cos(b), height, -InnerRadius * std::sin(b));
    }

    glEnd();

    // Yellow flower center.
    drawing::setColor(Gold);

    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, height + 0.006f, 0.0f);

    for (int i = 0; i <= PetalCount; ++i) {
        const float angle = 2.0f * Pi * i / PetalCount;

        glVertex3f(InnerRadius * std::cos(angle), height + 0.006f, -InnerRadius * std::sin(angle));
    }

    glEnd();

    glPopMatrix();
}

void drawGardenFlowers(const std::vector<GardenBed>& gardens) {
    // Decorate a limited number of existing beds
    // to stay within the vertex budget.
    constexpr int MaxDecoratedBeds = 6;

    const int gardenCount = static_cast<int>(gardens.size());

    const int count = gardenCount < MaxDecoratedBeds ? gardenCount : MaxDecoratedBeds;

    for (int i = 0; i < count; ++i) {
        // Spread the flowers across existing garden beds.
        const int index = i * gardenCount / count;

        const auto& center = gardens[index].position;

        constexpr float GardenSurface = 0.21f;

        drawFlower({center.x - 0.95f, GardenSurface, center.z + 0.65f}, 0.28f, FlowerColors[i % 4]);

        drawFlower({center.x + 0.95f, GardenSurface, center.z + 0.65f}, 0.36f, FlowerColors[(i + 1) % 4]);
    }
}

}  // namespace

// ============================================================
// Complete landscape details
// ============================================================

void drawLandscapeDetails(const SceneLayout& layout, const GroundPlan& ground, const std::vector<GardenBed>& gardens) {
    for (const auto& patch : ground.paths) {
        drawPathDetails(patch);
    }

    drawPlazaPattern(layout);

    drawEntranceDirectory(layout);

    drawGardenFlowers(gardens);
}

// ============================================================
// Directory colliders
// ============================================================

void registerLandscapeDetailColliders(citylab::Context& ctx, const SceneLayout& layout) {
    const float z = layout.halfDepth - 5.50f;

    const float supportZ = z + SupportOffsetZ;

    constexpr float HalfSupportWidth = SupportWidth / 2.0f;

    constexpr float HalfSupportDepth = SupportDepth / 2.0f;

    // Timber supports behind the information board.
    // Collider positions match the rendered geometry.
    for (float side : {-1.0f, 1.0f}) {
        const float x = DirectoryX + side * SupportOffsetX;

        ctx.addCollider({x - HalfSupportWidth, 0.0f, supportZ - HalfSupportDepth},
                        {x + HalfSupportWidth, SupportHeight, supportZ + HalfSupportDepth});
    }

    // Main information board.
    ctx.addCollider({DirectoryX - 1.70f, 1.05f, z - 0.08f}, {DirectoryX + 1.70f, 2.75f, z + 0.08f});
}

}  // namespace team03
