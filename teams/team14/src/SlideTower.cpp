// The slide tower with its three-piece water slide down to the splash pool,
// and the snack kiosk with a hinged awning.

#include "CustomShapes.h"
#include "Primitives.h"
#include "Structures.h"

namespace team14 {

using namespace citylab;
using namespace dims;

namespace {

constexpr float kHalf = kSlideTowerSize * 0.5f;
constexpr float kMidDeck = kSlideTopDeck * 0.5f;
constexpr float kColumnRadius = 0.18f, kDeckThickness = 0.25f;
constexpr int kFlightSteps = 12;
constexpr float kStepHeight = kMidDeck / kFlightSteps, kStepDepth = 0.3f, kStairWidth = 1.2f;
constexpr float kStairX = kHalf + kStairWidth * 0.5f + 0.1f;
constexpr float kTroughWidth = 1.0f, kTroughWall = 0.45f;

// Which sides of a deck get a railing; the stairs and the slide need gaps.
struct DeckRails {
    bool front, left, right;
};

void deckRailing(float x, float y, float z, float yawDeg) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);
    railing(kSlideTowerSize, 1.1f, 1.0f);
    glPopMatrix();
}

void drawDeck(float y, const DeckRails& rails) {
    setColor(palette::kConcrete);
    blockAt({0.0f, y - kDeckThickness, 0.0f}, kSlideTowerSize + 0.4f, kDeckThickness, kSlideTowerSize + 0.4f);
    setColor(palette::kSlideTrim);
    const float edge = kHalf + 0.15f;
    deckRailing(0.0f, y, -edge, 0.0f);  // the back always has one
    if (rails.front) deckRailing(0.0f, y, edge, 0.0f);
    if (rails.left) deckRailing(-edge, y, 0.0f, 90.0f);
    if (rails.right) deckRailing(edge, y, 0.0f, 90.0f);
}

// One straight trough of the slide, along +z in its own frame.
void slideTrough(float length) {
    setColor(palette::kSlide);
    blockAt({0.0f, -0.08f, length * 0.5f}, kTroughWidth, 0.08f, length);
    setColor(palette::kSlideTrim);
    for (int side = -1; side <= 1; side += 2)
        blockAt({static_cast<float>(side) * kTroughWidth * 0.5f, -0.08f, length * 0.5f}, 0.08f, kTroughWall, length);
}

}  // namespace

void drawSlideTower(const SiteLayout& site) {
    glPushMatrix();
    applyPlacement(site.slideTower);

    setColor(palette::kAccentBlue);  // four columns
    for (int i = 0; i < 4; ++i) {
        glPushMatrix();
        glTranslatef((i % 2 ? 1.0f : -1.0f) * (kHalf - 0.2f), 0.0f, (i / 2 ? 1.0f : -1.0f) * (kHalf - 0.2f));
        shapes::cylinder(kColumnRadius, kSlideTopDeck + 1.8f, 10);
        glPopMatrix();
    }
    drawDeck(kMidDeck, {true, true, false});        // reached by the first flight on +x
    drawDeck(kSlideTopDeck, {false, false, true});  // reached from -x; the slide leaves at +z

    // A pyramid roof: a four-sided cone turned by 45 degrees.
    glPushMatrix();
    glTranslatef(0.0f, kSlideTopDeck + 1.8f, 0.0f);
    glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
    setColor(palette::kCanvasRed);
    shapes::cone(kHalf * 1.6f, 1.4f, 4);
    glPopMatrix();

    // Stairs: the first flight on the +x side climbs towards -z to the middle
    // deck, the second on the -x side climbs back towards +z to the top.
    setColor(palette::kConcrete);
    glPushMatrix();
    glTranslatef(kStairX, 0.0f, kHalf);
    steppedPrism(kFlightSteps, kStepHeight, kStepDepth, kStairWidth);
    glPopMatrix();
    blockAt({-kStairX, 0.0f, 0.0f}, kStairWidth, kMidDeck, kSlideTowerSize);  // a solid base under the second flight
    glPushMatrix();
    glTranslatef(-kStairX, kMidDeck, -kHalf);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    steppedPrism(kFlightSteps, kStepHeight, kStepDepth, kStairWidth);
    glPopMatrix();
    glPopMatrix();

    // The slide pieces, each tilted down about its own x axis, with a post under its middle.
    for (const SlideSegment& s : site.slide) {
        glPushMatrix();
        glTranslatef(s.start.x, s.start.y, s.start.z);
        glRotatef(s.yawDeg, 0.0f, 1.0f, 0.0f);
        glRotatef(s.pitchDeg, 1.0f, 0.0f, 0.0f);  // rotation about x: the slope
        slideTrough(s.length);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(s.middle.x, 0.0f, s.middle.z);
        setColor(palette::kSteel);
        shapes::cylinder(0.1f, s.middle.y - 0.1f, 8);
        glPopMatrix();
    }
}

void drawKiosk(const SiteLayout& site) {
    constexpr float kHalfD = kKioskDepth * 0.5f;
    glPushMatrix();
    applyPlacement(site.kiosk);
    setColor(palette::kWhiteWall);
    block(kKioskWidth, kKioskHeight, kKioskDepth);
    setColor(palette::kDarkOpening);  // the serving opening
    blockAt({0.0f, 1.1f, kHalfD + 0.01f}, kKioskWidth - 1.6f, 1.2f, 0.02f);
    setColor(palette::kDeck);  // counter
    blockAt({0.0f, 1.05f, kHalfD + 0.2f}, kKioskWidth - 1.2f, 0.08f, 0.4f);
    setColor(palette::kAccentTeal);  // flat roof with an overhang
    blockAt({0.0f, kKioskHeight, 0.0f}, kKioskWidth + 1.0f, 0.25f, kKioskDepth + 1.0f);
    setColor(palette::kCanvasYellow);  // menu board on the roof
    blockAt({0.0f, kKioskHeight + 0.25f, kHalfD - 0.2f}, 3.0f, 0.8f, 0.1f);
    setColor(palette::kAccentBlue);  // recycling bins beside the kiosk
    for (int i = 0; i < 2; ++i) blockAt({kKioskWidth * 0.5f + 0.5f, 0.0f, 0.8f - 1.0f * static_cast<float>(i)}, 0.6f, 0.9f, 0.6f);
    glPopMatrix();
}

void drawKioskAwning(const SiteLayout& site, bool swapOrder) {
    constexpr float kAwningWidth = 5.0f, kAwningLength = 1.6f, kAwningTiltDeg = 20.0f;
    // The awning's centre in the kiosk frame (A) and its hinge, the back
    // edge, in the awning's own frame (p).
    const glm::vec3 anchor{0.0f, 2.45f, kKioskDepth * 0.5f + kAwningLength * 0.5f};
    const glm::vec3 hinge{0.0f, 0.0f, -kAwningLength * 0.5f};

    glPushMatrix();
    applyPlacement(site.kiosk);                       // T(K) Ry(yaw)
    glTranslatef(anchor.x, anchor.y, anchor.z);       // T(A)
    if (!swapOrder) {
        glTranslatef(hinge.x, hinge.y, hinge.z);      // T(p)
        glRotatef(kAwningTiltDeg, 1.0f, 0.0f, 0.0f);  // R = Rx(20): the front edge drops
        glTranslatef(-hinge.x, -hinge.y, -hinge.z);   // T(-p)
    } else {
        // The report experiment: R and T(p) swapped. T(p) T(-p) cancel and
        // the awning turns about its own centre, away from the wall.
        glRotatef(kAwningTiltDeg, 1.0f, 0.0f, 0.0f);
        glTranslatef(hinge.x, hinge.y, hinge.z);
        glTranslatef(-hinge.x, -hinge.y, -hinge.z);
    }
    setColor(palette::kCanvasRed);
    wedgePrism(kAwningWidth, kAwningLength, 0.12f, 0.05f);
    glPopMatrix();
}

}  // namespace team14
