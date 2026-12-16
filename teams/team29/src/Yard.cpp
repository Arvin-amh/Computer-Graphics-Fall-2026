// The working yard: the gatehouse with its weighbridge and barrier, the
// citizens' drop-off deck above the skips, and the landmark on the plaza.

#include <cmath>

#include "Structures.h"

namespace team29 {

using namespace citylab;

namespace {

// ---- gatehouse ----
constexpr float kBoothHeight = 2.9f;
constexpr float kArmRootHeight = 0.16f, kArmRootWidth = 0.10f;
constexpr float kArmTipHeight = 0.08f, kArmTipWidth = 0.06f;
constexpr int kArmStripes = 4;

// ---- drop-off ----
constexpr float kRailHeight = 1.0f, kRailPostSpacing = 1.6f;
constexpr float kBayLength = 5.0f, kBayWidth = 2.6f;

// ---- landmark ----
constexpr float kPlinthRadius = 3.0f, kPlinthHeight = 0.6f;
constexpr float kSymbolRadius = 3.0f;
constexpr float kSymbolLift = 0.8f;  // between the plinth and the lowest arrow

void drawWeighbridge(const Rect& bridge) {
    const glm::vec3 c = bridge.center();
    const float w = bridge.width(), l = bridge.depth();
    glPushMatrix();
    glTranslatef(c.x, 0.0f, c.z);

    paint(palette::kConcrete);  // pit surround
    prim::blockOnGround(w + 0.8f, 0.12f, l + 0.4f);
    paint(palette::kSteel);  // the steel deck that weighs the truck
    glPushMatrix();
    glTranslatef(0.0f, 0.12f, 0.0f);
    prim::blockOnGround(w, 0.08f, l);
    glPopMatrix();
    paint(palette::kSteelDark);
    for (int i = 1; i < 10; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, 0.205f, l * (static_cast<float>(i) / 10.0f - 0.5f));
        prim::block(w, 0.02f, 0.1f);
        glPopMatrix();
    }

    paint(palette::kConcrete);  // a short ramp at each end (the hand-made wedge)
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, s * (0.5f * l + 0.7f));
        glRotatef(s > 0.0f ? 0.0f : 180.0f, 0.0f, 1.0f, 0.0f);  // the high end meets the deck
        prim::wedge(w, 0.2f, 1.4f);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawBooth(const Rect& booth) {
    const glm::vec3 c = booth.center();
    const float w = booth.width(), d = booth.depth();
    glPushMatrix();
    glTranslatef(c.x, 0.0f, c.z);

    paint(palette::kPlinth);
    prim::blockOnGround(w + 0.2f, 0.3f, d + 0.2f);
    paint(palette::kWhiteRender);
    glPushMatrix();
    glTranslatef(0.0f, 0.3f, 0.0f);
    prim::blockOnGround(w, kBoothHeight - 0.3f, d);
    glPopMatrix();

    paint(palette::kGlass);  // a window band all round, to watch the lane
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, 1.8f, s * (0.5f * d + 0.01f));
        prim::block(w - 0.5f, 1.0f, 0.04f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(s * (0.5f * w + 0.01f), 1.8f, 0.0f);
        prim::block(0.04f, 1.0f, d - 0.5f);
        glPopMatrix();
    }
    paint(palette::kFrame);  // door on the side away from the lane
    glPushMatrix();
    glTranslatef(0.5f * w + 0.03f, 0.3f, 0.9f);
    prim::blockOnGround(0.05f, 2.1f, 0.9f);
    glPopMatrix();

    paint(palette::kRecycleGreen);  // roof with an overhang
    glPushMatrix();
    glTranslatef(0.0f, kBoothHeight, 0.0f);
    prim::blockOnGround(w + 1.0f, 0.25f, d + 1.0f);
    glPopMatrix();
    glPopMatrix();
}

void drawBarrier(const GatehouseSpec& g) {
    const glm::vec3 hinge = g.barrierHinge;

    paint(palette::kWhiteRender);  // post and motor housing
    glPushMatrix();
    glTranslatef(hinge.x + 0.25f, 0.0f, hinge.z);
    prim::blockOnGround(0.45f, hinge.y + 0.1f, 0.45f);
    paint(palette::kSafetyYellow);
    glTranslatef(0.0f, hinge.y - 0.15f, 0.0f);
    prim::blockOnGround(0.55f, 0.4f, 0.55f);
    glPopMatrix();

    // The arm is modelled closed and centred on its own origin; it swings up
    // about the hinge p at its root end.
    const float len = g.armLength;
    const glm::vec3 p{0.5f * len, 0.0f, 0.0f};  // p, in the arm's frame
    glPushMatrix();
    glTranslatef(hinge.x - p.x, hinge.y - p.y, hinge.z - p.z);  // the closed arm, its root on the hinge
    glTranslatef(p.x, p.y, p.z);                               // T(p)
    glRotatef(-g.armRaise, 0.0f, 0.0f, 1.0f);                  // R
    glTranslatef(-p.x, -p.y, -p.z);                            // T(-p)
    paint(palette::kLineWhite);
    prim::taperedBeam(len, kArmRootHeight, kArmRootWidth, kArmTipHeight, kArmTipWidth);
    paint(palette::kSafetyRed);  // red bands, sized to the taper where they sit
    for (int i = 0; i < kArmStripes; ++i) {
        const float t = (2.0f * static_cast<float>(i) + 1.0f) / (2.0f * kArmStripes);  // 0 at the tip, 1 at the root
        const float h = kArmTipHeight + (kArmRootHeight - kArmTipHeight) * t;
        const float w = kArmTipWidth + (kArmRootWidth - kArmTipWidth) * t;
        glPushMatrix();
        glTranslatef(len * (t - 0.5f), 0.0f, 0.0f);
        prim::block(0.5f, h + 0.01f, w + 0.01f);
        glPopMatrix();
    }
    glPopMatrix();
}

void railing(float length) {  // along +z from the origin, on y = 0
    const int posts = static_cast<int>(std::ceil(length / kRailPostSpacing));
    paint(palette::kSafetyYellow);
    for (int i = 0; i <= posts; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, length * static_cast<float>(i) / static_cast<float>(posts));
        prim::blockOnGround(0.06f, kRailHeight, 0.06f);
        glPopMatrix();
    }
    for (const float y : {0.5f * kRailHeight, kRailHeight}) {
        glPushMatrix();
        glTranslatef(0.0f, y, 0.5f * length);
        prim::block(0.06f, 0.06f, length);
        glPopMatrix();
    }
}

}  // namespace

void drawGatehouse(const GatehouseSpec& gatehouse) {
    drawWeighbridge(gatehouse.weighbridge);
    drawBooth(gatehouse.booth);
    drawBarrier(gatehouse);
}

void drawDropOff(const DropOffSpec& drop, const std::vector<StreamPlacement>& skips) {
    const Rect& deck = drop.deck;
    const Rect& ramp = drop.ramp;

    paint(palette::kConcrete);  // the raised deck
    glPushMatrix();
    glTranslatef(deck.center().x, 0.0f, deck.center().z);
    prim::blockOnGround(deck.width(), drop.deckHeight, deck.depth());
    paint(palette::kAsphalt);
    glTranslatef(0.0f, drop.deckHeight + 0.01f, 0.0f);
    shapes::plane(deck.width() - 0.4f, deck.depth() - 0.4f);
    glPopMatrix();

    paint(palette::kLineWhite);  // parking bays along the edge above the skips
    const int bays = static_cast<int>(deck.depth() / kBayWidth);
    for (int i = 0; i <= bays; ++i) {
        glPushMatrix();
        glTranslatef(deck.x0 + 1.5f + 0.5f * kBayLength, drop.deckHeight + 0.03f, deck.z0 + 0.2f + kBayWidth * i);
        prim::block(kBayLength, 0.02f, 0.12f);
        glPopMatrix();
    }

    paint(palette::kAsphalt);  // the ramp up (the hand-made wedge)
    glPushMatrix();
    glTranslatef(ramp.center().x, 0.0f, ramp.center().z);
    prim::wedge(ramp.width(), drop.deckHeight, ramp.depth());
    glPopMatrix();

    glPushMatrix();  // railing along the deck edge, over the skips
    glTranslatef(deck.x0 + 0.1f, drop.deckHeight, deck.z0 + 0.1f);
    railing(deck.depth() - 0.2f);
    glPopMatrix();

    // Railing beside the ramp: it follows the slope, a rotation about x.
    const float slopeDegrees = glm::degrees(std::atan2(drop.deckHeight, ramp.depth()));
    glPushMatrix();
    glTranslatef(ramp.x0 + 0.1f, drop.deckHeight, ramp.z0);
    glRotatef(slopeDegrees, 1.0f, 0.0f, 0.0f);  // the +z end comes down to the ground
    railing(std::sqrt(ramp.depth() * ramp.depth() + drop.deckHeight * drop.deckHeight));
    glPopMatrix();

    for (const StreamPlacement& skip : skips) {  // a coloured sign over each skip
        glPushMatrix();
        glTranslatef(deck.x0 + 0.45f, drop.deckHeight, skip.at.position.z);
        paint(palette::kSteelDark);
        prim::blockOnGround(0.08f, 2.6f, 0.08f);
        glTranslatef(-0.06f, 2.3f, 0.0f);
        paint(streamColor(skip.stream));
        prim::block(0.06f, 0.8f, 1.8f);
        paint(palette::kLineWhite);
        glTranslatef(-0.04f, 0.0f, 0.0f);
        prim::block(0.02f, 0.14f, 1.3f);
        glPopMatrix();
    }
}

void drawLandmark(const glm::vec3& base) {
    glPushMatrix();
    glTranslatef(base.x, base.y, base.z);

    paint(palette::kPaverBorder);  // step and plinth
    shapes::cylinder(kPlinthRadius + 0.6f, 0.15f, 32);
    paint(palette::kConcrete);
    shapes::cylinder(kPlinthRadius, kPlinthHeight, 32);
    paint(palette::kRecycleGreenDark);
    glPushMatrix();
    glTranslatef(0.0f, kPlinthHeight, 0.0f);
    shapes::cylinder(kPlinthRadius - 0.35f, 0.04f, 32);
    glPopMatrix();

    // The symbol stands on a mast; three spokes tie every arrow to it.
    const float inradius = 0.5f * kSymbolRadius;
    const float centreY = kPlinthHeight + kSymbolLift + inradius + 0.08f * kSymbolRadius;
    paint(palette::kSteelDark);
    shapes::cylinder(0.16f, centreY, 12);
    glTranslatef(0.0f, centreY, 0.0f);
    for (int i = 0; i < 3; ++i) {
        glPushMatrix();
        glRotatef(120.0f * static_cast<float>(i), 0.0f, 0.0f, 1.0f);
        glTranslatef(0.0f, -0.5f * inradius, 0.0f);
        prim::block(0.12f, inradius, 0.12f);
        glPopMatrix();
    }
    fixtures::recyclingSymbol(palette::kRecycleGreen, kSymbolRadius);
    glPopMatrix();
}

}  // namespace team29
