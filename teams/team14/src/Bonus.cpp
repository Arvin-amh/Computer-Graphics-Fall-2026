// The plaza fountain (a surface of revolution, bonus 4), the leaning wave
// sign (a shear with glMultMatrixf, bonus 2) and the pump house.

#include "CustomShapes.h"
#include "Primitives.h"
#include "Structures.h"

namespace team14 {

using namespace citylab;

namespace {

constexpr int kFountainSlices = 24;
constexpr float kShearX = 0.35f;  // x moves 0.35 m for every metre of height

// The fountain's outline from the axis outwards: basin, rim, inner floor,
// the stem and the upper bowl, as (radius, height) pairs.
const std::vector<ProfilePoint>& fountainProfile() {
    static const std::vector<ProfilePoint> profile = {
        {0.0f, 0.03f},  {2.8f, 0.03f}, {2.8f, 0.6f},  {2.5f, 0.6f},  {2.5f, 0.25f}, {0.35f, 0.25f}, {0.3f, 1.4f},
        {1.2f, 1.5f},   {1.25f, 1.65f}, {1.1f, 1.65f}, {0.25f, 1.55f}, {0.2f, 2.1f},  {0.05f, 2.2f},  {0.0f, 2.2f},
    };
    return profile;
}

}  // namespace

void drawFountain(const SiteLayout& site) {
    glPushMatrix();
    applyPlacement(site.fountain);
    setColor(palette::kCoping);
    revolvedSurface(fountainProfile(), kFountainSlices);
    beginTransparent(palette::kWater);
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, 0.0f);
    shapes::disk(2.5f, kFountainSlices);
    glTranslatef(0.0f, 1.08f, 0.0f);
    shapes::disk(1.1f, kFountainSlices);
    glPopMatrix();
    endTransparent();
    glPopMatrix();
}

void drawWaveSign(const SiteLayout& site) {
    // Column-major 4x4 shear: x' = x + kShearX * y. Element (row 0, column 1)
    // is index 4 of the array; the rest is the identity.
    const GLfloat shear[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,     // column 0
        kShearX, 1.0f, 0.0f, 0.0f,  // column 1
        0.0f, 0.0f, 1.0f, 0.0f,     // column 2
        0.0f, 0.0f, 0.0f, 1.0f,     // column 3
    };
    glPushMatrix();
    applyPlacement(site.waveSign);
    setColor(palette::kConcrete);
    block(2.2f, 0.4f, 1.0f);  // plinth, not sheared
    glTranslatef(0.0f, 0.4f, 0.0f);
    glMultMatrixf(shear);
    setColor(palette::kWhiteWall);
    block(1.2f, 4.2f, 0.35f);
    const Color stripes[] = {palette::kAccentBlue, palette::kAccentTeal, palette::kAccentBlue};
    for (int i = 0; i < 3; ++i) {
        setColor(stripes[i]);
        blockAt({0.0f, 1.2f + 1.0f * static_cast<float>(i), 0.19f}, 1.0f, 0.35f, 0.04f);
    }
    glPopMatrix();
}

void drawPumpHouse(const SiteLayout& site) {
    glPushMatrix();
    applyPlacement(site.pumpHouse);
    setColor(palette::kConcrete);
    block(8.0f, 3.5f, 6.0f);
    setColor(palette::kRoof);
    blockAt({0.0f, 3.5f, 0.0f}, 8.6f, 0.25f, 6.6f);
    setColor(palette::kDoor);
    blockAt({-2.0f, 0.0f, 3.01f}, 1.4f, 2.2f, 0.05f);
    setColor(palette::kFrame);  // ventilation louvres
    for (int i = 0; i < 4; ++i) blockAt({1.8f, 1.6f + 0.3f * static_cast<float>(i), 3.03f}, 2.2f, 0.08f, 0.05f);
    // A filter tank and the pipe that leaves it, laid along x with Rz(90).
    glPushMatrix();
    glTranslatef(5.2f, 0.0f, 0.0f);
    setColor(palette::kAccentBlue);
    shapes::cylinder(1.0f, 2.6f, 12);
    glTranslatef(-1.0f, 1.0f, 0.0f);
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    setColor(palette::kSteel);
    shapes::cylinder(0.15f, 0.9f, 8);
    glPopMatrix();
    glPopMatrix();
}

}  // namespace team14
