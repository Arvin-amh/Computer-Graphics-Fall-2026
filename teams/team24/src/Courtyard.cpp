#include "Courtyard.h"

#include <algorithm>
#include <cmath>

#include <citylab/CityLab.h>

namespace team24 {
namespace {

using namespace citylab;

// Draws a compact 3-sided strut beam segment between p0 and p1 (18 verts).
void drawBeamBetween(const glm::vec3& p0, const glm::vec3& p1, float halfThick) {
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
    glVertex3f(-halfThick, -hl, halfThick);  glVertex3f(halfThick, -hl, halfThick);
    glVertex3f(halfThick, hl, halfThick);   glVertex3f(-halfThick, hl, halfThick);
    glVertex3f(halfThick, -hl, halfThick);  glVertex3f(0.0f, -hl, -halfThick);
    glVertex3f(0.0f, hl, -halfThick);       glVertex3f(halfThick, hl, halfThick);
    glVertex3f(0.0f, -hl, -halfThick);      glVertex3f(-halfThick, -hl, halfThick);
    glVertex3f(-halfThick, hl, halfThick);  glVertex3f(0.0f, hl, -halfThick);
    glEnd();
    glPopMatrix();
}

void drawLineQuad(float cx, float y, float cz, float w, float d) {
    glPushMatrix();
    glTranslatef(cx, y, cz);
    shapes::plane(w, d);
    glPopMatrix();
}

void emitTriBar(float x, float y0, float y1, float halfW) {
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(x - halfW, y0, halfW);
    glVertex3f(x + halfW, y0, halfW);
    glVertex3f(x + halfW, y1, halfW);
    glVertex3f(x - halfW, y1, halfW);

    glNormal3f(0.86f, 0.0f, -0.5f);
    glVertex3f(x + halfW, y0, halfW);
    glVertex3f(x, y0, -halfW);
    glVertex3f(x, y1, -halfW);
    glVertex3f(x + halfW, y1, halfW);

    glNormal3f(-0.86f, 0.0f, -0.5f);
    glVertex3f(x, y0, -halfW);
    glVertex3f(x - halfW, y0, halfW);
    glVertex3f(x - halfW, y1, halfW);
    glVertex3f(x, y1, -halfW);
}

// Draws a 3.2 m interior yard security fence run between (x0, z0) and (x1, z1).
void drawYardFenceRun(float x0, float z0, float x1, float z1, float picketSpacing = 3.20f) {
    const float dx = x1 - x0;
    const float dz = z1 - z0;
    const float len = std::sqrt(dx * dx + dz * dz);
    if (len < 0.2f) return;
    const float yawDeg = std::atan2(-dz, dx) * (180.0f / kPi);

    glPushMatrix();
    glTranslatef(x0, 0.0f, z0);
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);

    // Concrete footing curb.
    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(len * 0.5f, 0.12f, 0.0f);
    glScalef(len, 0.24f, 0.24f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 2 horizontal slim 3-sided steel rails (bottom & top -> saves ~700 verts).
    glColor3fv(palette::kSteelDark);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (const float ry : {0.34f, 3.16f}) {
        glVertex3f(0.0f, ry + 0.03f, 0.035f); glVertex3f(len, ry + 0.03f, 0.035f);
        glVertex3f(len, ry + 0.03f, -0.035f); glVertex3f(0.0f, ry + 0.03f, -0.035f);
        glVertex3f(0.0f, ry - 0.03f, 0.035f); glVertex3f(len, ry - 0.03f, 0.035f);
        glVertex3f(len, ry + 0.03f, 0.035f); glVertex3f(0.0f, ry + 0.03f, 0.035f);
        glVertex3f(len, ry - 0.03f, -0.035f); glVertex3f(0.0f, ry - 0.03f, -0.035f);
        glVertex3f(0.0f, ry + 0.03f, -0.035f); glVertex3f(len, ry + 0.03f, -0.035f);
    }
    glEnd();

    // Steel fence posts every ~9.0 m + slim 3-sided vertical iron pickets.
    glColor3fv(palette::kSteelDark);
    const int postCount = std::max(1, static_cast<int>(std::round(len / 9.0f)));
    const float postStep = len / static_cast<float>(postCount);
    glBegin(GL_QUADS);
    for (int i = 0; i <= postCount; ++i) {
        emitTriBar(static_cast<float>(i) * postStep, 0.24f, 3.22f, 0.055f);
    }
    glEnd();

    glColor3fv(palette::kIronPicket);
    const int picketCount = std::max(2, static_cast<int>(std::floor(len / picketSpacing)));
    const float picketStep = len / static_cast<float>(picketCount);
    glBegin(GL_QUADS);
    for (int i = 1; i < picketCount; ++i) {
        emitTriBar(static_cast<float>(i) * picketStep, 0.24f, 3.18f, 0.016f);
    }
    glEnd();

    glPopMatrix();
}

// Draws a fenced + top-caged Prisoner Visitation Corridor driven dynamically by plot dimensions.
void drawPrisonerVisitationCorridor(const PrisonLayout& layout) {
    const float cellFrontZ = layout.cellblock.z + layout.cellblock.depth * 0.5f;  // -22.5 on 100d
    const float northLaneBot = cellFrontZ + 2.40f;                                // -20.1 on 100d
    const float northLaneTop = cellFrontZ + 0.50f;                                // -22.0 on 100d
    const float westOuterX = -(layout.halfW - 2.00f);                             // -38.0 on 80w
    const float westInnerX = westOuterX + 1.80f;                                  // -36.2 on 80w
    const float admNorthZ = layout.adminBuilding.z - 7.05f;                       // +8.95 on 100d
    const float admSouthZ = layout.adminBuilding.z - 5.25f;                       // +10.75 on 100d
    const float admWestWallX = layout.adminBuilding.x - 5.50f;                    // -27.50 on 80w

    // 1. Continuous paved concrete walkway surface for all corridor segments.
    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(-12.70f, 0.045f, 0.5f * (cellFrontZ + northLaneBot), 2.20f, northLaneBot - cellFrontZ);
    drawLineQuad(0.5f * (-13.70f + westOuterX), 0.045f, 0.5f * (northLaneTop + northLaneBot),
                 -13.70f - westOuterX, northLaneBot - northLaneTop);
    drawLineQuad(0.5f * (westOuterX + westInnerX), 0.045f, 0.5f * (northLaneTop + admSouthZ),
                 westInnerX - westOuterX, admSouthZ - northLaneTop);
    drawLineQuad(0.5f * (westInnerX + admWestWallX), 0.045f, 0.5f * (admNorthZ + admSouthZ),
                 admWestWallX - westInnerX, admSouthZ - admNorthZ);

    // Stepped intermediate concrete thresholds (0.26 m at Cellblock, 0.30 m at Admin).
    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(-12.70f, 0.13f, cellFrontZ + 0.775f);
    glScalef(1.90f, 0.26f, 1.35f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(admWestWallX - 0.65f, 0.15f, 0.5f * (admNorthZ + admSouthZ));
    glScalef(1.30f, 0.30f, 1.60f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 2. Two parallel 3.2 m caged fence lines.
    drawYardFenceRun(-13.80f, cellFrontZ, -13.80f, northLaneTop, 3.20f);
    drawYardFenceRun(-13.80f, northLaneTop, westOuterX, northLaneTop, 4.50f);
    drawYardFenceRun(westOuterX, northLaneTop, westOuterX, admSouthZ, 4.50f);
    drawYardFenceRun(westOuterX, admSouthZ, admWestWallX, admSouthZ, 4.50f);

    drawYardFenceRun(-11.60f, cellFrontZ, -11.60f, northLaneBot, 3.20f);
    drawYardFenceRun(-11.60f, northLaneBot, westInnerX, northLaneBot, 4.50f);
    drawYardFenceRun(westInnerX, northLaneBot, westInnerX, admNorthZ, 4.50f);
    drawYardFenceRun(westInnerX, admNorthZ, admWestWallX, admNorthZ, 4.50f);

    // 3. Overhead security cage cross-ribs (y = 3.20 m, slim 18-vert beams).
    glColor3fv(palette::kSteelDark);
    const float midNorthZ = 0.5f * (northLaneTop + northLaneBot);
    for (float x = -14.2f; x >= westOuterX + 0.8f; x -= 4.2f) {
        drawBeamBetween({x, 3.20f, midNorthZ - 0.96f}, {x, 3.20f, midNorthZ + 0.96f}, 0.035f);
    }
    const float midWestX = 0.5f * (westOuterX + westInnerX);
    for (float z = northLaneBot + 1.0f; z <= admNorthZ; z += 4.2f) {
        drawBeamBetween({midWestX - 0.92f, 3.20f, z}, {midWestX + 0.92f, 3.20f, z}, 0.035f);
    }
    const float midSouthZ = 0.5f * (admNorthZ + admSouthZ);
    for (float x = westInnerX + 1.2f; x <= admWestWallX - 0.5f; x += 3.2f) {
        drawBeamBetween({x, 3.20f, midSouthZ - 0.92f}, {x, 3.20f, midSouthZ + 0.92f}, 0.035f);
    }
}

// Draws a tall standing prison payphone stall (local +z faces user).
void drawYardPayphone() {
    // Steel stanchion pedestal.
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.62f, 0.0f);
    glScalef(0.14f, 1.24f, 0.14f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Brushed acoustic privacy hood (back wall, top cap, and left/right wings).
    glColor3fv(palette::kConcreteLight);
    glPushMatrix();
    glTranslatef(0.0f, 1.56f, -0.14f);
    glScalef(0.62f, 0.72f, 0.05f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 1.92f, 0.04f);
    glScalef(0.64f, 0.06f, 0.42f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    for (const float sx : {-0.29f, 0.29f}) {
        glPushMatrix();
        glTranslatef(sx, 1.56f, 0.04f);
        glScalef(0.05f, 0.72f, 0.38f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Payphone chassis + chrome dial face + corded handset.
    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(0.0f, 1.48f, -0.05f);
    glScalef(0.28f, 0.44f, 0.14f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kBarbedWire);
    glPushMatrix();
    glTranslatef(0.0f, 1.54f, 0.03f);
    glScalef(0.18f, 0.20f, 0.02f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(-0.14f, 1.50f, 0.02f);
    glScalef(0.05f, 0.26f, 0.06f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Draws the fenced Exercise Yard perimeter + Protected Caged Corridor from Cellblock prisoner door.
void drawYardFenceAndCorridor(const PrisonLayout& layout) {
    const float xMin = layout.yardMinX, xMax = layout.yardMaxX;
    const float zMin = layout.yardMinZ, zMax = layout.yardMaxZ;
    const float chuteX0 = xMin + 1.10f, chuteX1 = xMin + 3.30f;
    const float cellFrontZ = layout.cellblock.z + layout.cellblock.depth * 0.5f;

    drawYardFenceRun(xMin, zMin, chuteX0, zMin);
    drawYardFenceRun(chuteX1, zMin, xMax, zMin);
    drawYardFenceRun(xMax, zMin, xMax, zMax);
    drawYardFenceRun(xMin, zMax, xMax, zMax);
    drawYardFenceRun(xMin, zMin, xMin, zMax);

    drawYardFenceRun(chuteX0, cellFrontZ, chuteX0, zMin);
    drawYardFenceRun(chuteX1, cellFrontZ, chuteX1, zMin);

    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(0.5f * (chuteX0 + chuteX1), 0.045f, 0.5f * (cellFrontZ + zMin + 2.0f), 2.15f,
                 (zMin - cellFrontZ) + 2.40f);

    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(0.5f * (chuteX0 + chuteX1), 0.13f, cellFrontZ + 0.775f);
    glScalef(1.90f, 0.26f, 1.35f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    for (int i = 0; i < 4; ++i) {
        const float rz = cellFrontZ + 0.25f + static_cast<float>(i) * 0.58f;
        glPushMatrix();
        glTranslatef(0.5f * (chuteX0 + chuteX1), 3.20f, rz);
        glScalef(2.26f, 0.07f, 0.07f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float rx : {chuteX0 + 0.55f, 0.5f * (chuteX0 + chuteX1), chuteX1 - 0.55f}) {
        glPushMatrix();
        glTranslatef(rx, 3.24f, 0.5f * (cellFrontZ + zMin));
        glScalef(0.05f, 0.05f, zMin - cellFrontZ + 0.10f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
}

void drawCentralSecurityCheckpoint() {
    // Open walkthrough security scanner & turnstile arch centered on the Central Plaza walkway.
    glColor3fv(palette::kSteelDark);
    for (const float sx : {-1.85f, 1.85f}) {
        glPushMatrix();
        glTranslatef(sx, 1.35f, 0.0f);
        glScalef(0.28f, 2.70f, 0.52f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    glColor3fv(palette::kTowerRoof);
    glPushMatrix();
    glTranslatef(0.0f, 2.82f, 0.0f);
    glScalef(4.30f, 0.28f, 0.65f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSafetyYellow);
    glPushMatrix();
    glTranslatef(0.0f, 2.66f, 0.0f);
    glScalef(3.40f, 0.05f, 0.50f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Side pedestrian queue guide barriers keeping sides tidy while leaving center [-1.6, +1.6] wide open.
    glColor3fv(palette::kSteelDark);
    for (const float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * 3.15f, 0.88f, 0.0f);
        glScalef(2.40f, 0.06f, 0.06f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(side * 4.32f, 0.46f, 0.0f);
        glScalef(0.08f, 0.92f, 0.08f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
}

void drawTransportVehicleBay() {
    // Paved concrete patrol bay apron + parked 3D Armored Prison Transport Van facing West (-x).
    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(0.0f, 0.042f, 0.0f, 9.60f, 6.20f);

    glPushMatrix();
    glTranslatef(0.0f, 0.042f, 0.0f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);  // van front (+z local) points west (-x plot) toward entry road

    // Heavy chassis + wheels.
    glColor3fv(palette::kIronPicket);
    for (const float wz : {-1.85f, 0.65f, 2.15f}) {
        for (const float wx : {-1.05f, 1.05f}) {
            glPushMatrix();
            glTranslatef(wx, 0.42f, wz);
            glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
            shapes::cylinder(0.42f, 0.26f, 6, true);
            glPopMatrix();
        }
    }

    // Armored navy transport body + crisp white stripe & front engine cab.
    glColor3fv(palette::kVanNavy);
    glPushMatrix();
    glTranslatef(0.0f, 1.55f, -0.45f);
    glScalef(2.25f, 1.95f, 4.50f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 1.32f, 2.25f);
    glScalef(2.15f, 1.48f, 1.15f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kBarrierWhite);
    glPushMatrix();
    glTranslatef(0.0f, 1.42f, -0.45f);
    glScalef(2.28f, 0.16f, 4.46f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Tinted armored windshield + roof red/blue lightbar.
    glColor3fv(palette::kTowerGlass);
    glPushMatrix();
    glTranslatef(0.0f, 1.82f, 1.82f);
    glScalef(1.92f, 0.68f, 0.12f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kBeaconRed);
    glPushMatrix();
    glTranslatef(-0.35f, 2.60f, 1.45f);
    glScalef(0.55f, 0.16f, 0.28f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
    glColor3fv(palette::kTankBlue);
    glPushMatrix();
    glTranslatef(0.35f, 2.60f, 1.45f);
    glScalef(0.55f, 0.16f, 0.28f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPopMatrix();
}

void drawPullupStation() {
    glColor3fv(palette::kSteelDark);
    // 4 vertical steel posts at corners (span 2.8 m x 1.2 m) + 3 chin-up bars at varied heights.
    const float heights[2] = {2.15f, 2.45f};
    for (int i = 0; i < 3; ++i) {
        const float px = -1.40f + static_cast<float>(i) * 1.40f;
        const float h = heights[i % 2];
        glPushMatrix();
        glTranslatef(px, h * 0.5f, 0.0f);
        glScalef(0.10f, h, 0.10f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    glColor3fv(palette::kBarbedWire);
    for (int b = 0; b < 2; ++b) {
        const float bx = -0.70f + static_cast<float>(b) * 1.40f;
        const float by = (b == 0) ? 2.10f : 2.38f;
        glPushMatrix();
        glTranslatef(bx, by, 0.0f);
        glScalef(1.40f, 0.05f, 0.05f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Parallel dip bars on the +z side.
    glColor3fv(palette::kSteelDark);
    for (const float sz : {0.85f, 1.45f}) {
        for (const float sx : {-0.75f, 0.75f}) {
            glPushMatrix();
            glTranslatef(sx, 0.65f, sz);
            glScalef(0.08f, 1.30f, 0.08f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
        glColor3fv(palette::kHoopOrange);
        glPushMatrix();
        glTranslatef(0.0f, 1.30f, sz);
        glScalef(1.65f, 0.06f, 0.06f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
        glColor3fv(palette::kSteelDark);
    }
}

void drawWeightBench() {
    // Bench frame + padded cushion.
    glColor3fv(palette::kSteelDark);
    for (const float sz : {-0.48f, 0.48f}) {
        glPushMatrix();
        glTranslatef(0.0f, 0.22f, sz);
        glScalef(0.42f, 0.44f, 0.10f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(0.0f, 0.46f, 0.0f);
    glScalef(0.38f, 0.09f, 1.30f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Upright rack stanchions at head (-z).
    glColor3fv(palette::kSteelDark);
    for (const float sx : {-0.52f, 0.52f}) {
        glPushMatrix();
        glTranslatef(sx, 0.62f, -0.58f);
        glScalef(0.08f, 1.24f, 0.08f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Steel barbell + heavy iron weight plates on both ends.
    glColor3fv(palette::kBarbedWire);
    glPushMatrix();
    glTranslatef(0.0f, 1.15f, -0.58f);
    glScalef(1.90f, 0.045f, 0.045f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kIronPicket);
    for (const float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * 0.78f, 1.15f, -0.58f);
        glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
        shapes::cylinder(0.22f, 0.10f, 8, true);
        glPopMatrix();
    }
}

void drawDumbbellRack() {
    glColor3fv(palette::kSteelDark);
    for (const float sx : {-0.85f, 0.85f}) {
        glPushMatrix();
        glTranslatef(sx, 0.45f, 0.0f);
        glScalef(0.10f, 0.90f, 0.46f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float sy : {0.42f, 0.80f}) {
        glPushMatrix();
        glTranslatef(0.0f, sy, 0.0f);
        glScalef(1.80f, 0.07f, 0.36f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        // 3 dumbbell pairs resting on each shelf.
        glColor3fv(palette::kIronPicket);
        for (int d = -1; d <= 1; ++d) {
            glPushMatrix();
            glTranslatef(static_cast<float>(d) * 0.48f, sy + 0.08f, 0.0f);
            glScalef(0.16f, 0.14f, 0.28f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
        glColor3fv(palette::kSteelDark);
    }
}

void drawOutdoorGym(float centerX, float centerZ) {
    // Concrete workout pad inside the fenced grass yard.
    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(centerX, 0.042f, centerZ, 9.5f, 11.0f);

    glPushMatrix();
    glTranslatef(centerX - 2.0f, 0.042f, centerZ + 3.0f);
    drawPullupStation();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(centerX - 2.2f, 0.042f, centerZ - 2.6f);
    drawWeightBench();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(centerX + 1.8f, 0.042f, centerZ - 2.6f);
    drawWeightBench();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(centerX + 2.2f, 0.042f, centerZ + 2.4f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    drawDumbbellRack();
    glPopMatrix();
}

void drawHoopRim(float radius, float halfThick) {
    constexpr int kSegments = 8;
    const float rIn = radius - halfThick;
    const float rOut = radius + halfThick;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < kSegments; ++i) {
        const float a0 = 2.0f * kPi * static_cast<float>(i) / static_cast<float>(kSegments);
        const float a1 = 2.0f * kPi * static_cast<float>(i + 1) / static_cast<float>(kSegments);
        const float c0 = std::cos(a0), s0 = std::sin(a0);
        const float c1 = std::cos(a1), s1 = std::sin(a1);

        glVertex3f(rIn * c0, halfThick, -rIn * s0);
        glVertex3f(rOut * c0, halfThick, -rOut * s0);
        glVertex3f(rOut * c1, halfThick, -rOut * s1);
        glVertex3f(rIn * c1, halfThick, -rIn * s1);

        glVertex3f(rOut * c0, -halfThick, -rOut * s0);
        glVertex3f(rOut * c1, -halfThick, -rOut * s1);
        glVertex3f(rOut * c1, halfThick, -rOut * s1);
        glVertex3f(rOut * c0, halfThick, -rOut * s0);
    }
    glEnd();
}

// Draws a closed 3-sided tapered branch prism along local +y in [0, length] (18 feedback verts).
void drawTaperedBranchPrism(float rBase, float rTop, float length) {
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    // Front (+z)
    glVertex3f(-rBase, 0.0f, rBase);
    glVertex3f(rBase, 0.0f, rBase);
    glVertex3f(rTop, length, rTop);
    glVertex3f(-rTop, length, rTop);
    // Right-back
    glVertex3f(rBase, 0.0f, rBase);
    glVertex3f(0.0f, 0.0f, -rBase);
    glVertex3f(0.0f, length, -rTop);
    glVertex3f(rTop, length, rTop);
    // Left-back
    glVertex3f(0.0f, 0.0f, -rBase);
    glVertex3f(-rBase, 0.0f, rBase);
    glVertex3f(-rTop, length, rTop);
    glVertex3f(0.0f, length, -rTop);
    glEnd();
}

// Draws a closed 4-triangle low-poly leaf cluster tetrahedron around local origin (12 feedback verts).
void drawLeafOctahedron(float radius) {
    const float r = radius;
    const float h = radius * 1.15f;
    const float v0[3] = {0.0f, h, 0.0f};
    const float v1[3] = {r, -r * 0.45f, r * 0.55f};
    const float v2[3] = {-r, -r * 0.45f, r * 0.55f};
    const float v3[3] = {0.0f, -r * 0.45f, -r};
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3fv(v1); glVertex3fv(v0); glVertex3fv(v2);
    glVertex3fv(v3); glVertex3fv(v0); glVertex3fv(v1);
    glVertex3fv(v2); glVertex3fv(v0); glVertex3fv(v3);
    glVertex3fv(v2); glVertex3fv(v3); glVertex3fv(v1);
    glEnd();
}

// Recursive L-system branching tree: depth 3 (3x3x2 leaves) -> 31 branches + 18 leaf clusters = 774 verts.
void drawRecursiveBranch(int depth, float len, float radius, int branchIndex) {
    glColor3fv(palette::kTreeTrunk);
    const float rTop = radius * 0.66f;
    drawTaperedBranchPrism(radius, rTop, len);

    if (depth == 0) {
        glPushMatrix();
        glTranslatef(0.0f, len, 0.0f);
        glColor3fv((branchIndex % 3 == 0) ? palette::kLeafDark
                                          : ((branchIndex % 3 == 1) ? palette::kLeafMid : palette::kLeafLight));
        drawLeafOctahedron(0.52f);
        glPopMatrix();
        return;
    }

    glPushMatrix();
    glTranslatef(0.0f, len * 0.92f, 0.0f);
    const int childCount = (depth == 1) ? 2 : 3;
    const float stepDeg = 360.0f / static_cast<float>(childCount);
    for (int c = 0; c < childCount; ++c) {
        const float azimDeg = static_cast<float>(c) * stepDeg + static_cast<float>(depth) * 29.0f;
        const float tiltDeg = (c == 1) ? 28.0f : 36.0f;
        glPushMatrix();
        glRotatef(azimDeg, 0.0f, 1.0f, 0.0f);
        glRotatef(tiltDeg, 0.0f, 0.0f, 1.0f);
        drawRecursiveBranch(depth - 1, len * 0.68f, rTop, branchIndex * childCount + c);
        glPopMatrix();
    }
    glPopMatrix();
}

}  // namespace

void drawShearedSecurityShelter() {
    // Concrete foundation pad & wooden security/visitor waiting bench (un-sheared horizontal level).
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.06f, 0.0f);
    glScalef(3.40f, 0.12f, 2.00f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kDeskWood);
    glPushMatrix();
    glTranslatef(0.0f, 0.52f, -0.05f);
    glScalef(2.40f, 0.08f, 0.54f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
    glColor3fv(palette::kSteelDark);
    for (const float bx : {-0.95f, 0.95f}) {
        glPushMatrix();
        glTranslatef(bx, 0.30f, -0.05f);
        glScalef(0.14f, 0.36f, 0.44f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Custom 4x4 Column-Major Shear Matrix M = Sh_{zy}(k): z' = z + k * y (k = +0.38).
    // Columns in OpenGL: c0=(1,0,0,0), c1=(0,1,kShear,0), c2=(0,0,1,0), c3=(0,0,0,1).
    constexpr float kShear = 0.38f;
    const float shearMatrix[16] = {
        1.0f, 0.0f, 0.0f,   0.0f,
        0.0f, 1.0f, kShear, 0.0f,
        0.0f, 0.0f, 1.0f,   0.0f,
        0.0f, 0.0f, 0.0f,   1.0f,
    };

    glPushMatrix();
    glTranslatef(0.0f, 0.12f, -0.68f);
    glMultMatrixf(shearMatrix);

    // Three vertical steel ribs sheared forward into dramatic cantilevered support frames.
    glColor3fv(palette::kSteelDark);
    for (const float rx : {-1.45f, 0.0f, 1.45f}) {
        glPushMatrix();
        glTranslatef(rx, 1.25f, 0.0f);
        glScalef(0.12f, 2.50f, 0.14f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Horizontal overhead steel canopy visor at the top of the sheared posts.
    glColor3fv(palette::kTowerRoof);
    glPushMatrix();
    glTranslatef(0.0f, 2.54f, 0.42f);
    glScalef(3.55f, 0.14f, 1.85f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Accent yellow security trim along roof front fascia.
    glColor3fv(palette::kSafetyYellow);
    glPushMatrix();
    glTranslatef(0.0f, 2.54f, 1.36f);
    glScalef(3.55f, 0.06f, 0.04f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPopMatrix();
}

void drawWaterTower() {
    // 1. Concrete base plinth pad & 4 structural column footings.
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.09f, 0.0f);
    glScalef(3.80f, 0.18f, 3.80f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    constexpr float kBaseSpan = 1.42f;
    constexpr float kTopSpan = 1.08f;
    constexpr float kFootY = 0.24f;
    constexpr float kDeckY = 8.95f;
    glColor3fv(palette::kConcrete);
    for (const float sx : {-1.0f, 1.0f}) {
        for (const float sz : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(sx * kBaseSpan, 0.18f, sz * kBaseSpan);
            glScalef(0.56f, 0.24f, 0.56f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
    }

    // 2. Central vertical water riser pipe (alternating sky-blue & crisp white steel segments).
    constexpr int kRiserSegs = 4;
    for (int s = 0; s < kRiserSegs; ++s) {
        const float y0 = kFootY + static_cast<float>(s) * ((8.45f - kFootY) / static_cast<float>(kRiserSegs));
        const float y1 = kFootY + static_cast<float>(s + 1) * ((8.45f - kFootY) / static_cast<float>(kRiserSegs));
        glColor3fv((s % 2 == 0) ? palette::kTankBlue : palette::kBarrierWhite);
        drawBeamBetween({0.0f, y0, 0.0f}, {0.0f, y1, 0.0f}, 0.20f);
    }

    // 3. Four inclined steel support columns painted in blue & white bands + 2 tiers of horizontal/X bracing.
    constexpr int kBays = 2;
    constexpr float kLevels[3] = {kFootY, 4.60f, kDeckY};
    auto legAt = [&](float y, float sx, float sz) {
        const float t = (y - kFootY) / (kDeckY - kFootY);
        const float sp = kBaseSpan * (1.0f - t) + kTopSpan * t;
        return glm::vec3{sx * sp, y, sz * sp};
    };

    for (int b = 0; b < kBays; ++b) {
        const float y0 = kLevels[b];
        const float y1 = kLevels[b + 1];
        // Four main corner columns with alternating blue/white finish.
        glColor3fv((b % 2 == 0) ? palette::kTankBlue : palette::kBarrierWhite);
        for (const float sx : {-1.0f, 1.0f}) {
            for (const float sz : {-1.0f, 1.0f}) {
                drawBeamBetween(legAt(y0, sx, sz), legAt(y1, sx, sz), 0.11f);
            }
        }
        // White horizontal ring girders & tension cross-X cables on all 4 truss faces.
        glColor3fv(palette::kBarrierWhite);
        const float s0 = kBaseSpan * (1.0f - (y0 - kFootY) / (kDeckY - kFootY)) +
                         kTopSpan * ((y0 - kFootY) / (kDeckY - kFootY));
        const float s1 = kBaseSpan * (1.0f - (y1 - kFootY) / (kDeckY - kFootY)) +
                         kTopSpan * ((y1 - kFootY) / (kDeckY - kFootY));
        for (int face = 0; face < 4; ++face) {
            glPushMatrix();
            glRotatef(static_cast<float>(face) * 90.0f, 0.0f, 1.0f, 0.0f);
            drawBeamBetween({-s1, y1, s1}, {s1, y1, s1}, 0.055f);
            drawBeamBetween({-s0, y0, s0}, {s1, y1, s1}, 0.025f);
            drawBeamBetween({s0, y0, s0}, {-s1, y1, s1}, 0.025f);
            glPopMatrix();
        }
    }

    // 4. Vertical steel access ladder up the front-right corner column.
    glColor3fv(palette::kConcreteDark);
    const glm::vec3 ladBot = legAt(kFootY, 1.0f, 1.0f) + glm::vec3{0.18f, 0.0f, 0.18f};
    const glm::vec3 ladTop = legAt(kDeckY, 1.0f, 1.0f) + glm::vec3{0.18f, 0.90f, 0.18f};
    drawBeamBetween(ladBot + glm::vec3{-0.16f, 0.0f, 0.0f}, ladTop + glm::vec3{-0.16f, 0.0f, 0.0f}, 0.024f);
    drawBeamBetween(ladBot + glm::vec3{0.16f, 0.0f, 0.0f}, ladTop + glm::vec3{0.16f, 0.0f, 0.0f}, 0.024f);
    for (int r = 1; r <= 6; ++r) {
        const float t = static_cast<float>(r) / 7.0f;
        const glm::vec3 p = glm::mix(ladBot, ladTop, t);
        drawBeamBetween(p + glm::vec3{-0.16f, 0.0f, 0.0f}, p + glm::vec3{0.16f, 0.0f, 0.0f}, 0.018f);
    }

    // 5. Elevated Reservoir Tank + Catwalk Deck + Safety Guardrail using manual Ry(theta) Surface of Revolution!
    // Explicit 3x3 rotation matrix Ry(theta): [x', y', z']^T = [r * cos(theta), y, -r * sin(theta)]^T.
    constexpr int kSlices = 10;
    auto revolveVertex = [](float r, float y, float cosT, float sinT) {
        glVertex3f(r * cosT, y, -r * sinT);
    };

    // Cantilevered circular catwalk gallery deck (r in [1.75, 2.55], y = kDeckY) & top/bottom faces.
    glColor3fv(palette::kConcreteLight);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int j = 0; j < kSlices; ++j) {
        const float a0 = (2.0f * kPi * static_cast<float>(j)) / static_cast<float>(kSlices);
        const float a1 = (2.0f * kPi * static_cast<float>(j + 1)) / static_cast<float>(kSlices);
        const float c0 = std::cos(a0), s0 = std::sin(a0);
        const float c1 = std::cos(a1), s1 = std::sin(a1);
        revolveVertex(2.55f, kDeckY, c0, s0);
        revolveVertex(2.55f, kDeckY, c1, s1);
        revolveVertex(1.75f, kDeckY, c1, s1);
        revolveVertex(1.75f, kDeckY, c0, s0);

        revolveVertex(2.55f, kDeckY - 0.14f, c0, s0);
        revolveVertex(2.55f, kDeckY - 0.14f, c1, s1);
        revolveVertex(2.55f, kDeckY, c1, s1);
        revolveVertex(2.55f, kDeckY, c0, s0);
    }
    glEnd();

    // Circular safety railing posts + top guardrail around catwalk perimeter (r = 2.50).
    glColor3fv(palette::kConcrete);
    for (int j = 0; j < kSlices; ++j) {
        const float a0 = (2.0f * kPi * static_cast<float>(j)) / static_cast<float>(kSlices);
        const float a1 = (2.0f * kPi * static_cast<float>(j + 1)) / static_cast<float>(kSlices);
        const glm::vec3 p0{2.50f * std::cos(a0), kDeckY, -2.50f * std::sin(a0)};
        const glm::vec3 p1{2.50f * std::cos(a1), kDeckY, -2.50f * std::sin(a1)};
        if ((j % 2) == 0) {
            drawBeamBetween(p0, p0 + glm::vec3{0.0f, 0.96f, 0.0f}, 0.025f);
        }
        drawBeamBetween(p0 + glm::vec3{0.0f, 0.92f, 0.0f}, p1 + glm::vec3{0.0f, 0.92f, 0.0f}, 0.022f);
    }

    // Revolved water tank profile: smooth curved white lower bowl + 4x14 blue/white checkered drum + dome cap!
    struct TankRing {
        float r;
        float y;
    };
    const TankRing tankProfile[] = {
        {0.26f,  8.25f},  // 0: bottom riser collar
        {1.25f,  8.45f},  // 1: lower bowl curve
        {1.90f,  8.78f},  // 2: middle bowl curve
        {2.16f,  9.15f},  // 3: tank drum bottom edge (catwalk level)
        {2.16f,  9.90f},  // 4: checkered tier 1
        {2.16f, 10.65f},  // 5: checkered tier 2
        {2.16f, 11.40f},  // 6: checkered tier 3
        {2.16f, 12.15f},  // 7: checkered tier 4 top
        {1.86f, 12.78f},  // 8: curved upper shoulder
        {1.10f, 13.30f},  // 9: upper dome curve
        {0.00f, 13.55f},  // 10: closed apex
    };
    constexpr int kRingCount = static_cast<int>(sizeof(tankProfile) / sizeof(tankProfile[0]));

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < kRingCount - 2; ++i) {
        for (int j = 0; j < kSlices; ++j) {
            if (i < 3) {
                glColor3fv(palette::kBarrierWhite);  // smooth hemispherical white lower bowl
            } else {
                // Iconic sky-blue and white checkerboard across the tank drum & curved dome!
                glColor3fv((((i + j) & 1) == 0) ? palette::kTankBlue : palette::kBarrierWhite);
            }
            const float a0 = (2.0f * kPi * static_cast<float>(j)) / static_cast<float>(kSlices);
            const float a1 = (2.0f * kPi * static_cast<float>(j + 1)) / static_cast<float>(kSlices);
            const float c0 = std::cos(a0), s0 = std::sin(a0);
            const float c1 = std::cos(a1), s1 = std::sin(a1);

            revolveVertex(tankProfile[i].r, tankProfile[i].y, c0, s0);
            revolveVertex(tankProfile[i].r, tankProfile[i].y, c1, s1);
            revolveVertex(tankProfile[i + 1].r, tankProfile[i + 1].y, c1, s1);
            revolveVertex(tankProfile[i + 1].r, tankProfile[i + 1].y, c0, s0);
        }
    }
    glEnd();

    // Closed checkered/blue-white dome apex cap + small red aviation beacon at tip.
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int j = 0; j < kSlices; ++j) {
        glColor3fv((((kRingCount - 2 + j) & 1) == 0) ? palette::kTankBlue : palette::kBarrierWhite);
        const float a0 = (2.0f * kPi * static_cast<float>(j)) / static_cast<float>(kSlices);
        const float a1 = (2.0f * kPi * static_cast<float>(j + 1)) / static_cast<float>(kSlices);
        revolveVertex(tankProfile[kRingCount - 2].r, tankProfile[kRingCount - 2].y, std::cos(a0), std::sin(a0));
        revolveVertex(tankProfile[kRingCount - 2].r, tankProfile[kRingCount - 2].y, std::cos(a1), std::sin(a1));
        glVertex3f(0.0f, tankProfile[kRingCount - 1].y, 0.0f);
    }
    glEnd();

    glColor3fv(palette::kBeaconRed);
    glPushMatrix();
    glTranslatef(0.0f, 13.72f, 0.0f);
    glScalef(0.22f, 0.22f, 0.22f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawWaterTowerCompound(float cx, float cz) {
    // 6.0 x 5.4 m security fenced perimeter with an open 1.5 m entrance gate facing the Rear Patrol Road (+z).
    constexpr float kHalfW = 3.00f;
    constexpr float kHalfD = 2.70f;
    constexpr float kGateHalf = 0.75f;
    const float x0 = cx - kHalfW, x1 = cx + kHalfW;
    const float z0 = cz - kHalfD, z1 = cz + kHalfD;

    // Back, West, East, and split Front fence runs (leaving gate opening [cx - 0.75, cx + 0.75] open!).
    drawYardFenceRun(x0, z0, x1, z0, 2.50f);
    drawYardFenceRun(x0, z0, x0, z1, 2.50f);
    drawYardFenceRun(x1, z0, x1, z1, 2.50f);
    drawYardFenceRun(x0, z1, cx - kGateHalf, z1, 2.20f);
    drawYardFenceRun(cx + kGateHalf, z1, x1, z1, 2.20f);

    // Concrete access walkway linking the Rear Patrol Road (z = -40.8) into the open fenced enclosure.
    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(cx, 0.045f, cz + kHalfD + 0.35f, 1.70f, 2.40f);

    // Swung-open iron service gate door (hinged at west jamb cx - 0.75, z1, swung +82 deg inward).
    glPushMatrix();
    glTranslatef(cx - kGateHalf, 0.0f, z1);
    glRotatef(82.0f, 0.0f, 1.0f, 0.0f);
    glColor3fv(palette::kSteelDark);
    for (const float ry : {0.35f, 1.55f, 2.75f}) {
        glPushMatrix();
        glTranslatef(0.72f, ry, 0.0f);
        glScalef(1.44f, 0.055f, 0.06f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    glColor3fv(palette::kIronPicket);
    glBegin(GL_QUADS);
    for (int p = 0; p <= 4; ++p) {
        emitTriBar(static_cast<float>(p) * 0.36f, 0.25f, 2.85f, 0.024f);
    }
    glEnd();
    glPopMatrix();

    // Realistic Steel-Truss Checkered Water Tower centered inside the fenced yard.
    glPushMatrix();
    glTranslatef(cx, 0.0f, cz);
    drawWaterTower();
    glPopMatrix();
}

void drawBasketballHoop() {
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.08f, 0.0f);
    glScalef(0.80f, 0.16f, 0.80f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 1.78f, 0.0f);
    glScalef(0.18f, 3.40f, 0.18f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 3.25f, 0.0f);
    glRotatef(68.0f, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, 0.55f, 0.0f);
    glScalef(0.14f, 1.15f, 0.14f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    constexpr float kBoardY = 3.55f;
    constexpr float kBoardZ = 1.10f;
    glColor3fv(palette::kCourtPaint);
    glPushMatrix();
    glTranslatef(0.0f, kBoardY, kBoardZ);
    glScalef(1.80f, 1.10f, 0.06f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kHoopOrange);
    glPushMatrix();
    glTranslatef(0.0f, kBoardY - 0.14f, kBoardZ + 0.036f);
    glScalef(0.60f, 0.45f, 0.02f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    constexpr float kRimY = 3.05f;
    constexpr float kRimZ = kBoardZ + 0.32f;
    glColor3fv(palette::kHoopOrange);
    glPushMatrix();
    glTranslatef(0.0f, kRimY, kRimZ);
    drawHoopRim(0.24f, 0.022f);
    glPopMatrix();

    glColor3fv(palette::kBarrierWhite);
    glPushMatrix();
    glTranslatef(0.0f, kRimY, kRimZ);
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    shapes::cone(0.21f, 0.38f, 8, false);
    glPopMatrix();
}

void drawWoodenBleachers(float length) {
    // 3 stepped wooden seat tiers supported by steel side frames (facing +z).
    glColor3fv(palette::kSteelDark);
    for (const float sx : {-length * 0.40f, 0.0f, length * 0.40f}) {
        for (int tier = 0; tier < 3; ++tier) {
            const float h = 0.44f + static_cast<float>(tier) * 0.38f;
            const float z = 0.55f - static_cast<float>(tier) * 0.55f;
            glPushMatrix();
            glTranslatef(sx, h * 0.5f, z);
            glScalef(0.10f, h, 0.34f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
    }

    glColor3fv(palette::kDeskWood);
    for (int tier = 0; tier < 3; ++tier) {
        const float y = 0.46f + static_cast<float>(tier) * 0.38f;
        const float z = 0.55f - static_cast<float>(tier) * 0.55f;
        glPushMatrix();
        glTranslatef(0.0f, y, z);
        glScalef(length, 0.08f, 0.42f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
}

void drawExerciseYard(const PrisonLayout& layout) {
    constexpr float kApronW = 15.8f;
    constexpr float kApronD = 23.6f;
    constexpr float kCourtW = 14.0f;
    constexpr float kCourtD = 22.0f;
    constexpr float kLineY = 0.072f;
    const float courtCenterX = 0.5f * (layout.yardMinX + layout.yardMaxX) + 4.30f;  // 27.8
    const float courtCenterZ = layout.yardMinZ + 14.0f;                             // -6.5

    // 1. Fenced perimeter & protected inmate corridor from Cellblock.
    drawYardFenceAndCorridor(layout);

    // 2. Concrete border apron and terracotta basketball court on the north-east side of the grass yard.
    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(courtCenterX, 0.042f, courtCenterZ, kApronW, kApronD);

    glColor3fv(palette::kCourtSurface);
    glPushMatrix();
    glTranslatef(courtCenterX, 0.058f, courtCenterZ);
    shapes::plane(kCourtW, kCourtD);
    glPopMatrix();

    // 3. White painted court markings & 2 basketball hoops.
    glPushMatrix();
    glTranslatef(courtCenterX, 0.0f, courtCenterZ);
    glColor3fv(palette::kCourtPaint);

    const float hw = kCourtW * 0.5f - 0.40f;
    const float hd = kCourtD * 0.5f - 0.40f;
    drawLineQuad(0.0f, kLineY, -hd, hw * 2.0f + 0.12f, 0.12f);
    drawLineQuad(0.0f, kLineY, hd, hw * 2.0f + 0.12f, 0.12f);
    drawLineQuad(0.0f, kLineY, 0.0f, hw * 2.0f, 0.12f);
    drawLineQuad(-hw, kLineY, 0.0f, 0.12f, hd * 2.0f);
    drawLineQuad(hw, kLineY, 0.0f, 0.12f, hd * 2.0f);

    for (const float sz : {-1.0f, 1.0f}) {
        const float keyTopZ = sz * (hd - 4.40f);
        const float keyMidZ = sz * (hd - 2.20f);
        drawLineQuad(0.0f, kLineY, keyTopZ, 4.40f, 0.12f);
        for (const float sx : {-2.14f, 2.14f}) {
            drawLineQuad(sx, kLineY, keyMidZ, 0.12f, 4.40f);
        }
    }

    constexpr int kRingSegs = 12;
    constexpr float kRIn = 1.65f;
    constexpr float kROut = 1.77f;
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < kRingSegs; ++i) {
        const float a0 = 2.0f * kPi * static_cast<float>(i) / static_cast<float>(kRingSegs);
        const float a1 = 2.0f * kPi * static_cast<float>(i + 1) / static_cast<float>(kRingSegs);
        glVertex3f(kRIn * std::cos(a0), kLineY, -kRIn * std::sin(a0));
        glVertex3f(kROut * std::cos(a0), kLineY, -kROut * std::sin(a0));
        glVertex3f(kROut * std::cos(a1), kLineY, -kROut * std::sin(a1));
        glVertex3f(kRIn * std::cos(a1), kLineY, -kRIn * std::sin(a1));
    }
    glEnd();

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -hd - 1.15f);
    drawBasketballHoop();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, hd + 1.15f);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    drawBasketballHoop();
    glPopMatrix();

    glPopMatrix();

    // 4. Multi-tier wooden bleachers around the grass & basketball yard (relative to yardMinX / yardMaxZ).
    glPushMatrix();
    glTranslatef(layout.yardMinX + 5.7f, 0.032f, courtCenterZ - 5.5f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawWoodenBleachers(5.6f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(layout.yardMinX + 5.7f, 0.032f, courtCenterZ + 5.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawWoodenBleachers(5.6f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(layout.yardMinX + 6.0f, 0.032f, layout.yardMaxZ - 4.0f);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    drawWoodenBleachers(6.4f);
    glPopMatrix();

    // 5. Outdoor weightlifting & calisthenics workout area on the south-east side of the grass yard.
    drawOutdoorGym(courtCenterX + 2.0f, layout.yardMaxZ - 9.5f);

    // 6. Bank of 4 standing prison payphones along the west exercise yard fence.
    const float payBaseZ = layout.yardMaxZ - 17.5f;
    glColor3fv(palette::kWalkwayConcrete);
    drawLineQuad(layout.yardMinX + 1.10f, 0.042f, payBaseZ + 2.70f, 2.10f, 7.60f);
    for (int i = 0; i < 4; ++i) {
        glPushMatrix();
        glTranslatef(layout.yardMinX + 0.85f, 0.042f, payBaseZ + static_cast<float>(i) * 1.80f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        drawYardPayphone();
        glPopMatrix();
    }
}

void drawPrisonTree(float scale) {
    glPushMatrix();
    glScalef(scale, scale, scale);
    // Recursive L-system fractal shade tree (depth 3, 40 branches, 27 leaf clusters).
    drawRecursiveBranch(3, 1.65f, 0.24f, 0);
    glPopMatrix();
}

void drawSecurityLampPost(float heightScale) {
    const float poleH = 6.20f * heightScale;

    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.25f, 0.0f);
    glScalef(0.40f, 0.50f, 0.40f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.50f + poleH * 0.5f, 0.0f);
    glScalef(0.13f, poleH, 0.13f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    const float topY = 0.50f + poleH;
    glPushMatrix();
    glTranslatef(0.0f, topY - 0.10f, 0.0f);
    glRotatef(62.0f, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, 0.72f, 0.0f);
    glScalef(0.09f, 1.44f, 0.09f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    const float headY = topY + 1.44f * std::cos(62.0f * kPi / 180.0f) - 0.12f;
    const float headZ = 1.44f * std::sin(62.0f * kPi / 180.0f);
    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(0.0f, headY, headZ);
    glScalef(0.38f, 0.14f, 0.72f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSearchlightLens);
    glPushMatrix();
    glTranslatef(0.0f, headY - 0.075f, headZ);
    glScalef(0.30f, 0.03f, 0.60f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawCourtyardDetails(const PrisonLayout& layout) {
    // 1. Fenced Exercise Yard (Basketball Court, Bleachers, Outdoor Gym & 4 Payphones).
    drawExerciseYard(layout);

    // 2. Protected Prisoner Visitation Corridor linking Cellblock west door to Admin Building inmate room.
    drawPrisonerVisitationCorridor(layout);

    // 3. Cantilevered Sheared Security Waiting Shelter (glMultMatrixf custom shear matrix).
    glPushMatrix();
    glTranslatef(layout.shelterX, 0.0f, layout.shelterZ);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawShearedSecurityShelter();
    glPopMatrix();

    // 5. Central Plaza Pedestrian Inspection Arch & Front-East Armored Transport Van Bay.
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, layout.checkpointZ);
    drawCentralSecurityCheckpoint();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(layout.patrolBayX, 0.0f, layout.patrolBayZ);
    drawTransportVehicleBay();
    glPopMatrix();

    // 5. Recursive L-system fractal trees placed asymmetrically across the non-prisoner lawns.
    for (const TreeSpec& t : layout.trees) {
        glPushMatrix();
        glTranslatef(t.x, 0.0f, t.z);
        glRotatef(t.yawDeg, 0.0f, 1.0f, 0.0f);
        drawPrisonTree(t.scale);
        glPopMatrix();
    }

    // 3. Reusable compound security floodlight poles (12 instances).
    for (const SecurityLampSpec& l : layout.securityLamps) {
        glPushMatrix();
        glTranslatef(l.x, 0.0f, l.z);
        glRotatef(l.yawDeg, 0.0f, 1.0f, 0.0f);
        drawSecurityLampPost(l.heightScale);
        glPopMatrix();
    }
}

void drawCourtyardGlass(const PrisonLayout& layout) {
    auto glassRun = [](float x0, float z0, float x1, float z1) {
        const float dx = x1 - x0;
        const float dz = z1 - z0;
        const float len = std::sqrt(dx * dx + dz * dz);
        if (len < 0.2f) return;
        const float nx = -dz / len;
        const float nz = dx / len;
        glNormal3f(nx, 0.0f, nz);
        glVertex3f(x0, 0.28f, z0);
        glVertex3f(x1, 0.28f, z1);
        glVertex3f(x1, 3.16f, z1);
        glVertex3f(x0, 3.16f, z0);
    };

    const float xMin = layout.yardMinX, xMax = layout.yardMaxX;
    const float zMin = layout.yardMinZ, zMax = layout.yardMaxZ;
    const float chuteX0 = xMin + 1.10f, chuteX1 = xMin + 3.30f;
    const float cellFrontZ = layout.cellblock.z + layout.cellblock.depth * 0.5f;

    const float northLaneBot = cellFrontZ + 2.40f;
    const float northLaneTop = cellFrontZ + 0.50f;
    const float westOuterX = -(layout.halfW - 2.00f);
    const float westInnerX = westOuterX + 1.80f;
    const float admNorthZ = layout.adminBuilding.z - 7.05f;
    const float admSouthZ = layout.adminBuilding.z - 5.25f;
    const float admWestWallX = layout.adminBuilding.x - 5.50f;

    glColor4f(0.45f, 0.70f, 0.85f, 0.25f);
    glBegin(GL_QUADS);
    // Exercise yard perimeter & entrance chute
    glassRun(xMin, zMin, chuteX0, zMin);
    glassRun(chuteX1, zMin, xMax, zMin);
    glassRun(xMax, zMin, xMax, zMax);
    glassRun(xMin, zMax, xMax, zMax);
    glassRun(xMin, zMin, xMin, zMax);
    glassRun(chuteX0, cellFrontZ, chuteX0, zMin);
    glassRun(chuteX1, cellFrontZ, chuteX1, zMin);

    // Prisoner visitation corridor
    glassRun(-13.80f, cellFrontZ, -13.80f, northLaneTop);
    glassRun(-13.80f, northLaneTop, westOuterX, northLaneTop);
    glassRun(westOuterX, northLaneTop, westOuterX, admSouthZ);
    glassRun(westOuterX, admSouthZ, admWestWallX, admSouthZ);
    glassRun(-11.60f, cellFrontZ, -11.60f, northLaneBot);
    glassRun(-11.60f, northLaneBot, westInnerX, northLaneBot);
    glassRun(westInnerX, northLaneBot, westInnerX, admNorthZ);
    glassRun(westInnerX, admNorthZ, admWestWallX, admNorthZ);
    glEnd();
}

}  // namespace team24
