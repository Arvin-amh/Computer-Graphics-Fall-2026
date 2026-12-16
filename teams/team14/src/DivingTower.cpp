// The diving tower, the landmark of the plot: four platforms at 3, 5, 7.5
// and 10 m reaching over the deep pool, seen from the street through the gate.

#include "Primitives.h"
#include "Structures.h"

namespace team14 {

using namespace citylab;
using namespace dims;

namespace {

constexpr float kPylonWidth = 0.8f;
constexpr float kPylonX = kDivingTowerWidth * 0.5f - kPylonWidth * 0.5f;
constexpr float kBackZ = -kDivingTowerDepth * 0.5f;
constexpr float kSlabThickness = 0.3f, kRailHeight = 1.0f;

struct DivingPlatform {
    float height, reach, width;  // reach: from the back of the tower towards the pool (+z)
};
constexpr DivingPlatform kPlatforms[] = {
    {3.0f, 6.5f, 2.0f}, {5.0f, 7.0f, 2.2f}, {7.5f, 7.5f, 2.4f}, {kDivingTopHeight, 8.0f, 2.4f}};

void drawPlatform(const DivingPlatform& p) {
    const float centreZ = kBackZ + p.reach * 0.5f;
    setColor(palette::kWhiteWall);
    blockAt({0.0f, p.height - kSlabThickness, centreZ}, p.width, kSlabThickness, p.reach);
    setColor(palette::kAccentBlue);  // the blue front edge every diver walks to
    blockAt({0.0f, p.height - kSlabThickness, kBackZ + p.reach - 0.05f}, p.width, kSlabThickness + 0.02f, 0.1f);
    setColor(palette::kSteel);  // railings on both sides, stopping short of the edge
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(static_cast<float>(side) * (p.width * 0.5f - 0.05f), p.height, kBackZ + (p.reach - 1.2f) * 0.5f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        railing(p.reach - 1.2f, kRailHeight, 1.0f);
        glPopMatrix();
    }
}

}  // namespace

void drawDivingTower(const SiteLayout& site) {
    glPushMatrix();
    applyPlacement(site.divingTower);

    // Two concrete pylons carry everything.
    setColor(palette::kConcrete);
    for (int side = -1; side <= 1; side += 2)
        blockAt({static_cast<float>(side) * kPylonX, 0.0f, 0.0f}, kPylonWidth, kDivingTopHeight + 0.6f, kDivingTowerDepth);

    // Cross braces between the pylons, tilted about z.
    setColor(palette::kFrame);
    for (int i = 0; i < 2; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, 1.6f, kBackZ + 0.3f);
        glRotatef(i == 0 ? 38.0f : -38.0f, 0.0f, 0.0f, 1.0f);
        block(3.4f, 0.15f, 0.15f);
        glPopMatrix();
    }

    for (const DivingPlatform& p : kPlatforms) drawPlatform(p);

    // The ladder up the back of the tower.
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, kBackZ - 0.15f);
    setColor(palette::kSteel);
    ladder(kDivingTopHeight + 1.0f, 0.6f);
    glPopMatrix();

    // A flag mast and a blue-and-white flag on top, the sign of the plot from afar.
    glPushMatrix();
    glTranslatef(-kPylonX, kDivingTopHeight + 0.6f, kBackZ + 0.4f);
    setColor(palette::kSteel);
    shapes::cylinder(0.05f, 3.0f, 6);
    setColor(palette::kAccentBlue);
    blockAt({0.65f, 2.2f, 0.0f}, 1.2f, 0.4f, 0.03f);
    setColor(palette::kCanvasWhite);
    blockAt({0.65f, 2.6f, 0.0f}, 1.2f, 0.35f, 0.03f);
    glPopMatrix();

    glPopMatrix();
}

}  // namespace team14
