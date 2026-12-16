// The locker and changing pavilion: two storeys, a glazed upper floor, solar
// panels on the roof and an entrance door left half open about its hinge.

#include "Furniture.h"
#include "Primitives.h"
#include "Structures.h"

namespace team14 {

using namespace citylab;
using namespace dims;

namespace {

constexpr float kHalfD = kLockerDepth * 0.5f;
constexpr float kSlab = 0.3f;
constexpr float kRoofY = 2.0f * kStorey + kSlab;
constexpr float kDoorWidth = 1.2f, kDoorHeight = 2.2f, kDoorThickness = 0.06f;
constexpr float kDoorOpenDeg = -70.0f;  // negative: the free edge swings out towards +z
constexpr int kSolarPanels = 6;

// The door leaf in its own frame: centred on x, standing on y = 0.
void doorLeaf() {
    setColor(palette::kDoor);
    block(kDoorWidth, kDoorHeight, kDoorThickness);
    setColor(palette::kSteel);  // handle near the free edge
    blockAt({kDoorWidth * 0.5f - 0.12f, 1.0f, kDoorThickness}, 0.04f, 0.04f, 0.12f);
}

void drawEntrance() {
    setColor(palette::kDarkOpening);  // the doorway behind the open leaf
    blockAt({0.0f, 0.0f, kHalfD + 0.01f}, kDoorWidth, kDoorHeight, 0.02f);
    setColor(palette::kFrame);  // door frame
    blockAt({0.0f, kDoorHeight, kHalfD + 0.03f}, kDoorWidth + 0.2f, 0.1f, 0.08f);

    // The hinge is the left edge of the leaf: p = (-kDoorWidth / 2, 0, 0) in the leaf's frame.
    const float hingeX = -kDoorWidth * 0.5f;
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, kHalfD + kDoorThickness * 0.5f + 0.02f);  // the leaf's closed position
    glTranslatef(hingeX, 0.0f, 0.0f);                                   // T(p)
    glRotatef(kDoorOpenDeg, 0.0f, 1.0f, 0.0f);                          // R: swing open about the hinge
    glTranslatef(-hingeX, 0.0f, 0.0f);                                  // T(-p)
    doorLeaf();
    glPopMatrix();

    setColor(palette::kAccentTeal);  // a canopy over the door
    blockAt({0.0f, kDoorHeight + 0.4f, kHalfD + 0.9f}, 3.0f, 0.15f, 1.8f);
}

void drawSolarPanels() {
    constexpr float kPanelSpacing = 2.4f;
    for (int i = 0; i < kSolarPanels; ++i) {
        glPushMatrix();
        glTranslatef((static_cast<float>(i) - (kSolarPanels - 1) * 0.5f) * kPanelSpacing, kRoofY + kSlab, -1.0f);
        setColor(palette::kSteel);
        blockAt({0.0f, 0.0f, -0.6f}, 0.08f, 0.9f, 0.08f);  // the taller back leg
        blockAt({0.0f, 0.0f, 0.6f}, 0.08f, 0.35f, 0.08f);
        glTranslatef(0.0f, 0.6f, 0.0f);
        glRotatef(25.0f, 1.0f, 0.0f, 0.0f);  // tilted about x, facing the sky towards +z
        setColor(palette::kSolarPanel);
        block(2.0f, 0.05f, 1.6f);
        glPopMatrix();
    }
}

}  // namespace

void drawLockerPavilion(const SiteLayout& site) {
    glPushMatrix();
    applyPlacement(site.locker);

    // Ground storey, floor slab, glazed upper storey, roof slab.
    setColor(palette::kWhiteWall);
    block(kLockerWidth, kStorey, kLockerDepth);
    setColor(palette::kAccentTeal);
    blockAt({0.0f, kStorey, 0.0f}, kLockerWidth + 0.6f, kSlab, kLockerDepth + 0.6f);
    setColor(palette::kWhiteWall);
    blockAt({0.0f, kStorey + kSlab, 0.0f}, kLockerWidth - 1.0f, kStorey - kSlab, kLockerDepth - 1.0f);
    setColor(palette::kRoof);
    blockAt({0.0f, kRoofY, 0.0f}, kLockerWidth + 0.4f, kSlab, kLockerDepth + 0.4f);

    // Windows: two beside the door downstairs, a row of five upstairs (one geometry, seven places).
    const float lowerX[] = {-5.0f, -2.6f, 2.6f, 5.0f};
    for (float x : lowerX) {
        glPushMatrix();
        glTranslatef(x, 1.0f, kHalfD + 0.06f);
        windowBay(1.6f, 1.6f);
        glPopMatrix();
    }
    for (int i = 0; i < 5; ++i) {
        glPushMatrix();
        glTranslatef(-5.6f + 2.8f * static_cast<float>(i), kStorey + kSlab + 0.6f, kHalfD - 0.44f);
        windowBay(2.2f, 2.0f);
        glPopMatrix();
    }

    // Blue name band under the roof slab.
    setColor(palette::kAccentBlue);
    blockAt({0.0f, kRoofY - 0.5f, kHalfD - 0.48f}, kLockerWidth - 2.0f, 0.4f, 0.04f);

    drawEntrance();
    drawSolarPanels();

    // Two outdoor showers beside the entrance.
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(static_cast<float>(side) * (kLockerWidth * 0.5f + 1.0f), 0.0f, kHalfD - 1.0f);
        setColor(palette::kSteel);
        shapes::cylinder(0.05f, 2.4f, 6);
        blockAt({0.0f, 2.35f, 0.2f}, 0.06f, 0.06f, 0.4f);
        glTranslatef(0.0f, 2.25f, 0.4f);
        shapes::cone(0.12f, 0.12f, 8);
        setColor(palette::kCoping);
        glTranslatef(0.0f, -2.25f, -0.2f);
        blockAt({0.0f, 0.0f, 0.0f}, 1.0f, 0.06f, 1.0f);  // drain tray
        glPopMatrix();
    }
    glPopMatrix();
}

}  // namespace team14
