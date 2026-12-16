// team04 - Cinema Multiplex
//
// The cinema building as a tree of local frames (section 6):
//
//   plot frame
//   └── building            T_b  (Layout::building)
//       ├── podium, auditorium block, roof, blade sign
//       ├── storey f        T_f  (up to floor f)
//       │   ├── floor slab, wall, pilasters
//       │   └── window w    T_w  (its bay on the facade)
//       └── entrance        T_e  (the doors on the facade)
//           ├── door d      (door 1 turned about its hinge: T(p) R T(-p))
//           ├── steps, ramp
//           └── canopy      (handmade arc) and the marquee sign
//
// A window's matrix is M = T_b * T_f * T_w. Every level is defined only
// against its parent, so changing T_b moves the whole building with all
// its storeys, windows and doors.

#include "Scene.h"

namespace team04 {

using namespace citylab;
using namespace building;

namespace {

constexpr float kBayWidth = kWidth / kBays;
constexpr float kLobbyZ = kFrontZ - kLobbyDepth / 2.0f;                       // centre of the lobby
constexpr float kAuditoriumZ = kFrontZ - kLobbyDepth - kAuditoriumDepth / 2.0f;  // centre of the halls
constexpr float kWindowWidth = 3.4f;
constexpr float kWindowHeight = 3.6f;
constexpr float kWindowSill = 1.2f;  // above the storey's floor
constexpr float kRoofY = kPodiumHeight + kStoreys * kStoreyHeight;

constexpr float kDoorWidth = 1.8f;
constexpr float kDoorHeight = 2.95f;
constexpr float kDoorPitch = 1.9f;
constexpr int kDoors = 4;
constexpr int kOpenDoor = 1;            // the door that stands open
constexpr float kDoorOpenDeg = -70.0f;  // about y; negative swings it out towards the street

constexpr int kFinsPerSide = 6;

float bayX(int bay) { return -kWidth / 2.0f + kBayWidth * (bay + 0.5f); }

bool isEntranceBay(int storey, int bay) {
    return storey == 0 && bay >= kEntranceBayFirst && bay <= kEntranceBayLast;
}

// --- Level 2: one storey of the lobby, in the storey's own frame ----------
// (origin at the storey's floor, on the building's centre line)

void drawStorey(int storey) {
    setColour(colour::kFacade);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, kLobbyZ);
    drawBlock(kWidth, kStoreyHeight, kLobbyDepth);  // the storey's volume
    setColour(colour::kConcrete);
    drawBlock(kWidth + 0.4f, 0.4f, kLobbyDepth + 0.4f);  // floor slab, showing as a band
    glPopMatrix();

    // Pilasters between the bays.
    for (int i = 0; i <= kBays; ++i) {
        glPushMatrix();
        glTranslatef(-kWidth / 2.0f + i * kBayWidth, 0.0f, kFrontZ);
        drawBlock(0.35f, kStoreyHeight, 0.4f);
        glPopMatrix();
    }

    // Level 3: the windows, each in its bay. T_w = T(bayX, sill, facade).
    for (int bay = 0; bay < kBays; ++bay) {
        if (isEntranceBay(storey, bay)) continue;  // the entrance takes these bays
        glPushMatrix();
        glTranslatef(bayX(bay), kWindowSill, kFrontZ);
        drawWindow(kWindowWidth, kWindowHeight);
        glPopMatrix();
    }
}

// --- The entrance, in its own frame (origin on the facade at floor level) --

void drawDoor() {
    setColour(colour::kGlass);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.03f);
    drawBlock(kDoorWidth, kDoorHeight, 0.06f);
    glPopMatrix();
    setColour(colour::kGold);  // push bar
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.1f);
    drawBlock(kDoorWidth * 0.7f, 0.06f, 0.06f);
    glPopMatrix();
}

void drawMarqueeSign() {
    constexpr float kSignWidth = 8.0f;
    constexpr int kLetters = 6;  // C I N E M A
    constexpr int kBulbs = 12;
    setColour(colour::kFrame);
    drawBlock(kSignWidth, 1.5f, 0.3f);
    setColour(colour::kStripeWhite);
    glPushMatrix();
    glTranslatef(0.0f, 0.15f, 0.16f);
    drawBlock(kSignWidth - 0.6f, 1.2f, 0.02f);
    setColour(colour::kStripeRed);
    for (int i = 0; i < kLetters; ++i) {  // the letters, as blocks
        glPushMatrix();
        glTranslatef((i - (kLetters - 1) / 2.0f) * 1.05f, 0.2f, 0.02f);
        drawBlock(0.7f, 0.8f, 0.02f);
        glPopMatrix();
    }
    glPopMatrix();
    setColour(colour::kBulb);
    for (int i = 0; i < kBulbs; ++i) {  // a row of bulbs on top
        glPushMatrix();
        glTranslatef((i - (kBulbs - 1) / 2.0f) * (kSignWidth / kBulbs), 1.5f, 0.0f);
        drawBlock(0.2f, 0.2f, 0.2f);
        glPopMatrix();
    }
}

void drawEntrance() {
    const float entranceWidth = (kEntranceBayLast - kEntranceBayFirst + 1) * kBayWidth;

    // Glass above the doors, and the frame between them.
    setColour(colour::kGlass);
    glPushMatrix();
    glTranslatef(0.0f, kDoorHeight + 0.25f, 0.05f);
    drawBlock(entranceWidth, kStoreyHeight - kDoorHeight - 0.25f, 0.1f);
    glPopMatrix();
    setColour(colour::kFrame);
    glPushMatrix();
    glTranslatef(0.0f, kDoorHeight, 0.1f);
    drawBlock(entranceWidth, 0.25f, 0.2f);  // transom
    glPopMatrix();
    for (int k = 0; k <= kDoors; ++k) {
        glPushMatrix();
        glTranslatef((k - kDoors / 2.0f) * kDoorPitch, 0.0f, 0.1f);
        drawBlock(0.12f, kDoorHeight, 0.15f);  // door post
        glPopMatrix();
    }

    // The doors. One stands open: it turns about its hinge, the point
    // p = (-kDoorWidth/2, 0, 0) on its left edge in the door's own frame.
    for (int d = 0; d < kDoors; ++d) {
        glPushMatrix();
        glTranslatef((d - (kDoors - 1) / 2.0f) * kDoorPitch, 0.0f, 0.1f);
        if (d == kOpenDoor) {
            const glm::vec3 hinge{-kDoorWidth / 2.0f, 0.0f, 0.0f};
            glTranslatef(hinge.x, hinge.y, hinge.z);     // T(p): take the hinge back to its place
            glRotatef(kDoorOpenDeg, 0.0f, 1.0f, 0.0f);   // R: turn about the origin
            glTranslatef(-hinge.x, -hinge.y, -hinge.z);  // T(-p): bring the hinge to the origin
        }
        drawDoor();
        glPopMatrix();
    }

    // Three steps down from the podium to the plaza.
    setColour(colour::kConcrete);
    for (int k = 0; k < 3; ++k) {
        glPushMatrix();
        glTranslatef(0.0f, -kPodiumHeight, 0.75f + 0.5f * k);
        drawBlock(10.0f, kPodiumHeight - 0.2f * k, 0.5f);
        glPopMatrix();
    }

    // The accessible ramp beside the steps (handmade wedge).
    glPushMatrix();
    glTranslatef(7.2f, -kPodiumHeight, 0.5f);
    drawRampWedge(1.8f, kPodiumHeight, 6.0f);
    glPopMatrix();

    // The curved canopy over the doors (handmade arc), centred behind the facade.
    setColour(colour::kFrame);
    glPushMatrix();
    glTranslatef(0.0f, 4.2f, -2.5f);
    drawArcCanopy(2.5f, 8.0f, 55.0f, 0.45f, 16);
    glPopMatrix();

    // The marquee on the canopy's front, leaning back about x.
    glPushMatrix();
    glTranslatef(0.0f, 4.65f, 4.4f);
    glRotatef(-12.0f, 1.0f, 0.0f, 0.0f);
    drawMarqueeSign();
    glPopMatrix();
}

// --- The rest of the building, in the building's frame -------------------

void drawAuditorium() {
    setColour(colour::kAuditorium);
    glPushMatrix();
    glTranslatef(0.0f, kPodiumHeight, kAuditoriumZ);
    drawBlock(kWidth, kAuditoriumHeight, kAuditoriumDepth);
    setColour(colour::kConcrete);
    glTranslatef(0.0f, kAuditoriumHeight - 0.6f, 0.0f);
    drawBlock(kWidth + 0.6f, 0.6f, kAuditoriumDepth + 0.6f);  // cornice
    glPopMatrix();

    // Vertical fins along both side walls.
    setColour(colour::kFin);
    for (float side : {-1.0f, 1.0f}) {
        for (int k = 0; k < kFinsPerSide; ++k) {
            glPushMatrix();
            glTranslatef(side * (kWidth / 2.0f + 0.2f), kPodiumHeight,
                         kAuditoriumZ - kAuditoriumDepth / 2.0f + (k + 0.5f) * kAuditoriumDepth / kFinsPerSide);
            drawBlock(0.4f, kAuditoriumHeight - 0.6f, 0.8f);
            glPopMatrix();
        }
    }

    // Air handlers on the roof.
    setColour(colour::kMetal);
    for (float x : {-12.0f, 10.0f}) {
        glPushMatrix();
        glTranslatef(x, kPodiumHeight + kAuditoriumHeight, kAuditoriumZ);
        drawBlock(5.0f, 1.6f, 3.0f);
        glPopMatrix();
    }
}

void drawLobbyRoof() {
    setColour(colour::kConcrete);
    glPushMatrix();
    glTranslatef(0.0f, kRoofY, kLobbyZ);
    drawBlock(kWidth + 0.4f, 0.8f, kLobbyDepth + 0.4f);
    glPopMatrix();
}

// The tall sign on the corner of the facade, standing out towards the street.
void drawBladeSign() {
    constexpr int kLetters = 6;
    constexpr float kBladeHeight = 13.0f;
    glPushMatrix();
    glTranslatef(-kWidth / 2.0f + 1.5f, 5.0f, kFrontZ + 1.3f);
    setColour(colour::kFrame);
    drawBlock(0.5f, kBladeHeight, 2.4f);
    setColour(colour::kBulb);
    for (int i = 0; i < kLetters; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, kBladeHeight - 2.0f - i * 2.0f, 0.0f);
        drawBlock(0.7f, 1.5f, 1.6f);
        glPopMatrix();
    }
    glTranslatef(0.0f, kBladeHeight + 0.5f, 0.0f);
    shapes::sphere(0.5f, 8, 6);  // the lamp on top
    glPopMatrix();
}

}  // namespace

void drawBuilding(const Layout& L) {
    glPushMatrix();
    glTranslatef(L.building.x, L.building.y, L.building.z);  // T_b

    setColour(colour::kConcrete);
    drawBlock(kWidth + 1.0f, kPodiumHeight, kDepth + 1.0f);  // podium
    drawAuditorium();

    for (int f = 0; f < kStoreys; ++f) {
        glPushMatrix();
        glTranslatef(0.0f, kPodiumHeight + f * kStoreyHeight, 0.0f);  // T_f
        drawStorey(f);
        glPopMatrix();
    }
    drawLobbyRoof();
    drawBladeSign();

    glPushMatrix();
    glTranslatef(0.0f, kPodiumHeight, kFrontZ);  // T_e
    drawEntrance();
    glPopMatrix();

    glPopMatrix();
}

}  // namespace team04
