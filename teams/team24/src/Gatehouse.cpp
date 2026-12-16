#include "Gatehouse.h"

#include <citylab/CityLab.h>

#include "BuildingShared.h"
#include "Signboard.h"

namespace team24 {
namespace {

using namespace citylab;

constexpr float kPlinthW = 6.20f;
constexpr float kPlinthH = 0.28f;
constexpr float kPlinthD = 5.60f;
constexpr float kBoothW = 5.20f;
constexpr float kBoothD = 4.60f;
constexpr float kWallThick = 0.22f;
constexpr float kWallH = 3.10f;
constexpr float kWinMinY = 1.05f;
constexpr float kWinMaxY = 2.42f;
constexpr float kDoorMinZ = 0.65f;
constexpr float kDoorMaxZ = 2.00f;
constexpr float kDoorH = 2.25f;

void drawGatehouseInterior() {
    // 1. Tiled interior floor and ceiling underside.
    glColor3fv(palette::kInteriorFloor);
    glPushMatrix();
    glTranslatef(0.0f, kPlinthH + 0.01f, 0.0f);
    shapes::plane(kBoothW - 0.3f, kBoothD - 0.3f);
    glPopMatrix();

    // 2. Security guard console desk facing the vehicle lane (-x) and entrance (+z).
    glPushMatrix();
    glTranslatef(-1.15f, kPlinthH, -1.05f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    drawOfficeDeskSet(1.85f);
    glPopMatrix();

    // 3. Secondary radio/CCTV rack along the east interior wall (+x).
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(kBoothW * 0.5f - 0.42f, kPlinthH + 1.05f, -0.60f);
    glScalef(0.44f, 2.10f, 1.20f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Key cabinet & indicator lamps on the locker.
    glColor3fv(palette::kConcreteLight);
    glPushMatrix();
    glTranslatef(kBoothW * 0.5f - 0.42f, kPlinthH + 1.25f, 0.90f);
    glScalef(0.40f, 1.40f, 0.85f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawOpenBoothDoor(float doorAngleDeg) {
    constexpr float kDoorW = kDoorMaxZ - kDoorMinZ;  // 1.35 m
    // Door sits in -x wall at local x = -kBoothW/2, z in [kDoorMinZ, kDoorMaxZ].
    // Hinge p at (0, 0, kDoorMaxZ) so rotating inward opens cleanly inside without blocking sidewalk.
    constexpr float px = 0.0f;
    constexpr float py = 0.0f;
    constexpr float pz = kDoorMaxZ;

    glPushMatrix();
    glTranslatef(-kBoothW * 0.5f, kPlinthH, 0.0f);
    glTranslatef(px, py, pz);                  // T(p)
    glRotatef(doorAngleDeg, 0.0f, 1.0f, 0.0f); // R
    glTranslatef(-px, -py, -pz);               // T(-p)

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, (kDoorH - 0.05f) * 0.5f, kDoorMinZ + kDoorW * 0.5f);
    glScalef(0.07f, kDoorH - 0.05f, kDoorW - 0.04f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Door handle.
    glColor3fv(palette::kBarbedWire);
    glPushMatrix();
    glTranslatef(-0.06f, 1.02f, kDoorMinZ + 0.16f);
    glScalef(0.06f, 0.24f, 0.05f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPopMatrix();
}

void drawCheckpointBooth(unsigned int signTexture, bool signOnFrontEdge) {
    // 1. Concrete foundation plinth (0.28 m high -> player steps straight up onto floor).
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, kPlinthH * 0.5f, 0.0f);
    glScalef(kPlinthW, kPlinthH, kPlinthD);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 2. Four cutout exterior walls with open windows and open doorway on -x face.
    // Front (+z) and Back (-z) walls (local x in [-kBoothW/2, +kBoothW/2]).
    const std::vector<WallOpening> frontBackOpenings = {
        {-1.90f, -0.25f, kWinMinY, kWinMaxY},
        {0.25f, 1.90f, kWinMinY, kWinMaxY},
    };
    for (const float sz : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, kPlinthH, sz * (kBoothD * 0.5f - kWallThick * 0.5f));
        drawWallWithOpenings(kBoothW, 0.0f, kWallH, kWallThick, frontBackOpenings, palette::kTowerCabinWall);
        glPopMatrix();
    }

    // West (-x) wall facing vehicle lane: window on -z half + open doorway on +z half!
    // Wall rotated -90 around y maps wall-local +x -> booth +z!
    const std::vector<WallOpening> westOpenings = {
        {-1.80f, 0.10f, kWinMinY, kWinMaxY},
        {kDoorMinZ, kDoorMaxZ, 0.0f, kDoorH},
    };
    glPushMatrix();
    glTranslatef(-kBoothW * 0.5f + kWallThick * 0.5f, kPlinthH, 0.0f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    drawWallWithOpenings(kBoothD - 2.0f * kWallThick, 0.0f, kWallH, kWallThick, westOpenings,
                         palette::kTowerCabinWall);
    glPopMatrix();

    // East (+x) wall: two windows.
    const std::vector<WallOpening> eastOpenings = {
        {-1.80f, -0.20f, kWinMinY, kWinMaxY},
        {0.20f, 1.80f, kWinMinY, kWinMaxY},
    };
    glPushMatrix();
    glTranslatef(kBoothW * 0.5f - kWallThick * 0.5f, kPlinthH, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawWallWithOpenings(kBoothD - 2.0f * kWallThick, 0.0f, kWallH, kWallThick, eastOpenings,
                         palette::kTowerCabinWall);
    glPopMatrix();

    // 3. Opaque perimeter steel frames around the see-through window openings.
    const float winMidY = kPlinthH + 0.5f * (kWinMinY + kWinMaxY);
    const float winH = kWinMaxY - kWinMinY;
    for (const float sz : {-1.0f, 1.0f}) {
        for (const float wx : {-1.075f, 1.075f}) {
            glPushMatrix();
            glTranslatef(wx, winMidY, sz * (kBoothD * 0.5f - kWallThick * 0.5f));
            if (sz < 0.0f) glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            drawBarredWindowFrame(1.65f, winH, 0, false);
            glPopMatrix();
        }
    }
    glPushMatrix();
    glTranslatef(-kBoothW * 0.5f + kWallThick * 0.5f, winMidY, -0.85f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    drawBarredWindowFrame(1.90f, winH, 0, false);
    glPopMatrix();
    for (const float wz : {-1.00f, 1.00f}) {
        glPushMatrix();
        glTranslatef(kBoothW * 0.5f - kWallThick * 0.5f, winMidY, wz);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        drawBarredWindowFrame(1.60f, winH, 0, false);
        glPopMatrix();
    }

    // 4. Furnished interior + open door.
    drawGatehouseInterior();

    // 5. Cantilevered overhang canopy extending over the vehicle lane (-x) supported by 2 steel columns.
    const float roofY = kPlinthH + kWallH;
    glColor3fv(palette::kTowerRoof);
    glPushMatrix();
    glTranslatef(-1.10f, roofY + 0.16f, 0.0f);
    glScalef(7.80f, 0.32f, 6.20f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    for (const float sz : {-2.40f, 2.40f}) {
        glPushMatrix();
        glTranslatef(-4.55f, roofY * 0.5f, sz);
        glScalef(0.18f, roofY, 0.18f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 6. Rooftop HVAC unit, beacon, antenna, and "SECURITY GATE" rooftop signboard!
    const float roofTopY = roofY + 0.32f;
    glColor3fv(palette::kConcreteLight);
    glPushMatrix();
    glTranslatef(0.80f, roofTopY + 0.28f, -1.10f);
    glScalef(1.30f, 0.56f, 1.10f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(1.50f, roofTopY, -1.30f);
    shapes::cylinder(0.035f, 1.45f, 6, true);
    glPopMatrix();

    glColor3fv(palette::kBeaconRed);
    glPushMatrix();
    glTranslatef(1.50f, roofTopY + 1.48f, -1.30f);
    shapes::box(0.18f, 0.18f, 0.18f);
    glPopMatrix();

    // Rooftop signboard placed on the street-facing edge of the canopy.
    glPushMatrix();
    glTranslatef(-1.10f, roofTopY, signOnFrontEdge ? 2.65f : -2.65f);
    drawRooftopSign(signTexture, 5.40f, 1.25f, 0.35f);
    glPopMatrix();

    // Safety yellow bollard posts protecting the canopy columns.
    glColor3fv(palette::kSafetyYellow);
    for (const float sz : {-2.75f, 2.75f}) {
        glPushMatrix();
        glTranslatef(-4.55f, 0.0f, sz);
        shapes::cylinder(0.10f, 0.95f, 8, true);
        glPopMatrix();
    }
}

}  // namespace

void drawBoomBarrier(float angleDeg) {
    // Pedestal housing in local coordinates (base at y = 0).
    glColor3fv(palette::kSafetyYellow);
    glPushMatrix();
    glTranslatef(0.0f, 0.56f, 0.0f);
    glScalef(0.46f, 1.12f, 0.46f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 1.15f, 0.0f);
    glScalef(0.50f, 0.08f, 0.50f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Mechanical pivot hinge p in the barrier's local coordinate frame.
    constexpr float px = -0.18f;
    constexpr float py = 0.94f;
    constexpr float pz = 0.25f;

    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(px, py, pz - 0.06f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    shapes::cylinder(0.11f, 0.14f, 8, true);
    glPopMatrix();

    // Section 3 (Pivot Rotation #1): Rotate 5.20 m boom arm around hinge p = (-0.18, 0.94, 0.25)
    // so opposing dual barriers cover 100% of the wide main entry road to the centerline.
    glPushMatrix();
    glTranslatef(px, py, pz);                  // T(p)
    glRotatef(angleDeg, 0.0f, 0.0f, 1.0f);     // R
    glTranslatef(-px, -py, -pz);               // T(-p)

    constexpr int kStripeCount = 7;
    constexpr float kArmLen = 5.20f;
    constexpr float kSegLen = kArmLen / static_cast<float>(kStripeCount);
    for (int i = 0; i < kStripeCount; ++i) {
        glColor3fv((i % 2 == 0) ? palette::kSafetyRed : palette::kBarrierWhite);
        glPushMatrix();
        glTranslatef(px - (static_cast<float>(i) + 0.5f) * kSegLen, py, pz);
        glScalef(kSegLen, 0.11f, 0.055f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(px + 0.52f, py, pz);
    glScalef(1.04f, 0.12f, 0.08f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(px + 0.90f, py, pz);
    glScalef(0.32f, 0.24f, 0.20f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPopMatrix();
}

void drawSecurityGatehouse(const GatehouseSpec& spec, unsigned int signTexture) {
    glPushMatrix();
    glTranslatef(spec.x, 0.0f, spec.z);
    glRotatef(spec.yawDeg, 0.0f, 1.0f, 0.0f);
    drawCheckpointBooth(signTexture, spec.yawDeg == 0.0f);
    drawOpenBoothDoor(spec.doorAngleDeg);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(spec.barrierX, 0.0f, spec.barrierZ);
    glRotatef(spec.yawDeg, 0.0f, 1.0f, 0.0f);
    drawBoomBarrier(spec.barrierAngleDeg);
    glPopMatrix();
}

void drawGatehouseGlass(const GatehouseSpec& spec) {
    const float winMidY = kPlinthH + 0.5f * (kWinMinY + kWinMaxY);
    const float winH = kWinMaxY - kWinMinY;

    glPushMatrix();
    glTranslatef(spec.x, 0.0f, spec.z);
    glRotatef(spec.yawDeg, 0.0f, 1.0f, 0.0f);

    for (const float sz : {-1.0f, 1.0f}) {
        for (const float wx : {-1.075f, 1.075f}) {
            glPushMatrix();
            glTranslatef(wx, winMidY, sz * (kBoothD * 0.5f - kWallThick * 0.5f));
            if (sz < 0.0f) glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            drawWindowGlassPane(1.65f, winH);
            glPopMatrix();
        }
    }
    glPushMatrix();
    glTranslatef(-kBoothW * 0.5f + kWallThick * 0.5f, winMidY, -0.85f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    drawWindowGlassPane(1.90f, winH);
    glPopMatrix();

    for (const float wz : {-1.00f, 1.00f}) {
        glPushMatrix();
        glTranslatef(kBoothW * 0.5f - kWallThick * 0.5f, winMidY, wz);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        drawWindowGlassPane(1.60f, winH);
        glPopMatrix();
    }

    glPopMatrix();
}

}  // namespace team24
