#include "Buildings.h"

#include "Parts.h"

namespace team08 {

using namespace citylab;

namespace {
constexpr float kRoofSlab = 0.5f;        // mall roof slab thickness
constexpr float kFacadeInset = 0.3f;     // the mall body sits this far behind the facade bays
constexpr float kCanopyRadius = 3.0f;    // entrance canopy, before it is flattened
constexpr float kCanopyLength = 13.0f;
constexpr float kCanopyFlatten = 0.35f;  // y scale of the canopy vault
constexpr float kColumn = 0.5f;          // garage column size

// Garage column grid (garage frame).
constexpr float kColumnXs[] = {-11.7f, -5.6f, 5.6f, 11.7f};
constexpr float kBayWidth = 2.8f;     // one parking space
constexpr float kBayLength = 4.8f;
constexpr float kRowZ = 10.5f;        // the two rows of spaces, at z = -10.5 and +10.5
constexpr float kColumnZs[] = {-14.7f, -5.0f, 5.0f, 14.7f};
constexpr float kRampLength = 16.0f;
constexpr float kRampCentreZ = 5.0f;  // the ramp climbs from z = 13 to z = -3

// The lift tower beside the garage (garage frame).
constexpr float kTowerX = kGarageWidth * 0.5f + 1.6f;
constexpr float kTowerZ = -12.0f;
constexpr float kTowerSize = 3.0f;
constexpr float kTowerHeight = 3.0f * kGarageDeckHeight;

bool insideRamp(float x, float z) {
    const float x0 = -kGarageWidth * 0.5f, x1 = x0 + kRampWidth;
    const float z0 = kRampCentreZ - kRampLength * 0.5f, z1 = kRampCentreZ + kRampLength * 0.5f;
    return x >= x0 - 0.5f && x <= x1 + 0.5f && z >= z0 - 0.5f && z <= z1 + 0.5f;
}

// ---- Mall ----------------------------------------------------------------------

void drawMallShell() {
    glColor3f(0.93f, 0.92f, 0.88f);  // the body behind the facade bays
    glPushMatrix();
    glTranslatef(0.0f, kMallRoofY * 0.5f, 0.0f);
    scaledBox(kMallWidth - 2.0f * kFacadeInset, kMallRoofY, kMallDepth - 2.0f * kFacadeInset);
    glPopMatrix();

    glColor3f(0.62f, 0.62f, 0.60f);  // roof slab
    glPushMatrix();
    glTranslatef(0.0f, kMallRoofY + kRoofSlab * 0.5f, 0.0f);
    scaledBox(kMallWidth + 0.4f, kRoofSlab, kMallDepth + 0.4f);
    glPopMatrix();

    glColor3f(0.50f, 0.68f, 0.78f);  // skylights over the shopping galleries
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * 15.5f, kMallRoofY + kRoofSlab + 0.25f, 4.0f);
        scaledBox(11.0f, 0.5f, 5.0f);
        glPopMatrix();
    }

    glColor3f(0.88f, 0.87f, 0.83f);  // parapet around the roof
    const float parapetY = kMallRoofY + kRoofSlab + 0.5f;
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, parapetY, side * (kMallDepth * 0.5f + 0.05f));
        scaledBox(kMallWidth + 0.4f, 1.0f, 0.3f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(side * (kMallWidth * 0.5f + 0.05f), parapetY, 0.0f);
        scaledBox(0.3f, 1.0f, kMallDepth + 0.4f);
        glPopMatrix();
    }

    glColor3f(0.60f, 0.62f, 0.64f);  // air-conditioning units on the roof
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * 17.0f, kMallRoofY + kRoofSlab + 0.8f, -9.0f);
        scaledBox(4.0f, 1.6f, 3.0f);
        glPopMatrix();
    }
}

// One storey: its slab band and its facade bays (the third level of the
// mall's hierarchy). Drawn in the floor frame: origin on the floor, at the
// centre of the mall.
void drawMallFloor(int floor) {
    if (floor > 0) {
        glColor3f(0.85f, 0.85f, 0.83f);  // slab band between two storeys
        glPushMatrix();
        glTranslatef(0.0f, 0.3f, 0.0f);
        scaledBox(kMallWidth, 0.6f, kMallDepth);
        glPopMatrix();
    }

    // Front facade: shop bays, and the two entrance bays in the middle of the ground floor.
    const float bayWidth = kMallWidth / static_cast<float>(kMallFrontBays);
    for (int b = 0; b < kMallFrontBays; ++b) {
        const float x = -kMallWidth * 0.5f + bayWidth * (static_cast<float>(b) + 0.5f);
        const bool entrance = floor == 0 && (b == kMallFrontBays / 2 - 1 || b == kMallFrontBays / 2);
        glPushMatrix();
        glTranslatef(x, 0.0f, kMallDepth * 0.5f - kFacadeInset);  // bay frame
        if (entrance) {
            drawEntranceBay(bayWidth, kMallFloorHeight, kDoorOpenDegrees);
        } else {
            drawFacadeBay(bayWidth, kMallFloorHeight, floor == 0 ? b : -1);
        }
        glPopMatrix();
    }

    // Side facades: the same bay, turned to face -x and +x.
    const float sideBayWidth = kMallDepth / static_cast<float>(kMallSideBays);
    for (float side : {-1.0f, 1.0f}) {
        for (int b = 0; b < kMallSideBays; ++b) {
            const float z = -kMallDepth * 0.5f + sideBayWidth * (static_cast<float>(b) + 0.5f);
            glPushMatrix();
            glTranslatef(side * (kMallWidth * 0.5f - kFacadeInset), 0.0f, z);
            glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
            drawFacadeBay(sideBayWidth, kMallFloorHeight, floor == 0 ? b + 2 : -1);
            glPopMatrix();
        }
    }
}

void drawEntranceCanopy() {
    const float canopyZ = kMallDepth * 0.5f + kCanopyRadius;

    glColor3f(0.70f, 0.85f, 0.88f);  // a flattened barrel vault over the entrance
    glPushMatrix();
    glTranslatef(0.0f, kMallFloorHeight + 0.1f, canopyZ);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);         // its axis along x
    glScalef(1.0f, kCanopyFlatten, 1.0f);       // flattened arch
    barrelVault(kCanopyRadius, kCanopyLength, 12);
    glPopMatrix();

    glColor3f(0.85f, 0.85f, 0.85f);  // two columns at the front edge
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * (kCanopyLength * 0.5f - 0.6f), 0.0f, canopyZ + kCanopyRadius - 0.6f);
        shapes::cylinder(0.15f, kMallFloorHeight + 0.1f, 12);
        glPopMatrix();
    }
}

// ---- Food court -------------------------------------------------------------------

void drawFoodCourtBuilding() {
    const float W = kFoodCourtWidth, D = kFoodCourtDepth, H = kFoodCourtWallHeight;

    glColor3f(0.82f, 0.80f, 0.76f);  // floor slab
    glPushMatrix();
    glTranslatef(0.0f, 0.15f, 0.0f);
    scaledBox(W, 0.3f, D);
    glPopMatrix();

    glColor3f(0.95f, 0.90f, 0.80f);  // back and side walls
    glPushMatrix();
    glTranslatef(0.0f, H * 0.5f, -D * 0.5f + 0.2f);
    scaledBox(W, H, 0.4f);
    glPopMatrix();
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * (W * 0.5f - 0.2f), H * 0.5f, 0.0f);
        scaledBox(0.4f, H, D);
        glPopMatrix();
    }

    // Glass front, six bays.
    const int bays = 6;
    const float bayWidth = (W - 0.8f) / static_cast<float>(bays);
    for (int i = 0; i < bays; ++i) {
        glPushMatrix();
        glTranslatef(-W * 0.5f + 0.4f + bayWidth * (static_cast<float>(i) + 0.5f), 0.3f, D * 0.5f - 0.3f);
        drawFacadeBay(bayWidth, H - 0.3f, -1);
        glPopMatrix();
    }

    glColor3f(0.80f, 0.78f, 0.74f);  // roof slab
    glPushMatrix();
    glTranslatef(0.0f, H + 0.25f, 0.0f);
    scaledBox(W + 0.4f, 0.5f, D + 0.4f);
    glPopMatrix();

    // Three barrel vaults side by side make the roof.
    const float r = W / (2.0f * static_cast<float>(kFoodCourtVaults));
    for (int i = 0; i < kFoodCourtVaults; ++i) {
        if (i % 2 == 0) glColor3f(0.30f, 0.62f, 0.62f);
        else glColor3f(0.92f, 0.92f, 0.90f);
        glPushMatrix();
        glTranslatef(-W * 0.5f + r * (2.0f * static_cast<float>(i) + 1.0f), H + 0.5f, 0.0f);
        barrelVault(r - 0.1f, D, 12);
        glPopMatrix();
    }

    // Awning over the glass front: a thin wedge tilted down about its hinge,
    // the top back edge where it meets the wall. In the awning's frame
    // (origin at the centre of its base, after scaling) p = (0, t, -d/2).
    glColor3f(0.95f, 0.55f, 0.20f);
    glPushMatrix();
    glTranslatef(0.0f, kAwningY, D * 0.5f + kAwningDepth * 0.5f);   // the awning frame
    glTranslatef(0.0f, kAwningThickness, -kAwningDepth * 0.5f);      // T(p)
    glRotatef(kAwningTiltDegrees, 1.0f, 0.0f, 0.0f);                 // R
    glTranslatef(0.0f, -kAwningThickness, kAwningDepth * 0.5f);      // T(-p)
    glScalef(kAwningWidth, kAwningThickness, kAwningDepth);          // S
    wedge(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3f(0.85f, 0.25f, 0.30f);  // name board on the front edge of the roof
    glPushMatrix();
    glTranslatef(0.0f, H + 1.2f, D * 0.5f + 0.35f);
    scaledBox(9.0f, 1.2f, 0.2f);
    glPopMatrix();

    // Planters along the front of the terrace, with a gap in the middle.
    const float planterXs[] = {-10.5f, -7.0f, -3.5f, 3.5f, 7.0f, 10.5f};
    for (float x : planterXs) {
        glPushMatrix();
        glTranslatef(x, 0.0f, D * 0.5f + 14.0f);
        drawPlanter();
        glPopMatrix();
    }
}

}  // namespace

// ---- Public drawing functions ---------------------------------------------------

void drawDomeLandmark(const RevolvedDome& dome) {
    const float plinth = 0.4f;
    const float baseY = plinth + kDrumHeight;

    glColor3f(0.78f, 0.78f, 0.76f);  // plinth
    shapes::cylinder(kDomeRadius + 1.2f, plinth, 40);

    glColor3f(0.96f, 0.95f, 0.92f);  // drum
    glPushMatrix();
    glTranslatef(0.0f, plinth, 0.0f);
    shapes::cylinder(kDomeRadius + 0.15f, kDrumHeight, 40);
    glPopMatrix();

    glColor3f(0.85f, 0.85f, 0.82f);  // pilasters around the drum
    for (int k = 0; k < 12; ++k) {
        glPushMatrix();
        glRotatef(30.0f * static_cast<float>(k), 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, plinth + kDrumHeight * 0.5f, kDomeRadius + 0.2f);
        scaledBox(0.35f, kDrumHeight, 0.2f);
        glPopMatrix();
    }

    glColor3f(0.85f, 0.68f, 0.25f);  // gilded ring at the foot of the dome
    glPushMatrix();
    glTranslatef(0.0f, baseY, 0.0f);
    shapes::torus(kDomeRadius + 0.15f, 0.22f, 40, 8);
    glPopMatrix();

    glColor3f(0.55f, 0.78f, 0.86f);  // the glass dome, a surface of revolution
    glPushMatrix();
    glTranslatef(0.0f, baseY, 0.0f);
    dome.draw();

    glTranslatef(0.0f, kDomeHeight - 0.25f, 0.0f);  // lantern on top
    glColor3f(0.96f, 0.95f, 0.92f);
    shapes::cylinder(1.0f, 1.4f, 16);
    glTranslatef(0.0f, 1.4f, 0.0f);
    glColor3f(0.85f, 0.68f, 0.25f);
    glPushMatrix();
    glScalef(1.2f / kDomeRadius, 0.9f / kDomeHeight, 1.2f / kDomeRadius);  // the same dome, small
    dome.draw();
    glPopMatrix();
    glTranslatef(0.0f, 0.8f, 0.0f);
    shapes::cone(0.22f, 3.0f, 12);  // spire
    glPopMatrix();
}

void drawMall(const SiteLayout& layout, const RevolvedDome& dome) {
    const Placement& mall = layout.mall;

    // Level 1: the mall frame. Moving or turning the whole mall (dome
    // included) is a change to these two lines only.
    glPushMatrix();
    glTranslatef(mall.x, mall.y, mall.z);
    glRotatef(mall.yaw, 0.0f, 1.0f, 0.0f);

    drawMallShell();

    for (int floor = 0; floor < kMallFloors; ++floor) {
        glPushMatrix();
        glTranslatef(0.0f, kMallFloorHeight * static_cast<float>(floor), 0.0f);  // level 2: the floor frame
        drawMallFloor(floor);                                                     // level 3: its bays
        glPopMatrix();
    }

    drawEntranceCanopy();

    glPushMatrix();
    glTranslatef(0.0f, kMallRoofY + kRoofSlab, 0.0f);  // the roof frame
    drawDomeLandmark(dome);
    glPopMatrix();

    glPopMatrix();
}

void drawFoodCourt(const SiteLayout& layout) {
    const Placement& fc = layout.foodCourt;
    glPushMatrix();
    glTranslatef(fc.x, fc.y, fc.z);
    glRotatef(fc.yaw, 0.0f, 1.0f, 0.0f);
    drawFoodCourtBuilding();
    glPopMatrix();

    for (const Placement& t : layout.tables) {  // terrace tables, in the plot frame
        glPushMatrix();
        glTranslatef(t.x, t.y, t.z);
        glRotatef(t.yaw, 0.0f, 1.0f, 0.0f);
        drawTableSet();
        glPopMatrix();
    }
}

void drawGarage(const SiteLayout& layout) {
    const Placement& g = layout.garage;
    const float W = kGarageWidth, D = kGarageDepth, h = kGarageDeckHeight;
    const float topY = h * static_cast<float>(kGarageUpperDecks);

    glPushMatrix();
    glTranslatef(g.x, g.y, g.z);
    glRotatef(g.yaw, 0.0f, 1.0f, 0.0f);

    glColor3f(0.32f, 0.33f, 0.35f);  // ground level floor
    glPushMatrix();
    glTranslatef(0.0f, 0.04f, 0.0f);
    scaledBox(W, 0.08f, D);
    glPopMatrix();

    glColor3f(0.75f, 0.74f, 0.72f);  // columns, from the ground to the top deck
    for (float x : kColumnXs) {
        for (float z : kColumnZs) {
            if (insideRamp(x, z)) continue;
            glPushMatrix();
            glTranslatef(x, topY * 0.5f, z);
            scaledBox(kColumn, topY, kColumn);
            glPopMatrix();
        }
    }

    // First deck, with an opening where the ramp comes up.
    const float rampX0 = -W * 0.5f, rampX1 = rampX0 + kRampWidth;
    const float rampTopZ = kRampCentreZ - kRampLength * 0.5f;
    glColor3f(0.70f, 0.70f, 0.68f);
    glPushMatrix();
    glTranslatef((rampX1 + W * 0.5f) * 0.5f, h - 0.15f, 0.0f);
    scaledBox(W * 0.5f - rampX1, 0.3f, D);
    glPopMatrix();
    glPushMatrix();
    glTranslatef((rampX0 + rampX1) * 0.5f, h - 0.15f, (-D * 0.5f + rampTopZ) * 0.5f);
    scaledBox(kRampWidth, 0.3f, rampTopZ + D * 0.5f);
    glPopMatrix();

    // Top deck.
    glColor3f(0.58f, 0.58f, 0.57f);
    glPushMatrix();
    glTranslatef(0.0f, topY - 0.15f, 0.0f);
    scaledBox(W, 0.3f, D);
    glPopMatrix();

    // Parapets around both decks, with a coloured stripe on the front.
    for (int deck = 1; deck <= kGarageUpperDecks; ++deck) {
        const float y = h * static_cast<float>(deck);
        glColor3f(0.86f, 0.86f, 0.84f);
        for (float side : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(0.0f, y + 0.5f, side * (D * 0.5f - 0.1f));
            scaledBox(W, 1.0f, 0.2f);
            glPopMatrix();
            glPushMatrix();
            glTranslatef(side * (W * 0.5f - 0.1f), y + 0.5f, 0.0f);
            scaledBox(0.2f, 1.0f, D);
            glPopMatrix();
        }
        glColor3f(0.20f, 0.45f, 0.75f);
        glPushMatrix();
        glTranslatef(0.0f, y + 0.8f, D * 0.5f - 0.05f);
        scaledBox(W, 0.25f, 0.22f);
        glPopMatrix();
    }

    // Painted parking spaces on every level.
    glColor3f(0.95f, 0.95f, 0.92f);
    for (int level = 0; level <= kGarageUpperDecks; ++level) {
        const float y = (level == 0 ? 0.08f : h * static_cast<float>(level)) + 0.01f;
        for (float rowZ : {-kRowZ, kRowZ}) {
            for (int k = 0; k <= 8; ++k) {
                const float x = -4.0f * kBayWidth + kBayWidth * static_cast<float>(k);
                if (level == 1 && insideRamp(x, rowZ)) continue;  // no lines over the ramp opening
                glPushMatrix();
                glTranslatef(x, y, rowZ);
                scaledBox(0.12f, 0.02f, kBayLength);
                glPopMatrix();
            }
        }
    }

    // The ramp to the first deck, a hand-made wedge.
    glColor3f(0.55f, 0.55f, 0.55f);
    glPushMatrix();
    glTranslatef((rampX0 + rampX1) * 0.5f, 0.0f, kRampCentreZ);
    wedge(kRampWidth, h, kRampLength);
    glPopMatrix();

    for (const CarSlot& car : layout.cars) {  // parked cars
        glPushMatrix();
        glTranslatef(car.at.x, car.at.y, car.at.z);
        glRotatef(car.at.yaw, 0.0f, 1.0f, 0.0f);
        drawCar(car.colour);
        glPopMatrix();
    }

    // Lift and stair tower with a parking sign.
    glColor3f(0.88f, 0.87f, 0.84f);
    glPushMatrix();
    glTranslatef(kTowerX, kTowerHeight * 0.5f, kTowerZ);
    scaledBox(kTowerSize, kTowerHeight, kTowerSize);
    glPopMatrix();
    glColor3f(0.15f, 0.35f, 0.75f);
    glPushMatrix();
    glTranslatef(kTowerX, kTowerHeight - 1.4f, kTowerZ + kTowerSize * 0.5f + 0.06f);
    scaledBox(1.8f, 1.8f, 0.1f);
    glColor3f(1.0f, 1.0f, 1.0f);  // the letter P: a stem and a bowl
    glTranslatef(-0.35f, 0.0f, 0.07f);
    scaledBox(0.25f, 1.3f, 0.04f);
    glTranslatef(0.45f, 0.3f, 0.0f);
    scaledBox(0.65f, 0.6f, 0.04f);
    glPopMatrix();

    glPopMatrix();
}

void drawBarrier(const SiteLayout& layout, bool swappedOrder) {
    const Placement& b = layout.barrier;
    const float boomLength = 2.0f * layout.driveHalfWidth - 0.6f;
    const float boomY = 1.0f;

    glPushMatrix();
    glTranslatef(b.x, b.y, b.z);
    glRotatef(b.yaw, 0.0f, 1.0f, 0.0f);

    glColor3f(0.95f, 0.80f, 0.15f);  // post
    glPushMatrix();
    glTranslatef(0.0f, 0.55f, 0.0f);
    scaledBox(0.35f, 1.1f, 0.35f);
    glPopMatrix();

    // The boom turns up about its hinge at the post. In the boom's frame
    // (origin at its centre) the hinge is p = (-L/2, 0, 0).
    glTranslatef(0.2f + boomLength * 0.5f, boomY, 0.0f);  // the boom frame (closed position)
    if (!swappedOrder) {
        glTranslatef(-boomLength * 0.5f, 0.0f, 0.0f);       // T(p)
        glRotatef(kBoomOpenDegrees, 0.0f, 0.0f, 1.0f);      // R
        glTranslatef(boomLength * 0.5f, 0.0f, 0.0f);        // T(-p)
    } else {
        // Order experiment (key O): R and T(p) swapped. T(p) and T(-p)
        // now cancel, so the boom turns about its own centre instead.
        glRotatef(kBoomOpenDegrees, 0.0f, 0.0f, 1.0f);      // R
        glTranslatef(-boomLength * 0.5f, 0.0f, 0.0f);       // T(p)
        glTranslatef(boomLength * 0.5f, 0.0f, 0.0f);        // T(-p)
    }
    const int stripes = 5;
    const float stripe = boomLength / static_cast<float>(stripes);
    for (int k = 0; k < stripes; ++k) {
        if (k % 2 == 0) glColor3f(0.90f, 0.15f, 0.15f);
        else glColor3f(0.95f, 0.95f, 0.95f);
        glPushMatrix();
        glTranslatef(-boomLength * 0.5f + stripe * (static_cast<float>(k) + 0.5f), 0.0f, 0.0f);
        scaledBox(stripe, 0.12f, 0.12f);
        glPopMatrix();
    }
    glPopMatrix();
}

void addBuildingColliders(Context& ctx, const SiteLayout& layout) {
    // All buildings face +z (yaw 0), so their colliders are plain boxes.
    const Placement& m = layout.mall;
    ctx.addCollider({m.x - kMallWidth * 0.5f, 0.0f, m.z - kMallDepth * 0.5f},
                    {m.x + kMallWidth * 0.5f, kMallRoofY + 1.5f, m.z + kMallDepth * 0.5f});
    for (float side : {-1.0f, 1.0f}) {  // canopy columns
        const float x = m.x + side * (kCanopyLength * 0.5f - 0.6f);
        const float z = m.z + kMallDepth * 0.5f + 2.0f * kCanopyRadius - 0.6f;
        ctx.addCollider({x - 0.2f, 0.0f, z - 0.2f}, {x + 0.2f, kMallFloorHeight, z + 0.2f});
    }

    const Placement& fc = layout.foodCourt;
    ctx.addCollider({fc.x - kFoodCourtWidth * 0.5f, 0.0f, fc.z - kFoodCourtDepth * 0.5f},
                    {fc.x + kFoodCourtWidth * 0.5f, kFoodCourtWallHeight + 4.0f, fc.z + kFoodCourtDepth * 0.5f});

    const Placement& g = layout.garage;
    for (float x : kColumnXs) {
        for (float z : kColumnZs) {
            if (insideRamp(x, z)) continue;
            ctx.addCollider({g.x + x - kColumn * 0.5f, 0.0f, g.z + z - kColumn * 0.5f},
                            {g.x + x + kColumn * 0.5f, kGarageDeckHeight, g.z + z + kColumn * 0.5f});
        }
    }
    ctx.addCollider({g.x - kGarageWidth * 0.5f, 0.0f, g.z + kRampCentreZ - kRampLength * 0.5f},
                    {g.x - kGarageWidth * 0.5f + kRampWidth, kGarageDeckHeight,
                     g.z + kRampCentreZ + kRampLength * 0.5f});
    for (const CarSlot& car : layout.cars) {
        if (car.at.y > 0.0f) continue;  // only the cars on the ground level
        ctx.addCollider({g.x + car.at.x - 1.0f, 0.0f, g.z + car.at.z - 2.2f},
                        {g.x + car.at.x + 1.0f, 1.6f, g.z + car.at.z + 2.2f});
    }
    ctx.addCollider({g.x + kTowerX - kTowerSize * 0.5f, 0.0f, g.z + kTowerZ - kTowerSize * 0.5f},
                    {g.x + kTowerX + kTowerSize * 0.5f, kTowerHeight, g.z + kTowerZ + kTowerSize * 0.5f});

    const Placement& b = layout.barrier;
    ctx.addCollider({b.x - 0.2f, 0.0f, b.z - 0.2f}, {b.x + 0.2f, 1.1f, b.z + 0.2f});
}

}  // namespace team08
