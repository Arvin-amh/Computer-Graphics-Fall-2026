#include "AdminBuilding.h"

#include <citylab/CityLab.h>

#include "BuildingShared.h"
#include "Courtyard.h"
#include "Signboard.h"

namespace team24 {
namespace {

using namespace citylab;

constexpr float kAdminW = 16.0f;
constexpr float kAdminD = 11.0f;
constexpr float kWallThick = 0.26f;
constexpr float kPlinthH = 0.60f;
constexpr float kFloor1H = 3.50f;
constexpr float kBeltH = 0.28f;
constexpr float kFloor2H = 3.30f;
constexpr float kFloor2BaseY = kPlinthH + kFloor1H + kBeltH;  // 4.38 m

void drawAdminWallShell(float baseY, float wallH, bool isGroundFloor) {
    const float hw = kAdminW * 0.5f;
    const float hd = kAdminD * 0.5f;
    const float winMinY = isGroundFloor ? 0.95f : 0.85f;
    const float winMaxY = isGroundFloor ? 2.70f : 2.55f;

    // Front (+z) wall: 4 side windows + central open doorway (ground) or central window (2nd floor).
    std::vector<WallOpening> frontOpenings = {
        {-6.45f, -4.95f, winMinY, winMaxY},
        {-4.25f, -2.75f, winMinY, winMaxY},
        isGroundFloor ? WallOpening{-0.85f, 0.85f, 0.0f, 2.46f}
                      : WallOpening{-1.00f, 1.00f, winMinY, winMaxY},
        {2.75f, 4.25f, winMinY, winMaxY},
        {4.95f, 6.45f, winMinY, winMaxY},
    };
    glPushMatrix();
    glTranslatef(0.0f, baseY, hd - kWallThick * 0.5f);
    drawWallWithOpenings(kAdminW, 0.0f, wallH, kWallThick, frontOpenings, palette::kWallBeige);
    glPopMatrix();

    // Back (-z) wall (rotated 180 deg so wall-local x = -adminX):
    // 5 windows on upper floor; on ground floor, slot [-7.05, -5.25] (admin x in [5.25, 7.05])
    // becomes the dedicated Prisoner Visitation Entrance Doorway straight into the inmate side!
    std::vector<WallOpening> backOpenings;
    if (isGroundFloor) {
        backOpenings.push_back({-7.05f, -5.25f, 0.0f, 2.50f});
    } else {
        backOpenings.push_back({-6.75f, -5.25f, winMinY, winMaxY});
    }
    backOpenings.push_back({-3.75f, -2.25f, winMinY, winMaxY});
    backOpenings.push_back({-0.75f, 0.75f, winMinY, winMaxY});
    backOpenings.push_back({2.25f, 3.75f, winMinY, winMaxY});
    backOpenings.push_back({5.25f, 6.75f, winMinY, winMaxY});
    glPushMatrix();
    glTranslatef(0.0f, baseY, -hd + kWallThick * 0.5f);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    drawWallWithOpenings(kAdminW, 0.0f, wallH, kWallThick, backOpenings, palette::kWallBeige);
    glPopMatrix();

    // Side (+x / -x) walls: 2 windows each.
    const std::vector<WallOpening> sideOpenings = {
        {-3.30f, -1.90f, winMinY, winMaxY},
        {1.90f, 3.30f, winMinY, winMaxY},
    };
    for (const float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * (hw - kWallThick * 0.5f), baseY, 0.0f);
        glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
        drawWallWithOpenings(kAdminD - 2.0f * kWallThick, 0.0f, wallH, kWallThick, sideOpenings, palette::kWallBeige);
        glPopMatrix();
    }
}

void drawAdminWindowFrames(float baseY, bool isGroundFloor) {
    const float frontZ = kAdminD * 0.5f - kWallThick * 0.5f;
    const float sideX = kAdminW * 0.5f - kWallThick * 0.5f;
    const float winMinY = isGroundFloor ? 0.95f : 0.85f;
    const float winMaxY = isGroundFloor ? 2.70f : 2.55f;
    const float winMidY = baseY + 0.5f * (winMinY + winMaxY);
    const float winH = winMaxY - winMinY;

    constexpr float kFrontOffsets[4] = {-5.7f, -3.5f, 3.5f, 5.7f};
    for (const float wx : kFrontOffsets) {
        glPushMatrix();
        glTranslatef(wx, winMidY, frontZ);
        drawBarredWindowFrame(1.50f, winH, 2, true);
        glPopMatrix();
    }
    if (!isGroundFloor) {
        glPushMatrix();
        glTranslatef(0.0f, winMidY, frontZ);
        drawBarredWindowFrame(2.00f, winH, 3, true);
        glPopMatrix();
    }

    for (int i = -2; i <= 2; ++i) {
        if (isGroundFloor && i == 2) continue;  // Replaced by Prisoner Visitation Doorway at x in [5.25, 7.05]
        glPushMatrix();
        glTranslatef(static_cast<float>(i) * 3.0f, winMidY, -frontZ);
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        drawBarredWindowFrame(1.50f, winH, 2, true);
        glPopMatrix();
    }

    for (const float side : {-1.0f, 1.0f}) {
        for (const float wz : {-2.6f, 2.6f}) {
            glPushMatrix();
            glTranslatef(side * sideX, winMidY, wz);
            glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
            drawBarredWindowFrame(1.40f, winH, 2, true);
            glPopMatrix();
        }
    }
}

void drawVisitationTelephone() {
    // Wall-mounted steel intercom housing + vertical cradle + classic handset & hanging cord.
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glScalef(0.06f, 0.24f, 0.16f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Handset grip & ear/mouth cups mounted on the cradle.
    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(0.055f, 0.01f, 0.0f);
    glScalef(0.045f, 0.22f, 0.055f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    for (const float ey : {-0.09f, 0.09f}) {
        glPushMatrix();
        glTranslatef(0.032f, ey, 0.0f);
        glScalef(0.06f, 0.065f, 0.065f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Coiled cord hanging from housing down toward counter.
    glPushMatrix();
    glTranslatef(0.02f, -0.22f, 0.0f);
    glScalef(0.022f, 0.22f, 0.022f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawAdminInteriors() {
    // 1. Ground floor tiled interior surface.
    glColor3fv(palette::kInteriorFloor);
    glPushMatrix();
    glTranslatef(0.0f, kPlinthH + 0.01f, 0.0f);
    shapes::plane(kAdminW - 0.5f, kAdminD - 0.5f);
    glPopMatrix();

    // 2. Interior ground floor partition wall at x = +1.40 m separating Reception from Visitation Hall,
    // with a wide open archway z in [-1.3, +1.3].
    const std::vector<WallOpening> archway = {{-1.30f, 1.30f, 0.0f, 2.50f}};
    glPushMatrix();
    glTranslatef(1.40f, kPlinthH, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawWallWithOpenings(kAdminD - 0.6f, 0.0f, kFloor1H, 0.20f, archway, palette::kInteriorWall);
    glPopMatrix();

    // 3. Reception desk & visitor waiting bench in the west lobby.
    glPushMatrix();
    glTranslatef(-1.40f, kPlinthH, -1.60f);
    drawOfficeDeskSet(2.40f);
    glPopMatrix();

    // Waiting bench against front-left interior wall.
    glColor3fv(palette::kDeskWood);
    glPushMatrix();
    glTranslatef(-3.20f, kPlinthH + 0.44f, 4.45f);
    glScalef(2.20f, 0.08f, 0.45f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
    glColor3fv(palette::kSteelDark);
    for (const float lx : {-4.10f, -2.30f}) {
        glPushMatrix();
        glTranslatef(lx, kPlinthH + 0.20f, 4.45f);
        glScalef(0.12f, 0.40f, 0.36f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 4. Visitation Hall (east wing, x in [+1.6, +7.74]):
    // Full wall-to-wall (z in [-5.24, +5.24]) and floor-to-ceiling sealed barrier + 3 booths + 6 phones!
    constexpr float kDivX = 4.60f;
    constexpr float kRoomSpanZ = kAdminD - 2.0f * kWallThick;  // 10.48 m wall-to-wall
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(kDivX, kPlinthH + 0.45f, 0.0f);
    glScalef(0.58f, 0.90f, kRoomSpanZ);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kDeskWood);
    glPushMatrix();
    glTranslatef(kDivX, kPlinthH + 0.93f, 0.0f);
    glScalef(1.06f, 0.08f, kRoomSpanZ);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Solid upper transom bulkhead sealing counter/glass gap all the way up to ceiling (y = 2.35..3.50 m).
    glColor3fv(palette::kInteriorWall);
    glPushMatrix();
    glTranslatef(kDivX, kPlinthH + 2.925f, 0.0f);
    glScalef(0.20f, 1.15f, kRoomSpanZ);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Horizontal steel window sills/headers framing the 3 center booths.
    glColor3fv(palette::kSteelDark);
    for (const float ry : {0.985f, 2.35f}) {
        glPushMatrix();
        glTranslatef(kDivX, kPlinthH + ry, 0.0f);
        glScalef(0.16f, 0.06f, 6.08f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Solid wall-to-wall end panels sealing outer gaps [-5.24, -3.00] and [+3.00, +5.24].
    glColor3fv(palette::kInteriorWall);
    for (const float ez : {-4.12f, 4.12f}) {
        glPushMatrix();
        glTranslatef(kDivX, kPlinthH + 1.66f, ez);
        glScalef(0.20f, 1.38f, 2.24f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 4 booth privacy dividers between booths at z = -3, -1, +1, +3 (extending counter-to-header).
    glColor3fv(palette::kSteelDark);
    for (int i = 0; i < 4; ++i) {
        const float bz = -3.00f + static_cast<float>(i) * 2.00f;
        glPushMatrix();
        glTranslatef(kDivX, kPlinthH + 1.675f, bz);
        glScalef(1.06f, 1.41f, 0.06f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 3 visitor stools + 3 inmate stools + 6 visitation telephones (one on each side per booth).
    for (int b = 0; b < 3; ++b) {
        const float bz = -2.00f + static_cast<float>(b) * 2.00f;
        for (const float sx : {3.65f, 5.55f}) {
            glColor3fv(palette::kSteelDark);
            glPushMatrix();
            glTranslatef(sx, kPlinthH + 0.24f, bz);
            glScalef(0.12f, 0.48f, 0.12f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
            glColor3fv(palette::kChairFabric);
            glPushMatrix();
            glTranslatef(sx, kPlinthH + 0.51f, bz);
            shapes::cylinder(0.20f, 0.06f, 8, true);
            glPopMatrix();
        }
        // Visitor side telephone (faces -x) and Inmate side telephone (faces +x).
        glPushMatrix();
        glTranslatef(kDivX - 0.10f, kPlinthH + 1.36f, bz + 0.56f);
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        drawVisitationTelephone();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(kDivX + 0.10f, kPlinthH + 1.36f, bz + 0.56f);
        drawVisitationTelephone();
        glPopMatrix();
    }

    // Steel frame & open inmate door at the dedicated back (-z) Prisoner Visitation Entrance (x in [5.25, 7.05]).
    glColor3fv(palette::kSteelDark);
    for (const float dx : {5.25f, 7.05f}) {
        glPushMatrix();
        glTranslatef(dx, kPlinthH + 1.25f, -kAdminD * 0.5f + kWallThick * 0.5f);
        glScalef(0.10f, 2.50f, kWallThick + 0.06f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(6.15f, kPlinthH + 2.50f, -kAdminD * 0.5f + kWallThick * 0.5f);
    glScalef(1.90f, 0.10f, kWallThick + 0.06f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
    // Swung-open inmate visitation steel door anchored at x = 7.00, swung +78 deg inward into inmate room.
    glPushMatrix();
    glTranslatef(7.00f, kPlinthH + 1.22f, -kAdminD * 0.5f + kWallThick);
    glRotatef(78.0f, 0.0f, 1.0f, 0.0f);
    glTranslatef(-0.75f, 0.0f, 0.0f);
    glScalef(1.50f, 2.40f, 0.07f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 5. Walkable 13-step interior staircase rising along x = -5.80 from z = +1.8 up to 2nd floor at z = -3.8.
    glPushMatrix();
    glTranslatef(-5.80f, 0.0f, 0.0f);
    drawInteriorStaircase(1.80f, kPlinthH, 1.80f, kFloor2BaseY, -3.80f, 13);
    glPopMatrix();

    // 6. Second Floor Slab with stairwell opening x in [-6.80, -4.80], z in [-3.80, +1.80].
    const float slabY = kPlinthH + kFloor1H + kBeltH * 0.5f;
    glColor3fv(palette::kConcreteDark);
    auto slabBox = [&](float x0, float x1, float z0, float z1) {
        glPushMatrix();
        glTranslatef(0.5f * (x0 + x1), slabY, 0.5f * (z0 + z1));
        glScalef(x1 - x0, kBeltH, z1 - z0);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    };
    slabBox(-8.18f, -6.80f, -5.68f, 5.68f);  // West edge strip (proud of corner pilasters)
    slabBox(-4.80f, 8.18f, -5.68f, 5.68f);   // Main right floor slab
    slabBox(-6.80f, -4.80f, -5.68f, -3.80f); // Top landing behind stairs
    slabBox(-6.80f, -4.80f, 1.80f, 5.68f);   // Floor in front of stairs

    // 2nd floor stairwell safety guardrail.
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(-4.76f, kFloor2BaseY + 0.50f, -1.00f);
    glScalef(0.06f, 1.00f, 5.64f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(-5.80f, kFloor2BaseY + 0.50f, 1.84f);
    glScalef(2.08f, 1.00f, 0.06f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 7. Second Floor Interior Furniture: Warden's Desk + Filing Cabinets + Staff Conference Table.
    glPushMatrix();
    glTranslatef(4.80f, kFloor2BaseY, -2.50f);
    drawOfficeDeskSet(2.20f);
    glPopMatrix();

    // Filing cabinets along +x upper wall.
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(7.25f, kFloor2BaseY + 0.95f, 0.0f);
    glScalef(0.56f, 1.90f, 3.20f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Staff conference table & 4 chairs in center hall.
    glColor3fv(palette::kDeskWood);
    glPushMatrix();
    glTranslatef(-0.50f, kFloor2BaseY + 0.74f, 0.20f);
    glScalef(2.60f, 0.08f, 1.30f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
    glColor3fv(palette::kSteelDark);
    for (const float lx : {-1.45f, 0.45f}) {
        glPushMatrix();
        glTranslatef(lx, kFloor2BaseY + 0.35f, 0.20f);
        glScalef(0.14f, 0.70f, 0.90f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    glColor3fv(palette::kChairFabric);
    for (const float cz : {-0.75f, 1.15f}) {
        for (const float cx : {-1.10f, 0.10f}) {
            glPushMatrix();
            glTranslatef(cx, kFloor2BaseY + 0.44f, cz);
            glScalef(0.45f, 0.08f, 0.45f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
    }
}

void drawEntrancePortico(float doorAngleDeg) {
    const float frontZ = kAdminD * 0.5f;

    // 1. Hand-made closed 18-face stepped concrete porch rising from y = 0 to y = 0.60 m.
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, frontZ);
    drawSteppedPorch(4.80f, 4, 0.15f, 0.38f, 1.60f);
    glPopMatrix();

    // 2. Two concrete/steel portico columns supporting the entrance canopy.
    glColor3fv(palette::kConcreteDark);
    for (const float sx : {-2.05f, 2.05f}) {
        glPushMatrix();
        glTranslatef(sx, kPlinthH + 1.65f, frontZ + 1.30f);
        glScalef(0.32f, 3.30f, 0.32f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 3. Entrance portico canopy slab and fascia trim.
    glColor3fv(palette::kTowerRoof);
    glPushMatrix();
    glTranslatef(0.0f, kPlinthH + 3.44f, frontZ + 0.90f);
    glScalef(5.20f, 0.28f, 2.00f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 4. Open doorway surround frame (no backing box blocking entry!).
    glColor3fv(palette::kSteelDark);
    for (const float sx : {-0.88f, 0.88f}) {
        glPushMatrix();
        glTranslatef(sx, kPlinthH + 1.24f, frontZ - 0.08f);
        glScalef(0.10f, 2.48f, 0.32f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(0.0f, kPlinthH + 2.46f, frontZ - 0.08f);
    glScalef(1.86f, 0.10f, 0.32f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 5. Pivoted entrance door swung wide open outward onto the porch landing.
    glPushMatrix();
    glTranslatef(0.0f, kPlinthH, frontZ + 0.02f);
    drawPivotedEntryDoor(-doorAngleDeg);
    glPopMatrix();
}

}  // namespace

void drawSteppedPorch(float width, int stepCount, float stepRise, float stepRun, float landingDepth) {
    const float hw = width * 0.5f;
    const float totalTopY = static_cast<float>(stepCount) * stepRise;
    const float totalDepth = landingDepth + static_cast<float>(stepCount) * stepRun;

    glColor3fv(palette::kConcrete);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);

    glVertex3f(-hw, 0.0f, 0.0f);
    glVertex3f(hw, 0.0f, 0.0f);
    glVertex3f(hw, 0.0f, totalDepth);
    glVertex3f(-hw, 0.0f, totalDepth);

    glVertex3f(hw, 0.0f, 0.0f);
    glVertex3f(-hw, 0.0f, 0.0f);
    glVertex3f(-hw, totalTopY, 0.0f);
    glVertex3f(hw, totalTopY, 0.0f);

    for (int i = 0; i < stepCount; ++i) {
        const float yPrev = static_cast<float>(i) * stepRise;
        const float yTop = static_cast<float>(i + 1) * stepRise;
        const float zFront = totalDepth - static_cast<float>(i) * stepRun;
        const float zBack = (i == stepCount - 1) ? 0.0f : (zFront - stepRun);

        glVertex3f(-hw, yPrev, zFront);
        glVertex3f(hw, yPrev, zFront);
        glVertex3f(hw, yTop, zFront);
        glVertex3f(-hw, yTop, zFront);

        glVertex3f(-hw, yTop, zFront);
        glVertex3f(hw, yTop, zFront);
        glVertex3f(hw, yTop, zBack);
        glVertex3f(-hw, yTop, zBack);

        glVertex3f(hw, 0.0f, zFront);
        glVertex3f(hw, 0.0f, zBack);
        glVertex3f(hw, yTop, zBack);
        glVertex3f(hw, yTop, zFront);

        glVertex3f(-hw, 0.0f, zBack);
        glVertex3f(-hw, 0.0f, zFront);
        glVertex3f(-hw, yTop, zFront);
        glVertex3f(-hw, yTop, zBack);
    }

    glEnd();
}

void drawPivotedEntryDoor(float doorAngleDeg) {
    constexpr float kDoorW = 1.60f;
    constexpr float kDoorH = 2.36f;
    constexpr float kDoorThick = 0.08f;

    constexpr float px = -kDoorW * 0.5f;
    constexpr float py = 0.0f;
    constexpr float pz = 0.0f;

    // Section 3 (Pivot Rotation #2): Rotate door leaf wide open around vertical hinge edge p.
    glPushMatrix();
    glTranslatef(px, py, pz);                  // T(p)
    glRotatef(doorAngleDeg, 0.0f, 1.0f, 0.0f); // R
    glTranslatef(-px, -py, -pz);               // T(-p)

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, kDoorH * 0.5f, 0.0f);
    glScalef(kDoorW, kDoorH, kDoorThick);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kTowerGlass);
    glPushMatrix();
    glTranslatef(0.0f, 1.60f, 0.0f);
    glScalef(0.64f, 0.72f, kDoorThick + 0.02f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kBarbedWire);
    glPushMatrix();
    glTranslatef(0.60f, 1.08f, kDoorThick * 0.5f + 0.04f);
    glScalef(0.05f, 0.36f, 0.06f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPopMatrix();
}

void drawAdminBuilding(const AdminBuildingSpec& spec, unsigned int signTexture) {
    glPushMatrix();
    glTranslatef(spec.x, 0.0f, spec.z);
    glRotatef(spec.yawDeg, 0.0f, 1.0f, 0.0f);

    // 1. Concrete foundation plinth.
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, kPlinthH * 0.5f, 0.0f);
    glScalef(kAdminW + 0.30f, kPlinthH, kAdminD + 0.30f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 2. Cutout exterior walls on Ground Floor and 2nd Floor.
    drawAdminWallShell(kPlinthH, kFloor1H, true);
    drawAdminWallShell(kFloor2BaseY, kFloor2H, false);

    // 3. Four corner architectural pilasters.
    const float wallTotalH = kFloor1H + kBeltH + kFloor2H;
    glColor3fv(palette::kConcrete);
    for (const float sx : {-1.0f, 1.0f}) {
        for (const float sz : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(sx * (kAdminW * 0.5f - 0.15f), kPlinthH + wallTotalH * 0.5f, sz * (kAdminD * 0.5f - 0.15f));
            glScalef(0.52f, wallTotalH, 0.52f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
    }

    // 4. Roof deck, perimeter parapet walls, rooftop mechanical units, and ADMINISTRATION signboard.
    const float roofY = kFloor2BaseY + kFloor2H;
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, roofY + 0.10f, 0.0f);
    glScalef(kAdminW + 0.40f, 0.20f, kAdminD + 0.40f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    constexpr float kParapetH = 0.52f;
    glColor3fv(palette::kWallBeige);
    for (const float sz : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, roofY + 0.20f + kParapetH * 0.5f, sz * (kAdminD * 0.5f - 0.12f));
        glScalef(kAdminW + 0.10f, kParapetH, 0.26f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float sx : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(sx * (kAdminW * 0.5f - 0.12f), roofY + 0.20f + kParapetH * 0.5f, 0.0f);
        glScalef(0.26f, kParapetH, kAdminD - 0.30f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    glColor3fv(palette::kConcreteLight);
    glPushMatrix();
    glTranslatef(-3.2f, roofY + 0.65f, -1.5f);
    glScalef(3.4f, 0.90f, 2.6f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(3.8f, roofY + 0.50f, -1.6f);
    glScalef(1.8f, 0.60f, 1.6f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Rooftop ADMINISTRATION signboard above front parapet facing the Central Plaza.
    glPushMatrix();
    glTranslatef(0.0f, roofY + 0.20f + kParapetH, kAdminD * 0.5f - 0.15f);
    drawRooftopSign(signTexture, 8.60f, 1.55f, 0.45f);
    glPopMatrix();

    // Elevated Checkered Water Tower #2 mounted cleanly on the Admin Building roof deck.
    glPushMatrix();
    glTranslatef(4.10f, roofY + 0.20f, 1.85f);
    glScalef(0.72f, 0.72f, 0.72f);
    drawWaterTower();
    glPopMatrix();

    // 5. Opaque barred window frames, walkable interiors, and entrance portico.
    drawAdminWindowFrames(kPlinthH, true);
    drawAdminWindowFrames(kFloor2BaseY, false);
    drawAdminInteriors();
    drawEntrancePortico(spec.doorAngleDeg);

    glPopMatrix();
}

void drawAdminBuildingGlass(const AdminBuildingSpec& spec) {
    const float frontZ = kAdminD * 0.5f - kWallThick * 0.5f;
    const float sideX = kAdminW * 0.5f - kWallThick * 0.5f;

    glPushMatrix();
    glTranslatef(spec.x, 0.0f, spec.z);
    glRotatef(spec.yawDeg, 0.0f, 1.0f, 0.0f);

    auto drawFloorGlass = [&](float baseY, bool isGroundFloor) {
        const float winMinY = isGroundFloor ? 0.95f : 0.85f;
        const float winMaxY = isGroundFloor ? 2.70f : 2.55f;
        const float winMidY = baseY + 0.5f * (winMinY + winMaxY);
        const float winH = winMaxY - winMinY;

        constexpr float kFrontOffsets[4] = {-5.7f, -3.5f, 3.5f, 5.7f};
        for (const float wx : kFrontOffsets) {
            glPushMatrix();
            glTranslatef(wx, winMidY, frontZ);
            drawWindowGlassPane(1.50f, winH);
            glPopMatrix();
        }
        if (!isGroundFloor) {
            glPushMatrix();
            glTranslatef(0.0f, winMidY, frontZ);
            drawWindowGlassPane(2.00f, winH);
            glPopMatrix();
        }
        for (int i = -2; i <= 2; ++i) {
            if (isGroundFloor && i == 2) continue;
            glPushMatrix();
            glTranslatef(static_cast<float>(i) * 3.0f, winMidY, -frontZ);
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            drawWindowGlassPane(1.50f, winH);
            glPopMatrix();
        }
        for (const float side : {-1.0f, 1.0f}) {
            for (const float wz : {-2.6f, 2.6f}) {
                glPushMatrix();
                glTranslatef(side * sideX, winMidY, wz);
                glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
                drawWindowGlassPane(1.40f, winH);
                glPopMatrix();
            }
        }
    };

    drawFloorGlass(kPlinthH, true);
    drawFloorGlass(kFloor2BaseY, false);

    // Visitation room sealed floor-to-header transparent security glass across all 3 booths.
    glPushMatrix();
    glTranslatef(4.60f, kPlinthH + 1.665f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawWindowGlassPane(6.00f, 1.37f);
    glPopMatrix();

    glPopMatrix();
}

}  // namespace team24
