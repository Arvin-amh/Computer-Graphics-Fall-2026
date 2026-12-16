// The indoor aquatic hall: a 25 m competition pool on a podium, a glass
// front, a barrel-vault roof and a grandstand.
//
// Coordinate frames (each defined only relative to its parent):
//   plot  -> hall        T(hall.position) Ry(hall.yaw)        drawAquaticHall
//   hall  -> grandstand  T(0, podium, standFrontZ)             drawGrandstand
//   stand -> row r       T(0, (r+1) * riser, -(r+0.5) * tread)  drawSeatRow
//   row   -> seat s      T(x_s, 0, 0)                           spectatorSeat (leaf)
// Moving or turning `site.hall` moves every part, and the colliders follow.

#include "CustomShapes.h"
#include "Furniture.h"
#include "Primitives.h"
#include "Structures.h"

namespace team14 {

using namespace citylab;
using namespace dims;

namespace {

constexpr float kHalfW = kHallWidth * 0.5f, kHalfD = kHallDepth * 0.5f;
constexpr float kPoolHalfL = kIndoorPoolLength * 0.5f, kPoolHalfW = kIndoorPoolWidth * 0.5f;
constexpr float kPoolFloorY = 0.1f, kWaterY = kPodiumHeight - 0.25f;
constexpr int kLanes = 8;
constexpr float kLaneWidth = kIndoorPoolWidth / kLanes;

// Grandstand: three rows of twenty seats behind the pool.
constexpr int kRows = 3, kSeatsPerRow = 20;
constexpr float kRiser = 0.45f, kTread = 1.0f, kSeatSpacing = 0.7f;
constexpr float kStandWidth = kSeatsPerRow * kSeatSpacing + 1.0f;
constexpr float kStandFrontZ = -kHalfD + kWallThickness + kRows * kTread;

// Front façade: ten window bays across the glass wall.
constexpr int kFacadeBays = 10;
constexpr float kBayWidth = kHallWidth / kFacadeBays;
constexpr float kLowerBayHeight = 4.0f, kUpperBayHeight = kWallHeight - kLowerBayHeight;

// The podium is solid around the pool opening: four blocks.
void drawPodium() {
    const float poolBack = kIndoorPoolZ - kPoolHalfW, poolFront = kIndoorPoolZ + kPoolHalfW;
    setColor(palette::kCoping);
    blockAt({0.0f, 0.0f, (poolFront + kHalfD) * 0.5f}, kHallWidth, kPodiumHeight, kHalfD - poolFront);
    blockAt({0.0f, 0.0f, (poolBack - kHalfD) * 0.5f}, kHallWidth, kPodiumHeight, poolBack + kHalfD);
    blockAt({-(kHalfW + kPoolHalfL) * 0.5f, 0.0f, kIndoorPoolZ}, kHalfW - kPoolHalfL, kPodiumHeight, kIndoorPoolWidth);
    blockAt({(kHalfW + kPoolHalfL) * 0.5f, 0.0f, kIndoorPoolZ}, kHalfW - kPoolHalfL, kPodiumHeight, kIndoorPoolWidth);
}

void drawEntranceStairs() {
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, kHalfD + kEntranceSteps * kEntranceStepDepth);
    setColor(palette::kConcrete);
    steppedPrism(kEntranceSteps, kEntranceStepHeight, kEntranceStepDepth, kEntranceWidth);
    glPopMatrix();
}

void drawIndoorPool() {
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, kIndoorPoolZ);
    setColor(palette::kPoolTile);
    patch(-kPoolHalfL, -kPoolHalfW, kPoolHalfL, kPoolHalfW, kPoolFloorY);
    setColor(palette::kLaneLine);
    for (int i = 0; i < kLanes; ++i) {  // a dark line down the middle of every lane
        const float z = -kPoolHalfW + kLaneWidth * (static_cast<float>(i) + 0.5f);
        patch(-kPoolHalfL + 2.0f, z - 0.12f, kPoolHalfL - 2.0f, z + 0.12f, kPoolFloorY + 0.01f);
    }
    for (int i = 1; i < kLanes; ++i) {  // lane ropes floating on the water
        const float z = -kPoolHalfW + kLaneWidth * static_cast<float>(i);
        setColor(i % 2 ? palette::kRopeRed : palette::kRopeBlue);
        blockAt({0.0f, kWaterY - 0.04f, z}, kIndoorPoolLength, 0.1f, 0.1f);
    }
    for (int i = 0; i < kLanes; ++i) {  // starting blocks at both ends, facing the water
        const float z = -kPoolHalfW + kLaneWidth * (static_cast<float>(i) + 0.5f);
        for (int end = -1; end <= 1; end += 2) {
            glPushMatrix();
            glTranslatef(static_cast<float>(end) * (kPoolHalfL + 0.45f), kPodiumHeight, z);
            glRotatef(end < 0 ? 90.0f : -90.0f, 0.0f, 1.0f, 0.0f);
            startingBlock();
            glPopMatrix();
        }
    }
    beginTransparent(palette::kWater);
    patch(-kPoolHalfL, -kPoolHalfW, kPoolHalfL, kPoolHalfW, kWaterY);
    endTransparent();
    glPopMatrix();
}

// Leaf level of the hierarchy: one row of seats in the row's frame.
void drawSeatRow() {
    for (int s = 0; s < kSeatsPerRow; ++s) {
        glPushMatrix();
        glTranslatef((static_cast<float>(s) - (kSeatsPerRow - 1) * 0.5f) * kSeatSpacing, 0.0f, 0.0f);
        spectatorSeat();
        glPopMatrix();
    }
}

void drawGrandstand() {
    glPushMatrix();
    glTranslatef(0.0f, kPodiumHeight, kStandFrontZ);  // the grandstand in the hall's frame
    setColor(palette::kConcrete);
    steppedPrism(kRows, kRiser, kTread, kStandWidth);
    for (int r = 0; r < kRows; ++r) {
        glPushMatrix();
        glTranslatef(0.0f, kRiser * static_cast<float>(r + 1), -kTread * (static_cast<float>(r) + 0.5f));  // row r
        drawSeatRow();
        glPopMatrix();
    }
    glPopMatrix();
}

void drawSideAndBackWalls() {
    constexpr float kSolidHeight = 5.0f, kBandHeight = 2.4f;
    constexpr float kBeamHeight = kWallHeight - kSolidHeight - kBandHeight;
    for (int side = -1; side <= 1; side += 2) {  // the two long side walls with a clerestory band
        const float x = static_cast<float>(side) * (kHalfW - kWallThickness * 0.5f);
        setColor(palette::kWhiteWall);
        blockAt({x, kPodiumHeight, 0.0f}, kWallThickness, kSolidHeight, kHallDepth);
        setColor(palette::kFrame);
        blockAt({x, kPodiumHeight + kSolidHeight + kBandHeight, 0.0f}, kWallThickness, kBeamHeight, kHallDepth);
        beginTransparent(palette::kGlass);
        blockAt({x, kPodiumHeight + kSolidHeight, 0.0f}, kWallThickness * 0.5f, kBandHeight, kHallDepth);
        endTransparent();
    }
    setColor(palette::kWhiteWall);
    blockAt({0.0f, kPodiumHeight, -kHalfD + kWallThickness * 0.5f}, kHallWidth, kWallHeight, kWallThickness);
    setColor(palette::kAccentBlue);  // a blue band along the podium
    blockAt({0.0f, kPodiumHeight - 0.4f, kHalfD + 0.01f}, kHallWidth, 0.4f, 0.02f);
}

// The glass front: a frame of window bays, the two middle lower bays left
// open for the doors.
void drawFrontFacade() {
    glPushMatrix();
    glTranslatef(0.0f, kPodiumHeight, kHalfD - kWallThickness * 0.5f);  // the façade frame
    for (int b = 0; b < kFacadeBays; ++b) {
        const float x = (static_cast<float>(b) - (kFacadeBays - 1) * 0.5f) * kBayWidth;
        const bool doorBay = (b == kFacadeBays / 2 - 1 || b == kFacadeBays / 2);
        if (!doorBay) {
            glPushMatrix();
            glTranslatef(x, 0.0f, 0.0f);
            windowBay(kBayWidth, kLowerBayHeight);
            glPopMatrix();
        }
        glPushMatrix();
        glTranslatef(x, kLowerBayHeight, 0.0f);
        windowBay(kBayWidth, kUpperBayHeight);
        glPopMatrix();
    }
    // Door surround and a canopy over the entrance.
    setColor(palette::kFrame);
    blockAt({0.0f, kDoorHeight, 0.0f}, 2.0f * kBayWidth, kLowerBayHeight - kDoorHeight, kWallThickness);
    setColor(palette::kAccentBlue);
    blockAt({0.0f, kDoorHeight + 0.2f, 1.5f}, kEntranceWidth + 1.0f, 0.25f, 3.0f);
    glPopMatrix();
}

void drawRoof() {
    constexpr float kOverhang = 0.6f;
    glPushMatrix();
    glTranslatef(0.0f, kPodiumHeight + kWallHeight, 0.0f);
    setColor(palette::kRoof);
    vaultRoof(kHallWidth + 2.0f * kOverhang, kVaultRise, kHallDepth + 2.0f * kOverhang, kVaultThickness, 12);
    // The two arched gable ends: glass at the front, solid at the back.
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, kHalfD - kWallThickness * 0.5f);
    beginTransparent(palette::kGlass);
    archInfill(kHallWidth, kVaultRise - kVaultThickness, 12);
    endTransparent();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -kHalfD + kWallThickness * 0.5f);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    setColor(palette::kWhiteWall);
    archInfill(kHallWidth, kVaultRise - kVaultThickness, 12);
    glPopMatrix();
    // Tie beams under the vault, each tilted about z to follow the arch.
    setColor(palette::kFrame);
    for (int r = -2; r <= 2; ++r) {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, static_cast<float>(r) * kHallDepth * 0.2f);
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(static_cast<float>(side) * kHalfW * 0.5f, kVaultRise * 0.44f, 0.0f);
            glRotatef(static_cast<float>(-side) * 10.8f, 0.0f, 0.0f, 1.0f);
            block(kHalfW + 0.4f, 0.25f, 0.3f);
            glPopMatrix();
        }
        glPopMatrix();
    }
    glPopMatrix();
}

// The name band over the entrance: big blue "waves" of boxes.
void drawNameBand() {
    glPushMatrix();
    glTranslatef(0.0f, kPodiumHeight + kWallHeight - 1.0f, kHalfD + 0.15f);
    setColor(palette::kWhiteWall);
    block(16.0f, 0.9f, 0.2f);
    setColor(palette::kAccentBlue);
    for (int i = 0; i < 7; ++i) {
        glPushMatrix();
        glTranslatef(-6.0f + 2.0f * static_cast<float>(i), 0.45f, 0.12f);
        glRotatef(i % 2 ? 25.0f : -25.0f, 0.0f, 0.0f, 1.0f);
        block(2.1f, 0.18f, 0.05f);
        glPopMatrix();
    }
    glPopMatrix();
}

}  // namespace

void drawAquaticHall(const SiteLayout& site) {
    glPushMatrix();
    applyPlacement(site.hall);  // the hall's frame in the plot
    drawPodium();
    drawEntranceStairs();
    drawIndoorPool();
    drawGrandstand();
    drawSideAndBackWalls();
    drawRoof();
    drawFrontFacade();
    drawNameBand();
    glPopMatrix();
}

}  // namespace team14
