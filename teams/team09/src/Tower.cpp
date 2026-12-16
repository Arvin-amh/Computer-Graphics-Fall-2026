#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "Buildings.h"
#include "Dimensions.h"
#include "Furniture.h"
#include "HandShapes.h"
#include "TowerPlan.h"

namespace team09 {
namespace {

using namespace dim;
using namespace palette;
namespace shapes = citylab::shapes;

constexpr float kFront = kTowerHalfD;
constexpr float kWallH = kFloorHeight - kSlab;  // walls stop under the next slab
constexpr float kPanelWidth = 2.4f;
constexpr float kPanelDepth = 1.6f;
constexpr float kPanelTilt = 28.0f;
constexpr float kWardrobeAngle = 55.0f;
constexpr float kCeilingGlow = 0.18f;  // ceilings stay a little bright at night

constexpr float kWinHalf = 1.15f, kWinBottom = 0.3f, kWinTop = 2.6f;

constexpr float kRoomZ0 = kCorridorHalf + kPartition * 0.5f;
constexpr float kRoomDepth = kInnerD - kRoomZ0;
constexpr float kRoomZ = kRoomZ0 + kRoomDepth * 0.5f;

const float kStairAngle = glm::degrees(std::atan2(kRise, kRun));  // slope of both flights

float floorWidth(int floor) { return 2.0f * floorHalfW(floor); }

float slabHalfW(int level) { return level == 0 ? kTowerHalfW : floorHalfW(level - 1); }

bool isLit(int floor, int bay, bool front) { return (floor * 5 + bay * 3 + (front ? 0 : 2)) % 7 == 0; }

constexpr float kHoleX0 = kCoreX0 + kCoreWall * 0.5f, kHoleX1 = kCoreX1 - kCoreWall * 0.5f;

void drawSlab(float halfW, bool withHole) {
    const float y = -kSlab * 0.5f;
    if (!withHole) {
        block(kFloorStone, 0.0f, y, 0.0f, halfW * 2.0f, kSlab, kFront * 2.0f);
        return;
    }
    block(kFloorStone, 0.0f, y, (kFlightZ0 + kFront) * 0.5f, halfW * 2.0f, kSlab, kFront - kFlightZ0);
    block(kFloorStone, (-halfW + kHoleX0) * 0.5f, y, (-kFront + kFlightZ0) * 0.5f, halfW + kHoleX0, kSlab, kFront + kFlightZ0);
    if (kHoleX1 < halfW)
        block(kFloorStone, (kHoleX1 + halfW) * 0.5f, y, (-kFront + kFlightZ0) * 0.5f, halfW - kHoleX1, kSlab, kFront + kFlightZ0);
}

void drawCeiling(float x0, float x1, float z0, float z1, float y, bool withHole) {
    setGlow(kWall, kCeilingGlow);
    if (!withHole) {
        ceiling(kWall, x0, x1, z0, z1, y);
    } else {
        ceiling(kWall, x0, x1, kFlightZ0, z1, y);
        ceiling(kWall, x0, kHoleX0, z0, kFlightZ0, y);
        if (kHoleX1 < x1) ceiling(kWall, kHoleX1, x1, z0, kFlightZ0, y);
    }
    setGlow(kWall, 0.0f);
}

//  facade: one bay
void drawWindowFrame(float curtainShift) {
    block(kCharcoal, 0.0f, kWinTop + 0.05f, 0.08f, 2.5f, 0.10f, 0.14f);      // frame top
    block(kCharcoal, 0.0f, kWinBottom - 0.05f, 0.08f, 2.5f, 0.10f, 0.14f);   // frame bottom
    block(kSand, -0.95f + curtainShift, 1.45f, 0.075f, 0.40f, 2.2f, 0.03f);  // sliding sun screen
}

void drawBalcony() {
    block(kWhite, 0.0f, 0.06f, 0.60f, 3.3f, 0.14f, 1.2f);  // slab
    block(kTeal, 0.0f, 0.55f, 1.17f, 3.2f, 0.78f, 0.04f);  // guard
    block(kGold, 0.0f, 1.00f, 1.17f, 3.3f, 0.07f, 0.08f);  // hand rail
}

// Rooms differ by a rule (screen position, plant), not by hand-written data.
void drawBay(int floor, int bay, bool front) {
    const int seed = floor * 5 + bay * 3;
    drawWindowFrame((seed % 3) * 0.28f);
    if (front) {
        drawBalcony();
        if (bay % 2 == 0) block(kWalnut, -1.68f, 1.55f, 0.45f, 0.10f, 3.1f, 0.9f);  // timber fin
        if (seed % 4 == 1) {
            block(kCharcoal, 1.15f, 0.30f, 0.85f, 0.35f, 0.34f, 0.35f);
            block(kLeaf, 1.15f, 0.70f, 0.85f, 0.45f, 0.45f, 0.45f);
        }
    } else {
        block(kWhite, 0.0f, kWinBottom, 0.12f, 2.5f, 0.1f, 0.24f);  // sill
        block(kWalnut, 0.0f, 2.85f, 0.25f, 2.7f, 0.10f, 0.5f);      // sun shade
    }
}

//  facade: one wall of a floor 

void drawFacade(int floor, bool front) {
    const int bays = kBays[floor];
    const int coreBay = floorPlan(floor).coreBay;
    const float w = floorWidth(floor), z = kFront - kFacade * 0.5f;
    block(kWall, 0.0f, kWinBottom * 0.5f, z, w, kWinBottom, kFacade);                        // sill band
    solid(kWall, 0.0f, (kWinTop + kWallH) * 0.5f, z, w, kWallH - kWinTop, kFacade);          // head band
    const float pier = kBay - 2.0f * kWinHalf, winH = kWinTop - kWinBottom, winY = (kWinBottom + kWinTop) * 0.5f;
    block(kWall, -w * 0.5f + pier * 0.25f, winY, z, pier * 0.5f, winH, kFacade);             // first half pier
    for (int i = 0; i < bays; ++i) {
        const float x = (i - (bays - 1) * 0.5f) * kBay;
        const bool last = i == bays - 1;
        block(kWall, x + kWinHalf + (last ? pier * 0.25f : pier * 0.5f), winY, z, last ? pier * 0.5f : pier, winH, kFacade);
        // The back of the stair core gets no window: the landing would cut across it.
        const bool core = !front && bays - 1 - i == coreBay;
        glPushMatrix();
        glTranslatef(x, 0.0f, kFront);  // T(bay)
        if (core) block(kWall, 0.0f, winY, -kFacade * 0.5f, 2.0f * kWinHalf, winH, kFacade);
        else drawBay(floor, i, front);
        glPopMatrix();
    }
}

void drawEndWall(int floor, float side) {
    const float x = side * floorWidth(floor) * 0.5f;
    block(kWall, x - side * (kEndWall * 0.5f - 0.01f), kWallH * 0.5f, 0.0f, kEndWall + 0.02f, kWallH, kFront * 2.0f - 0.02f);
    for (float z : {-4.2f, 0.0f, 4.2f}) {  // dark glass strips on the outside
        block(kGlass, x + side * 0.04f, 1.65f, z, 0.08f, 2.1f, 2.2f);
        block(kGold, x + side * 0.12f, 0.55f, z, 0.24f, 0.10f, 2.5f);
    }
    lamp(kAqua, x + side * 0.08f, 1.6f, kFront - 0.2f, 0.08f, kFloorHeight, 0.08f);  // corner light
}

//  level 2: the shell of one guest floor 
void drawFloorShell(int floor) {
    const float w = floorWidth(floor);
    drawSlab(slabHalfW(floor), true);
    block(kStone, 0.0f, 0.04f, -kFront - 0.1f, slabHalfW(floor) * 2.0f + 0.4f, 0.22f, 0.4f);  // slab edge, back
    block(kStone, 0.0f, 0.04f, kFront + 0.1f, w + 0.4f, 0.22f, 0.3f);                          // slab edge, front
    drawFacade(floor, true);
    glPushMatrix();
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);  // the same facade code, turned to the back
    drawFacade(floor, false);
    glPopMatrix();
    drawEndWall(floor, -1.0f);
    drawEndWall(floor, 1.0f);
}

void drawPanes(int floor, bool seeThrough) {
    const int bays = kBays[floor], coreBay = floorPlan(floor).coreBay;
    for (int i = 0; i < bays; ++i) {
        const float x = (i - (bays - 1) * 0.5f) * kBay;
        for (float side : {1.0f, -1.0f}) {
            const bool front = side > 0.0f;
            if (!front && i == coreBay) continue;  // the back is not turned here: bay i is at +x
            const float z = side * (kFront + 0.03f);
            if (seeThrough) pane(x, 1.45f, z, 2.3f, 2.3f, 0.04f);
            else if (isLit(floor, i, front)) lamp(kWarmLight, x, 1.45f, z, 2.3f, 2.3f, 0.06f, 0.45f);
            else block(kGlass, x, 1.45f, z, 2.3f, 2.3f, 0.06f);
        }
    }
}

void drawRoofTerrace(float width) {
    block(kDeck, 0.0f, 0.12f, 0.0f, width, 0.12f, kFront * 2.0f);
    block(kTeal, 0.0f, 0.65f, kFront, width, 0.9f, 0.06f);
    block(kGold, 0.0f, 1.13f, kFront, width, 0.08f, 0.1f);
    for (float z : {-4.0f, 3.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, 0.18f, z);
        glRotatef(z * 7.0f, 0.0f, 1.0f, 0.0f);
        drawPlant(1.6f);
        glPopMatrix();
    }
}

void drawSetbacks() {
    for (int f = 1; f < kFloors; ++f) {
        const float below = floorWidth(f - 1), above = floorWidth(f);
        if (above >= below) continue;
        const float strip = (below - above) * 0.5f;
        for (float side : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(side * (above + strip) * 0.5f, floorY(f), 0.0f);
            drawRoofTerrace(strip);
            glPopMatrix();
        }
    }
}

//  roof

void drawSolarPanel() {
    block(kCharcoal, 0.0f, 0.2f, 0.0f, 0.12f, 0.4f, 0.12f);
    const float pivotZ = kPanelDepth * 0.5f;           // p = (0, 0, d/2)
    glPushMatrix();
    glTranslatef(0.0f, 0.3f, 0.0f);
    glTranslatef(0.0f, 0.0f, pivotZ);                  // T(p)
    glRotatef(kPanelTilt, 1.0f, 0.0f, 0.0f);           // R about x: the back edge rises
    glTranslatef(0.0f, 0.0f, -pivotZ);                 // T(-p)
    block(kSteel, 0.0f, 0.0f, 0.0f, kPanelWidth, 0.08f, kPanelDepth);
    block(kSolar, 0.0f, 0.05f, 0.0f, kPanelWidth - 0.14f, 0.03f, kPanelDepth - 0.14f);
    glPopMatrix();
}

// Letters are built from bars on a 2 x 3 m cell, centred at the origin.
void drawLetter(char letter) {
    auto bar = [](float x, float y, float w, float h) { lamp(kWarmLight, x, y, 0.0f, w, h, 0.35f, 0.55f); };
    switch (letter) {
    case 'H': bar(-0.75f, 0, 0.4f, 3); bar(0.75f, 0, 0.4f, 3); bar(0, 0, 1.1f, 0.4f); break;
    case 'O': bar(-0.75f, 0, 0.4f, 3); bar(0.75f, 0, 0.4f, 3);
              bar(0, 1.3f, 1.1f, 0.4f); bar(0, -1.3f, 1.1f, 0.4f); break;
    case 'T': bar(0, 1.3f, 2.0f, 0.4f); bar(0, -0.2f, 0.4f, 2.6f); break;
    case 'E': bar(-0.75f, 0, 0.4f, 3); bar(0.2f, 1.3f, 1.5f, 0.4f);
              bar(0.1f, 0, 1.3f, 0.4f); bar(0.2f, -1.3f, 1.5f, 0.4f); break;
    case 'L': bar(-0.75f, 0, 0.4f, 3); bar(0.2f, -1.3f, 1.5f, 0.4f); break;
    default: break;
    }
}

void drawRoof() {
    const float w = floorWidth(kFloors - 1);
    drawSlab(w * 0.5f, false);
    block(kCharcoal, 0.0f, 0.2f, 0.0f, w + 0.8f, 0.4f, kFront * 2.0f + 0.8f);
    lamp(kAqua, 0.0f, 0.2f, kFront + 0.42f, w + 0.8f, 0.1f, 0.05f);
    for (int row = 0; row < 2; ++row) {
        for (int i = 0; i < 4; ++i) {
            glPushMatrix();
            glTranslatef(-4.5f + i * 3.0f, 0.4f, -5.0f + row * 3.0f);
            drawSolarPanel();
            glPopMatrix();
        }
    }
    const char word[] = {'H', 'O', 'T', 'E', 'L'};
    block(kCharcoal, 0.0f, 0.75f, kFront - 0.8f, 13.6f, 0.2f, 0.3f);
    for (int i = 0; i < 5; ++i) {
        const float x = (i - 2) * 2.7f;
        const int step = std::abs(i - 2);
        glPushMatrix();
        glTranslatef(x, 2.35f, kFront - 0.8f);
        drawLetter(word[i]);
        glPopMatrix();
        post(kCharcoal, x, 3.8f, kFront - 0.95f, 0.04f, 1.1f - 0.2f * step * step, 6);

        const float size = 0.70f - 0.07f * step;  // five stars on an arc
        setColor(kGold);
        setGlow(kGold, 0.5f);
        glPushMatrix();
        glTranslatef(x, 5.0f - 0.2f * step * step, kFront - 0.8f);
        glRotatef((2 - i) * 10.0f, 0.0f, 0.0f, 1.0f);  // lean along the arc (about z)
        glScalef(size, size, 1.0f);
        drawStar();
        glPopMatrix();
        setGlow(kGold, 0.0f);
    }
}

// lobby shell and entrance
constexpr float kLobbyWallH = kLobbyHeight - kSlab;
constexpr float kBandY = kLobbyHeight - 0.7f;  // bottom of the stone band over the glass front

void drawLobbyShell() {
    block(kFloorStone, 0.0f, 0.04f, 0.0f, kTowerHalfW * 2.0f, 0.08f, kFront * 2.0f);
    block(kCharcoal, 0.0f, kLobbyWallH * 0.5f, -kFront + 0.2f, kTowerHalfW * 2.0f, kLobbyWallH, 0.4f);
    for (float side : {-1.0f, 1.0f}) {
        block(kCharcoal, side * (kTowerHalfW - 0.2f), kLobbyWallH * 0.5f, 0.0f, 0.4f, kLobbyWallH, kFront * 2.0f);
        for (int i = 0; i <= 8; ++i)  // slim mullions of the glass front
            block(kGold, side * (2.0f + i * 2.0f), kBandY * 0.5f, kFront, 0.09f, kBandY, 0.16f);
        block(kCharcoal, side * 10.0f, 4.3f, kFront, 16.0f, 0.14f, 0.2f);  // transom
    }
    block(kCharcoal, 0.0f, 3.35f, kFront, 4.2f, 0.14f, 0.2f);  // over the door
    block(kStone, 0.0f, kLobbyHeight - 0.35f, kFront + 0.1f, kTowerHalfW * 2.0f + 0.6f, 0.7f, 0.4f);
    lamp(kWarmLight, 0.0f, kLobbyHeight - 0.68f, kFront + 0.32f, kTowerHalfW * 2.0f + 0.4f, 0.06f, 0.04f);
}

void drawEntrance() {
    setColor(kStone);
    glPushMatrix();  // wedge ramp up to the lobby floor
    glTranslatef(0.0f, 0.0f, kFront + 1.2f);
    glScalef(6.0f, 0.1f, 2.4f);
    drawWedge();
    glPopMatrix();
    block(kCharcoal, 0.0f, 4.45f, kFront + 4.0f, 17.0f, 0.5f, 8.0f);        // canopy
    block(kGold, 0.0f, 4.45f, kFront + 8.05f, 17.1f, 0.2f, 0.12f);
    for (float side : {-1.0f, 1.0f})
        lamp(kAqua, side * 8.52f, 4.35f, kFront + 4.0f, 0.06f, 0.1f, 8.0f);
    for (int row = 0; row < 3; ++row)
        for (int i = -3; i <= 3; ++i)
            lamp(kWarmLight, i * 2.2f, 4.17f, kFront + 2.0f + row * 2.4f, 0.4f, 0.06f, 0.4f);
    for (float x : {-7.8f, -3.6f, 3.6f, 7.8f}) {
        glPushMatrix();
        glTranslatef(x, 0.0f, kFront + 7.2f);
        drawColumn(4.2f, 0.26f);
        glPopMatrix();
    }
    for (float x : {-5.4f, 5.4f}) {
        glPushMatrix();
        glTranslatef(x, 0.0f, kFront + 0.9f);
        drawPlant(2.2f);
        glPopMatrix();
    }
    // A vertical light blade up the middle of the facade (x = 0 is always a pier).
    const float y0 = kLobbyHeight + 0.1f;
    lamp(kWarmLight, 0.0f, (y0 + kRoofY) * 0.5f, kFront + 1.32f, 0.22f, kRoofY - y0, 0.08f, 0.6f);
}

// lobby furniture 
constexpr float kDeskX = -2.0f;  // reception, left of the stair core

void drawLounge() {
    glPushMatrix();
    glScalef(1.5f, 1.25f, 1.5f);
    block(kTeal, 0.0f, 0.09f, 0.0f, 5.6f, 0.02f, 4.6f);
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, 0.08f, side * 1.6f);
        glRotatef(side > 0.0f ? 180.0f : 0.0f, 0.0f, 1.0f, 0.0f);
        drawSofa(kSand, 2.6f);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(2.2f, 0.08f, 0.0f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    drawSofa(kCoral, 0.9f);
    glPopMatrix();
    block(kGold, 0.0f, 0.25f, 0.0f, 0.12f, 0.34f, 0.12f);
    block(kCharcoal, 0.0f, 0.45f, 0.0f, 1.5f, 0.08f, 0.8f);
    block(kWhite, 0.3f, 0.55f, 0.0f, 0.15f, 0.14f, 0.15f);
    glPopMatrix();
    lamp(kWarmLight, -3.6f, 1.9f, -2.9f, 0.5f, 0.35f, 0.5f, 0.6f);  // floor lamp shade
    post(kGold, -3.6f, 0.0f, -2.9f, 0.04f, 1.75f, 6);
}

void drawReception() {
    glPushMatrix();
    glTranslatef(kDeskX, 0.0f, 0.0f);
    block(kWalnut, 0.0f, 2.9f, -kFront + 0.48f, 10.0f, 5.4f, 0.16f);      // feature wall
    for (int i = -9; i <= 9; ++i)
        block(kGold, i * 0.5f, 2.9f, -kFront + 0.60f, 0.07f, 5.4f, 0.08f);  // slats
    lamp(kWarmLight, 0.0f, 3.9f, -kFront + 0.70f, 4.0f, 0.5f, 0.06f);
    for (int i = 0; i < 5; ++i) {  // five small stars above the desk
        setGlow(kGold, 0.6f);
        setColor(kGold);
        glPushMatrix();
        glTranslatef((i - 2) * 0.7f, 4.8f, -kFront + 0.75f);
        glScalef(0.25f, 0.25f, 0.4f);
        drawStar();
        glPopMatrix();
        setGlow(kGold, 0.0f);
    }
    block(kCharcoal, 0.0f, 0.60f, -4.6f, 7.0f, 1.1f, 0.9f);               // desk
    block(kMarble, 0.0f, 1.19f, -4.6f, 7.3f, 0.1f, 1.1f);
    lamp(kAqua, 0.0f, 0.35f, -4.13f, 6.8f, 0.08f, 0.04f, 0.9f);
    for (float x : {-2.0f, 2.0f}) block(kCharcoal, x, 1.45f, -4.7f, 0.6f, 0.4f, 0.06f);  // screens
    glPushMatrix();
    glTranslatef(0.8f, 0.08f, -5.7f);
    drawPerson(kTeal);
    glPopMatrix();
    glPopMatrix();
}

void drawChandelier() {
    post(kGold, 0.0f, 4.2f, 0.0f, 0.04f, kLobbyWallH - 4.2f, 6);
    for (int ring = 0; ring < 3; ++ring) {
        setColor(kWarmLight);
        setGlow(kWarmLight, 0.7f);
        glPushMatrix();
        glTranslatef(0.0f, 4.3f + ring * 0.7f, 0.0f);
        glRotatef((ring - 1) * 12.0f, 0.0f, 0.0f, 1.0f);  // each ring is tilted
        shapes::torus(1.9f - ring * 0.5f, 0.07f, 18, 5);
        glPopMatrix();
        setGlow(kWarmLight, 0.0f);
    }
}

void drawLift() {
    block(kGold, 0.0f, 1.65f, 0.0f, 2.6f, 3.2f, 0.14f);
    block(kSteel, 0.0f, 1.55f, 0.09f, 2.1f, 2.9f, 0.06f);
    block(kCharcoal, 0.0f, 1.55f, 0.13f, 0.04f, 2.9f, 0.02f);
    lamp(kAqua, 0.0f, 3.45f, 0.08f, 0.6f, 0.2f, 0.04f);
}

// Lobby ceiling with a grid of round-ish downlights.
void drawLobbyCeiling() {
    const float y = kLobbyWallH;
    drawCeiling(-kTowerHalfW + 0.4f, kTowerHalfW - 0.4f, -kFront + 0.4f, kFront - 0.1f, y, true);
    for (int i = -3; i <= 3; ++i)
        for (float z : {-5.0f, 0.0f, 5.0f}) {
            const float x = i * 5.0f;
            if (x > kCoreX0 - 0.5f && x < kCoreX1 + 0.5f && z < kFlightZ0) continue;  // over the stair
            lamp(kWarmLight, x, y - 0.03f, z, 0.45f, 0.04f, 0.45f, 0.8f);
        }
}

// stair core 
void drawFlight(float laneX, float railX) {
    const float length = kTreads * kRun, rise = kTreads * kRise;
    for (int i = 0; i < kTreads; ++i)
        block(kMarble, laneX, (i + 0.5f) * kRise, -(i + 0.5f) * kRun, kLaneW + 0.02f, kRise, kRun);
    glPushMatrix();  // soffit: one box turned about x to follow the slope
    glTranslatef(laneX, rise * 0.5f, -length * 0.5f);
    glRotatef(kStairAngle, 1.0f, 0.0f, 0.0f);
    solid(kWallShade, 0.0f, -0.08f, 0.0f, kLaneW, 0.12f, std::hypot(length, rise));
    glPopMatrix();
    for (int i = 0; i < kTreads; i += 2)  // posts on every second step
        block(kCharcoal, railX, (i + 1) * kRise + 0.45f, -(i + 0.5f) * kRun, 0.04f, 0.9f, 0.04f);
    glPushMatrix();  // hand rail, parallel to the soffit
    glTranslatef(railX, rise * 0.5f + kRise * 0.5f + 0.9f, -length * 0.5f);
    glRotatef(kStairAngle, 1.0f, 0.0f, 0.0f);
    block(kGold, 0.0f, 0.0f, 0.0f, 0.06f, 0.06f, std::hypot(length, rise) + 0.3f);
    glPopMatrix();
}

// One storey of stairs
void drawStairStorey() {
    const float laneA = (kLaneA0 + kLaneA1) * 0.5f, laneB = (kLaneB0 + kLaneB1) * 0.5f;
    const float half = kFloorHeight * 0.5f;
    glPushMatrix();  // flight 1: up towards the back in lane A
    glTranslatef(0.0f, 0.0f, kFlightZ0);
    drawFlight(laneA, kLaneA1 - 0.05f);
    glPopMatrix();
    const float backZ0 = -kInnerD - 0.05f;  // a little into the back wall
    solid(kMarble, (kLaneA0 + kLaneB1) * 0.5f, half - kSlab * 0.5f, (backZ0 + kFlightZ1) * 0.5f,
          kLaneB1 - kLaneA0 + 0.02f, kSlab, kFlightZ1 - backZ0);                               // landing
    glPushMatrix();  // flight 2: back to the front in lane B, the same flight turned 180 degrees
    glTranslatef(0.0f, half, kFlightZ1);
    glTranslatef(laneB, 0.0f, 0.0f);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    drawFlight(0.0f, laneB - kLaneB0 - 0.05f);
    glPopMatrix();
}

// A guard rail along x from x0 to x1 (frame: floor level, rail line at z = 0).
void drawGuard(float x0, float x1) {
    for (float x = x0 + 0.05f; x < x1; x += 0.5f) block(kCharcoal, x, 0.5f, 0.0f, 0.04f, 1.0f, 0.04f);
    block(kGold, (x0 + x1) * 0.5f, 1.0f, 0.0f, x1 - x0, 0.06f, 0.06f);
}

void drawStairCore() {
    for (int k = 0; k < kStairStoreys; ++k) {
        glPushMatrix();
        glTranslatef(0.0f, k * kFloorHeight, 0.0f);  // T(storey)
        drawStairStorey();
        glPopMatrix();
    }
    // In the lobby the stair turns once at mid height: a landing with a guard to the lobby.
    const float frontZ = (kFlightZ0 - kCorridorHalf) * 0.5f;
    solid(kMarble, (kLaneA0 + kLaneB1) * 0.5f, kFloorHeight - kSlab * 0.5f, frontZ,
          kLaneB1 - kLaneA0 + 0.02f, kSlab, kFlightZ0 + kCorridorHalf);
    glPushMatrix();
    glTranslatef(0.0f, kFloorHeight, -kCorridorHalf - 0.05f);
    drawGuard(kLaneA0, kLaneB1);
    glPopMatrix();
    // The top floor has no flight up: a guard closes the opening over lane A.
    glPushMatrix();
    glTranslatef(0.0f, floorY(kFloors - 1), kFlightZ0 - 0.03f);
    drawGuard(kLaneA0, kLaneA1);
    glPopMatrix();
    // Side walls of the core. On the top floor the end wall takes the place of the right one.
    const float z = (-kInnerD - kCorridorHalf) * 0.5f, d = kInnerD - kCorridorHalf;
    const float leftH = kRoofY - kSlab, rightH = floorY(kFloors - 1) - kSlab;
    block(kWall, kCoreX0 + kCoreWall * 0.5f, leftH * 0.5f, z, kCoreWall, leftH, d);
    block(kWall, kCoreX1 - kCoreWall * 0.5f, rightH * 0.5f, z, kCoreWall, rightH, d);
    for (int k = 0; k < kStairStoreys; ++k)  // a wall light on every landing
        lamp(kWarmLight, kCoreX0 + kCoreWall + 0.02f, k * kFloorHeight + kFloorHeight * 0.5f + 1.9f, (kFlightZ1 - kInnerD) * 0.5f,
             0.04f, 0.25f, 0.6f, 0.8f);
}

// guest rooms
// The wardrobe door stands open, turned about its hinge.
void drawWardrobe() {
    block(kWalnut, 0.0f, 1.15f, -0.1f, 1.6f, 2.3f, 0.5f);
    const float width = 0.78f, pivotX = -width * 0.5f;       // p: the left edge of the door
    glPushMatrix();
    glTranslatef(-0.4f, 1.15f, 0.18f);
    glTranslatef(pivotX, 0.0f, 0.0f);                        // T(p)
    glRotatef(-kWardrobeAngle, 0.0f, 1.0f, 0.0f);            // R
    glTranslatef(-pivotX, 0.0f, 0.0f);                       // T(-p)
    block(kOak, 0.0f, 0.0f, 0.0f, width, 2.2f, 0.05f);
    glPopMatrix();
}

// Bed, night stands, desk, armchair and wardrobe, placed from the headboard at
// x = hb (the right wall). Frame: room centre on the floor, window towards +z.
void drawBedroom(float hb, float hd) {
    block(kTeal, hb - 2.4f, 0.045f, 0.3f, 3.4f, 0.02f, 3.2f);             // rug
    block(kWalnut, hb, 0.9f, 0.4f, 0.14f, 1.7f, 2.8f);                    // headboard
    block(kCharcoal, hb - 1.15f, 0.22f, 0.4f, 2.2f, 0.3f, 2.0f);          // bed base
    block(kWhite, hb - 1.15f, 0.49f, 0.4f, 2.15f, 0.24f, 1.95f);          // mattress
    block(kCoral, hb - 1.85f, 0.63f, 0.4f, 0.6f, 0.05f, 2.0f);            // runner
    for (float z : {-0.05f, 0.85f}) block(kSand, hb - 0.4f, 0.70f, z, 0.45f, 0.18f, 0.7f);  // pillows
    for (float z : {-1.0f, 1.8f}) {                                       // night stands
        block(kWalnut, hb - 0.35f, 0.3f, z, 0.55f, 0.55f, 0.5f);
        lamp(kWarmLight, hb - 0.35f, 0.85f, z, 0.25f, 0.3f, 0.25f);
    }
    block(kWalnut, hb - 6.55f, 0.75f, 0.6f, 0.7f, 0.07f, 2.0f);           // desk
    block(kCharcoal, hb - 6.88f, 1.65f, 0.6f, 0.06f, 0.9f, 1.6f);         // television
    glPushMatrix();
    glTranslatef(hb - 5.75f, 0.0f, 0.6f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    drawChair(kSand);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(hb - 5.35f, 0.0f, hd - 0.75f);
    glRotatef(140.0f, 0.0f, 1.0f, 0.0f);
    drawSofa(kTeal, 0.8f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(hb - 2.35f, 0.0f, -hd + 0.4f);
    drawWardrobe();
    glPopMatrix();
}

// One guest room of width w (7.2 m, or 10.8 m for a suite with a sitting area).
void drawGuestRoom(float w) {
    const float half = w * 0.5f, hd = kRoomDepth * 0.5f;
    block(kOak, 0.0f, 0.02f, 0.0f, w - kPartition, 0.03f, kRoomDepth - 0.02f);   // wood floor
    const float hb = half - kPartition * 0.5f - 0.07f;
    drawBedroom(hb, hd);
    lamp(kWarmLight, hb - 3.45f, kWallH - 0.03f, 0.0f, 1.2f, 0.05f, 1.2f);       // ceiling light
    if (w < 9.0f) return;
    // Suite: a book shelf closes the bedroom, and a sitting area takes the extra bay.
    const float shelfX = hb - 7.1f;
    block(kWalnut, shelfX, 1.0f, 0.5f, 0.3f, 2.0f, 3.4f);
    for (float y : {0.7f, 1.3f}) block(kSand, shelfX - 0.16f, y, 0.5f, 0.04f, 0.3f, 3.0f);  // books
    const float lx = (-half + shelfX) * 0.5f;
    block(kSand, lx, 0.045f, 0.6f, 2.6f, 0.02f, 3.0f);                            // rug
    glPushMatrix();
    glTranslatef(-half + 0.65f, 0.0f, 0.6f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);                                           // faces +x
    drawSofa(kCoral, 2.2f);
    glPopMatrix();
    block(kCharcoal, lx + 0.3f, 0.35f, 0.6f, 0.8f, 0.06f, 1.4f);                  // coffee table
    block(kGold, lx + 0.3f, 0.17f, 0.6f, 0.1f, 0.32f, 0.1f);
    lamp(kWarmLight, lx, kWallH - 0.03f, 0.6f, 0.8f, 0.05f, 0.8f);
}

// A one-bay linen room for the housekeeping: shelves and a trolley.
void drawLinenRoom() {
    block(kSlate, 0.0f, 0.02f, 0.0f, kBay - kPartition, 0.03f, kRoomDepth - 0.02f);
    for (float side : {-1.0f, 1.0f}) {
        const float x = side * 1.35f;
        block(kSteel, x, 1.1f, 0.6f, 0.6f, 2.2f, 3.6f);
        for (int s = 0; s < 4; ++s)
            block(s % 2 ? kWhite : kSand, x - side * 0.05f, 0.4f + s * 0.5f, 0.6f, 0.5f, 0.25f, 3.2f);
    }
    block(kCharcoal, 0.0f, 0.5f, 1.8f, 0.6f, 0.8f, 1.0f);  // trolley
    block(kWhite, 0.0f, 1.0f, 1.8f, 0.55f, 0.2f, 0.9f);
    lamp(kWarmLight, 0.0f, kWallH - 0.03f, 0.0f, 0.8f, 0.05f, 0.8f);
}

// level 2 (inside): corridor, walls and rooms of one floor
void drawFloorInside(int floor) {
    const FloorPlan plan = floorPlan(floor);
    const float hw = plan.halfW, inner = hw - kEndWall;
    block(kCoral, 0.0f, 0.02f, 0.0f, inner * 2.0f, 0.03f, 2.0f * kCorridorHalf - kPartition);  // corridor carpet
    for (bool front : {true, false}) {                                   // corridor walls
        const float z = front ? kCorridorHalf : -kCorridorHalf;
        Span pieces[FloorPlan::kMax + 2];
        const int n = corridorWall(plan, front, pieces);
        for (int i = 0; i < n; ++i) {
            const Span& s = pieces[i];
            block(kWall, (s.x0 + s.x1) * 0.5f, kWallH * 0.5f, z, s.x1 - s.x0, kWallH, kPartition);
            if (i + 1 < n) {  // the lintel over the opening that follows this piece
                const float g0 = s.x1, g1 = pieces[i + 1].x0;
                block(kWall, (g0 + g1) * 0.5f, (kRoomDoorH + kWallH) * 0.5f, z, g1 - g0, kWallH - kRoomDoorH, kPartition);
            }
        }
        if (!front && n > 0 && pieces[n - 1].x1 < kLaneB1) {  // top floor: the core opening is the last one
            block(kWall, (kLaneA0 + inner) * 0.5f, (kRoomDoorH + kWallH) * 0.5f, z, inner - kLaneA0, kWallH - kRoomDoorH, kPartition);
        }
    }
    for (int i = 0; i < plan.count; ++i) {
        const Room& r = plan.rooms[i];
        // A partition on the left of every room that does not start at an end wall or the stair core.
        if (r.x0 > -hw + 0.1f && !(!r.front && std::fabs(r.x0 - kCoreX1) < 0.01f))
            block(kWall, r.x0, kWallH * 0.5f, r.front ? kRoomZ : -kRoomZ, kPartition, kWallH, kRoomDepth);
        glPushMatrix();
        glTranslatef(r.centre(), 0.0f, r.front ? kRoomZ : -kRoomZ);  // T(room)
        if (!r.front) glRotatef(180.0f, 0.0f, 1.0f, 0.0f);            // back rooms face the back
        if (r.service) drawLinenRoom();
        else drawGuestRoom(r.width());
        glPopMatrix();
    }
    for (float x = -hw + kBay * 0.5f; x < hw; x += kBay)                 // corridor downlights
        lamp(kWarmLight, x, kWallH - 0.03f, 0.0f, 0.5f, 0.04f, 0.5f, 0.8f);
    for (float side : {-1.0f, 1.0f}) {                                   // a plant at each end
        glPushMatrix();
        glTranslatef(side * (inner - 0.5f), 0.0f, 0.0f);
        drawPlant(1.6f);
        glPopMatrix();
    }
    drawCeiling(-inner, inner, -kInnerD, kInnerD, kWallH, floor < kFloors - 1);
}

}  

// level 1: the whole tower
void drawTower(const HotelLayout& layout) {
    glPushMatrix();
    enterTower(layout); 
    drawLobbyShell();
    drawEntrance();
    for (int f = 0; f < kFloors; ++f) {
        glPushMatrix();
        glTranslatef(0.0f, floorY(f), 0.0f);  
        drawFloorShell(f);
        glPopMatrix();
    }
    drawSetbacks();
    glPushMatrix();
    glTranslatef(0.0f, kRoofY, 0.0f);
    drawRoof();
    glPopMatrix();
    glPopMatrix();
}

void drawTowerPanes(const HotelLayout& layout, int floor) {
    glPushMatrix();
    enterTower(layout);
    glTranslatef(0.0f, floorY(floor), 0.0f);
    drawPanes(floor, false);
    glPopMatrix();
}

void drawTowerStairs(const HotelLayout& layout) {
    glPushMatrix();
    enterTower(layout);
    drawStairCore();
    glPopMatrix();
}

void drawTowerLobby(const HotelLayout& layout) {
    glPushMatrix();
    enterTower(layout);
    block(kCoral, 0.0f, 0.095f, 2.0f, 2.6f, 0.02f, 11.0f);  // entrance carpet
    drawReception();
    for (float x : {-12.5f, -8.5f}) {
        glPushMatrix();
        glTranslatef(x, 0.0f, -kFront + 0.5f);
        drawLift();
        glPopMatrix();
    }
    for (float x : {-11.0f, 11.0f}) {
        glPushMatrix();
        glTranslatef(x, 0.0f, 2.2f);
        glRotatef(x > 0.0f ? 180.0f : 0.0f, 0.0f, 1.0f, 0.0f);  // armchairs face the middle
        drawLounge();
        glPopMatrix();
    }
    const Spot columns[] = {{-6.0f, 5.0f}, {6.0f, 5.0f}, {-9.5f, -3.5f}, {9.5f, -3.5f}};
    for (const Spot& c : columns) {
        glPushMatrix();
        glTranslatef(c.x, 0.0f, c.z);
        drawColumn(kLobbyWallH, 0.3f);
        glPopMatrix();
    }
    const Spot plants[] = {{-16.3f, 6.5f}, {16.3f, 6.5f}, {-16.3f, -3.0f}, {16.3f, -1.5f}, {2.7f, -0.9f}};
    for (const Spot& p : plants) {
        glPushMatrix();
        glTranslatef(p.x, 0.0f, p.z);
        glRotatef(p.x * 11.0f, 0.0f, 1.0f, 0.0f);
        drawPlant(2.6f);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 1.5f);
    drawChandelier();
    glPopMatrix();
    drawLobbyCeiling();
    glPopMatrix();
}

void drawTowerFloor(const HotelLayout& layout, int floor) {
    glPushMatrix();
    enterTower(layout);
    glTranslatef(0.0f, floorY(floor), 0.0f);
    drawFloorInside(floor);
    glPopMatrix();
}

void drawTowerGlass(const HotelLayout& layout, int floor) {
    glPushMatrix();
    enterTower(layout);
    if (floor < 0) {  // the glass front of the lobby
        for (float side : {-1.0f, 1.0f}) pane(side * 10.0f, kBandY * 0.5f, kFront - 0.05f, 16.0f, kBandY, 0.05f);
        pane(0.0f, (3.4f + kBandY) * 0.5f, kFront - 0.05f, 4.0f, kBandY - 3.4f, 0.05f);  // above the door
    } else {
        glTranslatef(0.0f, floorY(floor), 0.0f);
        drawPanes(floor, true);
    }
    glPopMatrix();
}

TowerSpot towerSpot(const HotelLayout& layout, const glm::vec3& eye) {
    const float x = eye.x - layout.tower.x, z = eye.z - layout.tower.z;
    TowerSpot s;
    s.inside = std::fabs(x) < kTowerHalfW && std::fabs(z) < kTowerHalfD && eye.y < kRoofY;
    s.floor = eye.y < kLobbyHeight + 0.3f
                  ? -1
                  : std::min(kFloors - 1, static_cast<int>((eye.y - kLobbyHeight - 0.3f) / kFloorHeight));
    s.inStair = s.inside && x > kCoreX0 && x < kCoreX1 && z < -kCorridorHalf + 0.5f;
    return s;
}

}  
