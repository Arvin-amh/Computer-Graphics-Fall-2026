#include "Cellblock.h"

#include <citylab/CityLab.h>

#include "BuildingShared.h"
#include "Courtyard.h"
#include "Signboard.h"

namespace team24 {
namespace {

using namespace citylab;

constexpr float kPlinthH = 0.50f;
constexpr float kSlabH = 0.28f;
constexpr float kWallThick = 0.28f;
constexpr float kCellBackZ = -0.45f;
constexpr float kBalconyFrontZ = 1.75f;

// 6 cells evenly divide the full 37.44 m interior width (from -18.72 m to +18.72 m),
// eliminating any gap between the outer cells and the exterior side walls.
constexpr float kCellWidth = 6.24f;
constexpr float kBackCellX[6] = {-15.60f, -9.36f, -3.12f, 3.12f, 9.36f, 15.60f};
constexpr float kFrontWinX[6] = {-15.0f, -9.0f, -5.2f, 5.2f, 9.0f, 15.0f};

// Draws a slim 3-sided prism bar inside an open glBegin(GL_QUADS) block.
void emitSlimRail(float x0, float y0, float z0, float x1, float y1, float z1) {
    glNormal3f(0.0f, 1.0f, 0.0f);
    if ((x1 - x0) > (y1 - y0)) {
        glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
        glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
        glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    } else {
        glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
        glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
        glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0); glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
    }
}

// Draws an open steel barred cell door swung inward into the cell (~102 verts vs 252).
void drawOpenCellDoor(float openAngleDeg) {
    constexpr float kDoorW = 1.40f;
    constexpr float kDoorH = 2.25f;
    constexpr float px = -kDoorW * 0.5f;

    glPushMatrix();
    glTranslatef(px, 0.0f, 0.0f);                  // T(p)
    glRotatef(openAngleDeg, 0.0f, 1.0f, 0.0f);     // R
    glTranslatef(-px, 0.0f, 0.0f);                 // T(-p)

    glColor3fv(palette::kSteelDark);
    glBegin(GL_QUADS);
    emitSlimRail(-kDoorW * 0.5f, 0.01f, -0.025f, kDoorW * 0.5f, 0.10f, 0.025f);
    emitSlimRail(-kDoorW * 0.5f, kDoorH - 0.10f, -0.025f, kDoorW * 0.5f, kDoorH, 0.025f);
    emitSlimRail(-kDoorW * 0.5f, 0.10f, -0.025f, -kDoorW * 0.5f + 0.08f, kDoorH - 0.10f, 0.025f);
    emitSlimRail(kDoorW * 0.5f - 0.08f, 0.10f, -0.025f, kDoorW * 0.5f, kDoorH - 0.10f, 0.025f);
    glEnd();

    glColor3fv(palette::kIronPicket);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    for (int b = -1; b <= 1; ++b) {
        const float bx = static_cast<float>(b) * 0.34f;
        glVertex3f(bx - 0.016f, 0.10f, 0.0f);
        glVertex3f(bx + 0.016f, 0.10f, 0.0f);
        glVertex3f(bx + 0.016f, kDoorH - 0.10f, 0.0f);
        glVertex3f(bx - 0.016f, kDoorH - 0.10f, 0.0f);
    }
    glEnd();

    glPopMatrix();
}

// Draws the open sally-port entrance vestibule with wide-open double steel blast doors.
void drawCentralEntrancePortal(float halfDepth) {
    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(0.0f, 0.14f, halfDepth + 1.15f);
    glScalef(6.80f, 0.28f, 2.30f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kConcreteDark);
    for (const float sx : {-2.15f, 2.15f}) {
        glPushMatrix();
        glTranslatef(sx, kPlinthH + 1.55f, halfDepth + 0.85f);
        glScalef(1.50f, 3.10f, 1.70f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    glPushMatrix();
    glTranslatef(0.0f, kPlinthH + 2.85f, halfDepth + 0.85f);
    glScalef(2.80f, 0.50f, 1.70f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kTowerRoof);
    glPushMatrix();
    glTranslatef(0.0f, kPlinthH + 3.25f, halfDepth + 1.05f);
    glScalef(6.40f, 0.30f, 2.15f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Double steel blast doors swung wide open (+/-82 degrees).
    const float doorZ = halfDepth + 1.62f;
    for (const float side : {-1.0f, 1.0f}) {
        const float hingeX = side * 1.38f;
        glPushMatrix();
        glTranslatef(hingeX, 0.28f, doorZ);
        glRotatef(side * 82.0f, 0.0f, 1.0f, 0.0f);
        glColor3fv(palette::kSteelDark);
        glPushMatrix();
        glTranslatef(-side * 0.65f, 1.28f, 0.0f);
        glScalef(1.26f, 2.52f, 0.08f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        glColor3fv(palette::kTowerGlass);
        glPushMatrix();
        glTranslatef(-side * 0.65f, 1.70f, 0.0f);
        glScalef(0.30f, 0.62f, 0.10f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
        glPopMatrix();
    }
}

void drawRadarLatticeBeam(const glm::vec3& p0, const glm::vec3& p1, float ht) {
    const glm::vec3 d = p1 - p0;
    const float len = glm::length(d);
    if (len < 0.01f) return;
    const glm::vec3 mid = 0.5f * (p0 + p1);
    const float horiz = std::sqrt(d.x * d.x + d.z * d.z);
    const float yawDeg = std::atan2(d.x, d.z) * (180.0f / kPi);
    const float pitchDeg = std::atan2(horiz, d.y) * (180.0f / kPi);
    const float hl = len * 0.5f;

    glPushMatrix();
    glTranslatef(mid.x, mid.y, mid.z);
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);
    glRotatef(pitchDeg, 1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-ht, -hl, ht); glVertex3f(ht, -hl, ht); glVertex3f(ht, hl, ht); glVertex3f(-ht, hl, ht);
    glVertex3f(ht, -hl, ht);  glVertex3f(0.0f, -hl, -ht); glVertex3f(0.0f, hl, -ht); glVertex3f(ht, hl, ht);
    glVertex3f(0.0f, -hl, -ht); glVertex3f(-ht, -hl, ht); glVertex3f(-ht, hl, ht); glVertex3f(0.0f, hl, -ht);
    glEnd();
    glPopMatrix();
}

void drawRooftopCommsRadarTower(float baseY) {
    // Tall 13.8 m prison communications & radar lattice tower rising from y = 18.0 m to y = 31.8 m (< 40 m).
    constexpr float kTowerH = 10.6f;
    constexpr float kBaseSpan = 1.25f;
    constexpr float kTopSpan = 0.42f;
    constexpr int kBays = 4;

    auto legPos = [&](float t, float sx, float sz) {
        const float sp = kBaseSpan * (1.0f - t) + kTopSpan * t;
        return glm::vec3{sx * sp, baseY + t * kTowerH, sz * sp};
    };

    for (int b = 0; b < kBays; ++b) {
        const float t0 = static_cast<float>(b) / static_cast<float>(kBays);
        const float t1 = static_cast<float>(b + 1) / static_cast<float>(kBays);
        const float sp0 = kBaseSpan * (1.0f - t0) + kTopSpan * t0;
        const float sp1 = kBaseSpan * (1.0f - t1) + kTopSpan * t1;
        const float y0 = baseY + t0 * kTowerH;
        const float y1 = baseY + t1 * kTowerH;

        glColor3fv((b % 2 == 0) ? palette::kSafetyRed : palette::kBarrierWhite);
        for (const float sx : {-1.0f, 1.0f}) {
            for (const float sz : {-1.0f, 1.0f}) {
                drawRadarLatticeBeam(legPos(t0, sx, sz), legPos(t1, sx, sz), 0.085f);
            }
        }
        glColor3fv(palette::kSteelDark);
        for (int side = 0; side < 4; ++side) {
            glPushMatrix();
            glRotatef(static_cast<float>(side) * 90.0f, 0.0f, 1.0f, 0.0f);
            drawRadarLatticeBeam({-sp1, y1, sp1}, {sp1, y1, sp1}, 0.04f);
            drawRadarLatticeBeam({-sp0, y0, sp0}, {sp1, y1, sp1}, 0.025f);
            glPopMatrix();
        }
    }

    // Equipment crow's-nest platform + angled radar reflector dish + whip antenna & red aviation beacon (~32.0 m).
    const float deckY = baseY + kTowerH;
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, deckY + 0.12f, 0.0f);
    glScalef(1.50f, 0.24f, 1.50f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, deckY + 1.10f, 0.0f);
    glScalef(0.18f, 1.75f, 0.18f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Tilted radar scanner bar & upper dish dome.
    glPushMatrix();
    glTranslatef(0.0f, deckY + 1.55f, 0.0f);
    glRotatef(26.0f, 1.0f, 0.0f, 0.0f);
    glColor3fv(palette::kBarrierWhite);
    glScalef(2.20f, 0.42f, 0.28f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, deckY + 2.75f, 0.0f);
    glScalef(0.08f, 1.60f, 0.08f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kBeaconRed);
    glPushMatrix();
    glTranslatef(0.0f, deckY + 3.65f, 0.0f);
    glScalef(0.24f, 0.24f, 0.24f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawCellblockRoof(const CellblockSpec& spec, float roofBaseY, unsigned int signTexture) {
    const float hw = spec.width * 0.5f;
    const float hd = spec.depth * 0.5f;
    const float roofTopY = roofBaseY + 0.28f;

    // 1. Cutout walkable concrete roof slab at y = 18.00 m leaving Flight 5 East stairwell open:
    // Stair opening x in [12.50, 16.90], z in [3.75, 5.75].
    glColor3fv(palette::kConcreteDark);
    auto roofSlab = [&](float x0, float x1, float z0, float z1) {
        glPushMatrix();
        glTranslatef(0.5f * (x0 + x1), roofBaseY + 0.14f, 0.5f * (z0 + z1));
        glScalef(x1 - x0, 0.28f, z1 - z0);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    };
    roofSlab(-hw - 0.32f, 12.50f, -hd - 0.32f, hd + 0.32f);       // Main West/Center Helipad roof deck
    roofSlab(16.90f, hw + 0.32f, -hd - 0.32f, hd + 0.32f);        // East strip
    roofSlab(12.50f, 16.90f, -hd - 0.32f, 3.75f);                 // North strip beside stair well
    roofSlab(12.50f, 16.90f, 5.75f, hd + 0.32f);                  // South parapet strip

    // 2. Rooftop perimeter parapet walls (1.05 m high) keeping visitor safely inside roof deck.
    constexpr float kParapetH = 1.05f;
    const float paraY = roofTopY + kParapetH * 0.5f;
    glColor3fv(palette::kTowerCabinWall);
    for (const float sz : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, paraY, sz * (hd - 0.12f));
        glScalef(spec.width + 0.10f, kParapetH, 0.30f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float sx : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(sx * (hw - 0.12f), paraY, 0.0f);
        glScalef(0.30f, kParapetH, spec.depth - 0.36f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 3. Enclosed Stairwell Penthouse Bulkhead over [12.50, 17.30] x [3.65, 5.95] with open West exit onto roof!
    glColor3fv(palette::kTowerCabinWall);
    glPushMatrix();
    glTranslatef(14.90f, roofTopY + 2.55f, 4.80f);
    glScalef(5.00f, 0.24f, 2.50f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(17.25f, roofTopY + 1.25f, 4.80f);
    glScalef(0.24f, 2.50f, 2.30f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
    for (const float bz : {3.68f, 5.92f}) {
        glPushMatrix();
        glTranslatef(14.90f, roofTopY + 1.25f, bz);
        glScalef(4.80f, 2.50f, 0.22f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 4. Rooftop Helicopter Landing Pad (x = +4.80, z = -0.60, clear of penthouse and radar spire).
    constexpr float kHx = 4.80f;
    constexpr float kHz = -0.60f;
    glColor3fv(palette::kYardAsphalt);
    glPushMatrix();
    glTranslatef(kHx, roofTopY + 0.04f, kHz);
    glScalef(9.20f, 0.08f, 8.60f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Bright yellow H marking + 12-segment octagon landing circle + 4 corner strobes.
    const float hTopY = roofTopY + 0.09f;
    glColor3fv(palette::kHeliYellow);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    // H vertical & horizontal bars
    for (const float bx : {-1.10f, 1.10f}) {
        glVertex3f(kHx + bx - 0.24f, hTopY, kHz + 1.65f);
        glVertex3f(kHx + bx + 0.24f, hTopY, kHz + 1.65f);
        glVertex3f(kHx + bx + 0.24f, hTopY, kHz - 1.65f);
        glVertex3f(kHx + bx - 0.24f, hTopY, kHz - 1.65f);
    }
    glVertex3f(kHx - 0.86f, hTopY, kHz + 0.24f);
    glVertex3f(kHx + 0.86f, hTopY, kHz + 0.24f);
    glVertex3f(kHx + 0.86f, hTopY, kHz - 0.24f);
    glVertex3f(kHx - 0.86f, hTopY, kHz - 0.24f);

    // 12-segment yellow landing ring
    constexpr int kRing = 12;
    for (int i = 0; i < kRing; ++i) {
        const float a0 = 2.0f * kPi * static_cast<float>(i) / static_cast<float>(kRing);
        const float a1 = 2.0f * kPi * static_cast<float>(i + 1) / static_cast<float>(kRing);
        glVertex3f(kHx + 3.25f * std::cos(a0), hTopY, kHz - 3.25f * std::sin(a0));
        glVertex3f(kHx + 3.60f * std::cos(a0), hTopY, kHz - 3.60f * std::sin(a0));
        glVertex3f(kHx + 3.60f * std::cos(a1), hTopY, kHz - 3.60f * std::sin(a1));
        glVertex3f(kHx + 3.25f * std::cos(a1), hTopY, kHz - 3.25f * std::sin(a1));
    }
    glEnd();

    glColor3fv(palette::kBeaconRed);
    for (const float cx : {kHx - 4.2f, kHx + 4.2f}) {
        for (const float cz : {kHz - 3.9f, kHz + 3.9f}) {
            glPushMatrix();
            glTranslatef(cx, roofTopY + 0.14f, cz);
            glScalef(0.24f, 0.14f, 0.24f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
    }

    // 5. Tall Communications & Radar Lattice Tower + Elevated Water Tower #1 on West Roof Wing (< 32 m total).
    glPushMatrix();
    glTranslatef(-10.50f, 0.0f, -0.80f);
    drawRooftopCommsRadarTower(roofTopY);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-15.50f, roofTopY, -0.80f);
    glScalef(0.85f, 0.85f, 0.85f);
    drawWaterTower();
    glPopMatrix();

    // 6. Prominent rooftop CELLBLOCK signboard facing the Central Plaza (+z).
    glPushMatrix();
    glTranslatef(0.0f, roofTopY + kParapetH, hd - 0.14f);
    drawRooftopSign(signTexture, 11.50f, 2.10f, 0.55f);
    glPopMatrix();
}

void drawExteriorWallCutouts(const CellblockSpec& spec, int floorIndex, float wallH) {
    const float hw = spec.width * 0.5f;
    const float hd = spec.depth * 0.5f;
    const float winMinY = 0.95f;
    const float winMaxY = 2.40f;

    // Front (+z) wall: 6 wing windows + central entry + prisoner yard door [+11.6, +13.8] + visitation door [-13.8, -11.6].
    std::vector<WallOpening> frontOpenings = {
        {-15.775f, -14.225f, winMinY, winMaxY},
    };
    if (floorIndex == 0) {
        frontOpenings.push_back({-13.80f, -11.60f, 0.0f, 2.60f});
    }
    frontOpenings.push_back({-9.775f, -8.225f, winMinY, winMaxY});
    frontOpenings.push_back({-5.975f, -4.425f, winMinY, winMaxY});
    frontOpenings.push_back((floorIndex == 0) ? WallOpening{-1.42f, 1.42f, 0.0f, 2.65f}
                                              : WallOpening{-1.60f, 1.60f, 0.90f, 2.45f});
    frontOpenings.push_back({4.425f, 5.975f, winMinY, winMaxY});
    frontOpenings.push_back({8.225f, 9.775f, winMinY, winMaxY});
    if (floorIndex == 0) {
        frontOpenings.push_back({11.60f, 13.80f, 0.0f, 2.60f});
    }
    frontOpenings.push_back({14.225f, 15.775f, winMinY, winMaxY});

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, hd - kWallThick * 0.5f);
    drawWallWithOpenings(spec.width, 0.0f, wallH, kWallThick, frontOpenings, palette::kTowerCabinWall);
    glPopMatrix();

    // Back (-z) wall: 6 cell windows centered cleanly inside the 6 interior cells.
    std::vector<WallOpening> backOpenings;
    for (int i = 0; i < 6; ++i) {
        const float cx = kBackCellX[i];
        backOpenings.push_back({cx - 0.775f, cx + 0.775f, winMinY, winMaxY});
    }
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -hd + kWallThick * 0.5f);
    drawWallWithOpenings(spec.width, 0.0f, wallH, kWallThick, backOpenings, palette::kTowerCabinWall);
    glPopMatrix();

    // Side (+x and -x) walls: 2 corridor/stairwell windows per side.
    const std::vector<WallOpening> sideOpenings = {
        {-3.70f, -1.90f, winMinY, winMaxY},
        {1.90f, 3.70f, winMinY, winMaxY},
    };
    for (const float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * (hw - kWallThick * 0.5f), 0.0f, 0.0f);
        glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
        drawWallWithOpenings(spec.depth - 2.0f * kWallThick, 0.0f, wallH, kWallThick, sideOpenings,
                             palette::kTowerCabinWall);
        glPopMatrix();
    }
}

void drawFloorCellsAndBalcony(const CellblockSpec& spec, int floorIndex, float wallH) {
    const float hd = spec.depth * 0.5f;

    // 1. Floor / Balcony Structural Slab with cutout openings for both the basement stairs and upper scissor flights.
    if (floorIndex == 0) {
        // Split plinth top floor around Underground Solitary Confinement Basement stairwell [7.20, 9.20] x [1.55, 4.85].
        glColor3fv(palette::kInteriorFloor);
        auto floorStrip = [&](float x0, float x1, float z0, float z1) {
            glPushMatrix();
            glTranslatef(0.5f * (x0 + x1), 0.01f, 0.5f * (z0 + z1));
            shapes::plane(x1 - x0, z1 - z0);
            glPopMatrix();
        };
        const float fxMin = -(spec.width * 0.5f - 0.28f);
        const float fxMax = (spec.width * 0.5f - 0.28f);
        const float fzMin = -(hd - 0.28f);
        const float fzMax = (hd - 0.28f);
        floorStrip(fxMin, 7.20f, fzMin, fzMax);
        floorStrip(9.20f, fxMax, fzMin, fzMax);
        floorStrip(7.20f, 9.20f, fzMin, 1.55f);
        floorStrip(7.20f, 9.20f, 4.85f, fzMax);

        // Safety railing framing the basement downward staircase on ground floor (south z = 4.85 open to walk down!).
        glColor3fv(palette::kSteelDark);
        glBegin(GL_QUADS);
        emitSlimRail(7.16f, 0.90f, 1.52f, 7.22f, 0.96f, 4.85f);
        emitSlimRail(9.18f, 0.90f, 1.52f, 9.24f, 0.96f, 4.85f);
        emitSlimRail(7.16f, 0.90f, 1.50f, 9.24f, 0.96f, 1.56f);
        for (const float rx : {7.19f, 9.21f}) {
            emitSlimRail(rx - 0.03f, 0.0f, 1.52f, rx + 0.03f, 0.96f, 1.58f);
            emitSlimRail(rx - 0.03f, 0.0f, 4.78f, rx + 0.03f, 0.96f, 4.84f);
        }
        glEnd();
    } else {
        // Upper floor slab under cells (z in [-hd, kCellBackZ]) + catwalk balcony (z in [kCellBackZ, kBalconyFrontZ]).
        glColor3fv(palette::kConcreteDark);
        glPushMatrix();
        glTranslatef(0.0f, -kSlabH * 0.5f, 0.5f * (-hd + kBalconyFrontZ));
        glScalef(spec.width - 0.2f, kSlabH, (hd + kBalconyFrontZ) - 0.1f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        // Compact scissor staircase landings at the East stairwell:
        // Floor 1 only needs departure pad [10.8, 12.5] x [1.75, 3.75] into Flight 2 (no south stair arrival).
        // Floor 3 needs [10.8, 12.5] x [1.75, 5.75] (Flight 3 arrival at z=4.80 + Flight 4 departure at z=2.75).
        // Even floors (2, 4): U-turn landing [16.9, 18.7] x [1.75, 5.75] connecting +x flight into -x flight!
        const bool isOddFloor = (floorIndex % 2) == 1;
        if (isOddFloor) {
            const float landZ1 = (floorIndex == 1) ? 3.75f : 5.75f;
            const float landDepth = landZ1 - 1.75f;
            glPushMatrix();
            glTranslatef(11.65f, -kSlabH * 0.5f, 1.75f + landDepth * 0.5f);
            glScalef(1.70f, kSlabH, landDepth);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();

            glColor3fv(palette::kSteelDark);
            glBegin(GL_QUADS);
            emitSlimRail(10.80f, 0.92f, 1.75f, 10.86f, 0.98f, landZ1);
            emitSlimRail(10.80f, 0.46f, 1.75f, 10.86f, 0.52f, landZ1);
            emitSlimRail(10.80f, 0.92f, landZ1 - 0.05f, 12.52f, 0.98f, landZ1 + 0.01f);
            emitSlimRail(10.80f, 0.46f, landZ1 - 0.05f, 12.52f, 0.52f, landZ1 + 0.01f);
            emitSlimRail(10.80f, 0.0f, landZ1 - 0.05f, 10.86f, 0.98f, landZ1 + 0.01f);
            emitSlimRail(12.46f, 0.0f, landZ1 - 0.05f, 12.52f, 0.98f, landZ1 + 0.01f);
            glEnd();
        } else {
            glPushMatrix();
            glTranslatef(17.80f, -kSlabH * 0.5f, 3.75f);
            glScalef(1.80f, kSlabH, 4.00f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();

            glColor3fv(palette::kSteelDark);
            glBegin(GL_QUADS);
            emitSlimRail(16.90f, 0.92f, 5.70f, 18.70f, 0.98f, 5.76f);
            emitSlimRail(16.90f, 0.46f, 5.70f, 18.70f, 0.52f, 5.76f);
            emitSlimRail(16.90f, 0.0f, 5.70f, 16.96f, 0.98f, 5.76f);
            emitSlimRail(18.64f, 0.0f, 5.70f, 18.70f, 0.98f, 5.76f);
            glEnd();
        }

        // Catwalk safety guardrails along the open atrium edge (optimized slim rails).
        glColor3fv(palette::kSteelDark);
        auto drawRailSpan = [&](float rx0, float rx1) {
            if (rx1 - rx0 < 0.2f) return;
            glBegin(GL_QUADS);
            emitSlimRail(rx0, 0.92f, kBalconyFrontZ - 0.07f, rx1, 0.98f, kBalconyFrontZ - 0.01f);
            emitSlimRail(rx0, 0.46f, kBalconyFrontZ - 0.07f, rx1, 0.52f, kBalconyFrontZ - 0.01f);
            for (float px = rx0; px <= rx1 + 0.01f; px += 4.20f) {
                emitSlimRail(px - 0.025f, 0.0f, kBalconyFrontZ - 0.07f, px + 0.025f, 0.98f, kBalconyFrontZ - 0.01f);
            }
            glEnd();
        };

        if (floorIndex == 1) {
            drawRailSpan(-18.6f, -16.6f);
            drawRailSpan(-14.6f, 10.8f);
            drawRailSpan(12.5f, 18.6f);
        } else if (isOddFloor) {
            drawRailSpan(-18.6f, 10.8f);
            drawRailSpan(12.5f, 18.6f);
        } else {
            drawRailSpan(-18.6f, 16.9f);
        }
    }

    // 2. Five interior concrete dividing walls separating the 6 full-width cells.
    glColor3fv(palette::kInteriorWall);
    const float cellDepth = (hd - 0.28f) + kCellBackZ;
    const float cellCenterZ = 0.5f * (-hd + 0.28f + kCellBackZ);
    for (const float divX : {-12.48f, -6.24f, 0.0f, 6.24f, 12.48f}) {
        glPushMatrix();
        glTranslatef(divX, wallH * 0.5f, cellCenterZ);
        glScalef(0.18f, wallH, cellDepth);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 3. Front cell walls spanning the full 6.24 m per cell (0 gap to exterior side walls) + open doors + furniture.
    for (int i = 0; i < 6; ++i) {
        const float cx = kBackCellX[i];
        const std::vector<WallOpening> cellDoorOpening = {{-0.725f, 0.725f, 0.0f, 2.28f}};
        glPushMatrix();
        glTranslatef(cx, 0.0f, kCellBackZ);
        drawWallWithOpenings(kCellWidth, 0.0f, wallH, 0.16f, cellDoorOpening, palette::kInteriorWall);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(cx, 0.0f, kCellBackZ - 0.08f);
        drawOpenCellDoor(78.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(cx, 0.0f, -3.55f);
        drawPrisonCellFurniture();
        glPopMatrix();
    }

    // 4. Ground floor dayroom table in center atrium (clear of stairs & basement stairwell [7.2..9.2]).
    if (floorIndex == 0) {
        glColor3fv(palette::kConcreteLight);
        glPushMatrix();
        glTranslatef(-6.5f, 0.74f, 3.60f);
        glScalef(2.40f, 0.10f, 1.00f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
        glColor3fv(palette::kSteelDark);
        for (const float lx : {-0.85f, 0.85f}) {
            glPushMatrix();
            glTranslatef(-6.5f + lx, 0.36f, 3.60f);
            glScalef(0.14f, 0.72f, 0.70f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
    }
}

void drawUndergroundSolitaryBasement() {
    // Maximum-Security Solitary Confinement Basement spanning y in [-3.60, +0.00], x in [-11.5, +10.2].
    constexpr float kBaseY = -3.60f;
    constexpr float kWallH = 3.58f;
    constexpr float kX0 = -11.50f;
    constexpr float kX1 = 10.20f;
    constexpr float kZ0 = -6.10f;
    constexpr float kZ1 = 5.60f;

    // 1. Solid basement floor slab + surrounding concrete perimeter shell.
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.5f * (kX0 + kX1), kBaseY - 0.12f, 0.5f * (kZ0 + kZ1));
    glScalef(kX1 - kX0, 0.24f, kZ1 - kZ0);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Concrete perimeter basement walls (north, south, west, east).
    glColor3fv(palette::kConcrete);
    for (const float wz : {kZ0, kZ1}) {
        glPushMatrix();
        glTranslatef(0.5f * (kX0 + kX1), kBaseY + kWallH * 0.5f, wz);
        glScalef(kX1 - kX0, kWallH, 0.28f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float wx : {kX0, kX1}) {
        glPushMatrix();
        glTranslatef(wx, kBaseY + kWallH * 0.5f, 0.5f * (kZ0 + kZ1));
        glScalef(0.28f, kWallH, kZ1 - kZ0);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 2. Ceiling cap at y = -0.02 sealing underground wing (leaving stairwell opening [7.20..9.20] x [1.55..4.85]).
    auto ceilingSlab = [&](float x0, float x1, float z0, float z1) {
        glPushMatrix();
        glTranslatef(0.5f * (x0 + x1), -0.01f, 0.5f * (z0 + z1));
        glScalef(x1 - x0, 0.24f, z1 - z0);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    };
    glColor3fv(palette::kConcreteDark);
    ceilingSlab(kX0, 7.20f, kZ0, kZ1);
    ceilingSlab(9.20f, kX1, kZ0, kZ1);
    ceilingSlab(7.20f, 9.20f, kZ0, 1.55f);
    ceilingSlab(7.20f, 9.20f, 4.85f, kZ1);

    // 3. 4 Maximum-Security Solitary Confinement Cells along back wing (x in [-11.3, +4.7], 4.0 m wide each).
    for (int i = 0; i < 4; ++i) {
        const float cx = -9.30f + static_cast<float>(i) * 4.00f;
        if (i < 4) {
            glColor3fv(palette::kInteriorWall);
            glPushMatrix();
            glTranslatef(cx + 2.00f, kBaseY + kWallH * 0.5f, -3.20f);
            glScalef(0.20f, kWallH, 5.50f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
        // Thick solitary front wall with centered doorway opening [-0.55, +0.55] & swung steel blast door.
        glPushMatrix();
        glTranslatef(cx, kBaseY, -0.50f);
        drawWallWithOpenings(4.00f, 0.0f, kWallH, 0.24f, {{-0.55f, 0.55f, 0.0f, 2.22f}}, palette::kInteriorWall);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(cx - 0.55f, kBaseY, -0.62f);
        glRotatef(68.0f, 0.0f, 1.0f, 0.0f);
        glColor3fv(palette::kSteelDark);
        glPushMatrix();
        glTranslatef(0.54f, 1.10f, 0.0f);
        glScalef(1.08f, 2.20f, 0.08f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
        glPopMatrix();

        // Solitary cell concrete sleeping slab.
        glColor3fv(palette::kConcreteLight);
        glPushMatrix();
        glTranslatef(cx - 0.85f, kBaseY + 0.24f, -4.40f);
        glScalef(1.85f, 0.48f, 0.90f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 4. Basement guard control station & concrete stairs rising from y = -3.60 (z = 1.55) to Ground y = +0.50 (z = 4.85).
    glPushMatrix();
    glTranslatef(5.80f, kBaseY, 0.20f);
    drawOfficeDeskSet(1.60f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(8.20f, 0.0f, 0.0f);
    drawInteriorStaircase(2.00f, kBaseY, 1.55f, kPlinthH, 4.85f, 12, true);
    glPopMatrix();
}

}  // namespace

void drawCellblockFloor(const CellblockSpec& spec, int floorIndex) {
    const float wallH = spec.floorHeight - kSlabH;
    const float hw = spec.width * 0.5f;
    const float hd = spec.depth * 0.5f;

    // 1. Cutout exterior masonry shell (full floorHeight seals any horizontal seam between tiers).
    drawExteriorWallCutouts(spec, floorIndex, spec.floorHeight);

    glColor3fv(palette::kConcreteDark);
    for (const float sz : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, wallH + kSlabH * 0.5f, sz * (hd + 0.14f));
        glScalef(spec.width + 0.56f, kSlabH, 0.24f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float sx : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(sx * (hw + 0.14f), wallH + kSlabH * 0.5f, 0.0f);
        glScalef(0.24f, kSlabH, spec.depth + 0.56f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 2. Interior cell rows, open cell doors, balconies, and furniture.
    drawFloorCellsAndBalcony(spec, floorIndex, wallH);

    // 3. Level 3 (Leaf nodes): Opaque barred window frames placed in this floor's local frame.
    const float winMidY = 0.5f * (0.95f + 2.40f);
    const float winH = 2.40f - 0.95f;
    const float frontZ = hd - kWallThick * 0.5f;
    const float sideX = hw - kWallThick * 0.5f;

    for (const float wx : kFrontWinX) {
        glPushMatrix();
        glTranslatef(wx, winMidY, frontZ);
        drawBarredWindowFrame(1.55f, winH, 2, true);
        glPopMatrix();
    }
    if (floorIndex > 0) {
        glPushMatrix();
        glTranslatef(0.0f, winMidY, frontZ);
        drawBarredWindowFrame(3.20f, 1.55f, 4, true);
        glPopMatrix();
    }

    for (const float wx : kBackCellX) {
        glPushMatrix();
        glTranslatef(wx, winMidY, -frontZ);
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        drawBarredWindowFrame(1.55f, winH, 2, true);
        glPopMatrix();
    }

    for (const float side : {-1.0f, 1.0f}) {
        for (const float wz : {-2.8f, 2.8f}) {
            glPushMatrix();
            glTranslatef(side * sideX, winMidY, wz);
            glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
            drawBarredWindowFrame(1.80f, winH, 2, true);
            glPopMatrix();
        }
    }
}

void drawCellblock(const CellblockSpec& spec, unsigned int signTexture) {
    // Level 1 (Root): Cellblock local coordinate frame.
    glPushMatrix();
    glTranslatef(spec.x, 0.0f, spec.z);
    glRotatef(spec.yawDeg, 0.0f, 1.0f, 0.0f);

    const float hw = spec.width * 0.5f;
    const float hd = spec.depth * 0.5f;
    const float totalStoriesH = static_cast<float>(spec.floors) * spec.floorHeight;

    // 1. Concrete foundation plinth split around the basement stairwell [7.20, 9.20] x [1.55, 4.85].
    glColor3fv(palette::kConcreteDark);
    auto plinthSlab = [&](float x0, float x1, float z0, float z1) {
        glPushMatrix();
        glTranslatef(0.5f * (x0 + x1), kPlinthH * 0.5f, 0.5f * (z0 + z1));
        glScalef(x1 - x0, kPlinthH, z1 - z0);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    };
    const float px0 = -(hw + 0.30f), px1 = hw + 0.30f;
    const float pz0 = -(hd + 0.30f), pz1 = hd + 0.30f;
    plinthSlab(px0, 7.20f, pz0, pz1);
    plinthSlab(9.20f, px1, pz0, pz1);
    plinthSlab(7.20f, 9.20f, pz0, 1.55f);
    plinthSlab(7.20f, 9.20f, 4.85f, pz1);

    // 2. Four full-height reinforced concrete corner buttresses.
    glColor3fv(palette::kConcrete);
    for (const float sx : {-1.0f, 1.0f}) {
        for (const float sz : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(sx * (hw - 0.25f), kPlinthH + totalStoriesH * 0.5f, sz * (hd - 0.25f));
            glScalef(0.90f, totalStoriesH, 0.90f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
    }

    // 3. Level 2 (Child nodes): 5 stacked tiers positioned strictly relative to the Cellblock frame.
    for (int f = 0; f < spec.floors; ++f) {
        glPushMatrix();
        glTranslatef(0.0f, kPlinthH + static_cast<float>(f) * spec.floorHeight, 0.0f);
        drawCellblockFloor(spec, f);
        glPopMatrix();
    }

    // 4. Walkable 5-story staircase system (West base stair 0->1 + East Scissor Staircase 1->2->3->4->Roof):
    // Flight 1 (Floor 0->1): Centered at x = -15.60, z = +4.85 to +1.75.
    glPushMatrix();
    glTranslatef(-15.60f, 0.0f, 0.0f);
    drawInteriorStaircase(2.00f, kPlinthH, 4.85f, kPlinthH + spec.floorHeight, 1.75f, 11, true);
    glPopMatrix();

    // East Scissor Switchback Flights:
    // Flights 2 (1->2) & 4 (3->4): climb +x at z = 2.75 from x = +12.50 to +16.90.
    // Flights 3 (2->3) & 5 (4->Roof): climb -x at z = 4.80 from x = +16.90 to +12.50.
    for (int f = 1; f < spec.floors; ++f) {
        const float yLo = kPlinthH + static_cast<float>(f) * spec.floorHeight;
        const float yHi = kPlinthH + static_cast<float>(f + 1) * spec.floorHeight;
        const bool forwardEast = (f % 2) == 1;
        glPushMatrix();
        if (forwardEast) {
            glTranslatef(12.50f, 0.0f, 2.75f);
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        } else {
            glTranslatef(16.90f, 0.0f, 4.80f);
            glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
        }
        drawInteriorStaircase(1.90f, yLo, 0.0f, yHi, 4.40f, 11, true);
        glPopMatrix();
    }

    // 5. Underground Solitary Confinement Basement (-3.60 m to 0.50 m).
    drawUndergroundSolitaryBasement();

    // 6. Open sally-port security entrance vestibule and walkable rooftop helipad + 32 m radar spire.
    drawCentralEntrancePortal(hd);
    drawCellblockRoof(spec, kPlinthH + totalStoriesH, signTexture);

    glPopMatrix();
}

void drawCellblockGlass(const CellblockSpec& spec) {
    const float hw = spec.width * 0.5f;
    const float hd = spec.depth * 0.5f;
    const float frontZ = hd - kWallThick * 0.5f;
    const float sideX = hw - kWallThick * 0.5f;
    const float winMidY = 0.5f * (0.95f + 2.40f);
    const float winH = 2.40f - 0.95f;

    glPushMatrix();
    glTranslatef(spec.x, 0.0f, spec.z);
    glRotatef(spec.yawDeg, 0.0f, 1.0f, 0.0f);

    for (int f = 0; f < spec.floors; ++f) {
        const float floorY = kPlinthH + static_cast<float>(f) * spec.floorHeight;
        glPushMatrix();
        glTranslatef(0.0f, floorY, 0.0f);

        for (const float wx : kFrontWinX) {
            glPushMatrix();
            glTranslatef(wx, winMidY, frontZ);
            drawWindowGlassPane(1.55f, winH);
            glPopMatrix();
        }
        if (f > 0) {
            glPushMatrix();
            glTranslatef(0.0f, winMidY, frontZ);
            drawWindowGlassPane(3.20f, 1.55f);
            glPopMatrix();
        }
        for (const float wx : kBackCellX) {
            glPushMatrix();
            glTranslatef(wx, winMidY, -frontZ);
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            drawWindowGlassPane(1.55f, winH);
            glPopMatrix();
        }
        for (const float side : {-1.0f, 1.0f}) {
            for (const float wz : {-2.8f, 2.8f}) {
                glPushMatrix();
                glTranslatef(side * sideX, winMidY, wz);
                glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
                drawWindowGlassPane(1.80f, winH);
                glPopMatrix();
            }
        }

        glPopMatrix();
    }

    glPopMatrix();
}

}  // namespace team24
