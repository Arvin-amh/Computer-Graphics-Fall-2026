#include "Furniture.h"

#include "CustomShapes.h"
#include "Primitives.h"

namespace team14 {

using namespace citylab;

void sunLounger(float backrestDeg) {
    constexpr float kLength = 2.0f, kWidth = 0.7f, kSeatY = 0.35f;
    constexpr float kBackrestLength = 0.75f;

    setColor(palette::kSteel);  // four legs
    for (int i = 0; i < 4; ++i) {
        const float x = (i % 2 ? 1.0f : -1.0f) * (kWidth * 0.5f - 0.05f);
        const float z = (i / 2 ? 1.0f : -1.0f) * (kLength * 0.5f - 0.1f);
        blockAt({x, 0.0f, z}, 0.05f, kSeatY, 0.05f);
    }
    setColor(palette::kCanvasWhite);  // frame
    blockAt({0.0f, kSeatY, 0.0f}, kWidth, 0.06f, kLength);
    setColor(palette::kAccentTeal);  // cushion on the flat part
    blockAt({0.0f, kSeatY + 0.06f, 0.35f}, kWidth - 0.08f, 0.08f, kLength - kBackrestLength - 0.05f);

    // The backrest turns about its hinge, the edge towards the feet:
    // p = (0, 0, +kBackrestLength / 2) in the backrest's own frame.
    const float hingeZ = kBackrestLength * 0.5f;
    glPushMatrix();
    glTranslatef(0.0f, kSeatY + 0.06f, -kLength * 0.5f + hingeZ);  // the backrest's place on the frame
    glTranslatef(0.0f, 0.0f, hingeZ);                                // T(p)
    glRotatef(backrestDeg, 1.0f, 0.0f, 0.0f);                        // R: lift the head end about x
    glTranslatef(0.0f, 0.0f, -hingeZ);                               // T(-p)
    blockAt({0.0f, 0.0f, 0.0f}, kWidth - 0.08f, 0.08f, kBackrestLength);
    glPopMatrix();
}

void beachUmbrella() {
    setColor(palette::kConcrete);  // base
    shapes::cylinder(0.3f, 0.12f, 10);
    setColor(palette::kCanvasWhite);  // pole
    shapes::cylinder(0.035f, 2.5f, 6, false);
    glPushMatrix();
    glTranslatef(0.0f, 1.95f, 0.0f);
    setColor(palette::kCanvasRed);  // canopy: a low eight-sided cone
    shapes::cone(1.5f, 0.55f, 8);
    glTranslatef(0.0f, 0.55f, 0.0f);
    setColor(palette::kCanvasWhite);  // finial
    shapes::sphere(0.07f, 6, 4);
    glPopMatrix();
    setColor(palette::kCanvasYellow);  // a valance hanging from every rib
    for (int i = 0; i < 8; ++i) {
        glPushMatrix();
        glRotatef(22.5f + 45.0f * static_cast<float>(i), 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, 1.83f, 1.39f);
        block(1.1f, 0.12f, 0.02f);
        glPopMatrix();
    }
}

void palmTree() {
    constexpr int kTrunkPieces = 5;
    constexpr float kPieceHeight = 1.15f;
    constexpr int kFronds = 7;

    glPushMatrix();
    setColor(palette::kTrunk);
    for (int i = 0; i < kTrunkPieces; ++i) {  // each piece leans a little more: a curved trunk
        const float r = 0.22f - 0.025f * static_cast<float>(i);
        shapes::cylinder(r, kPieceHeight, 8, false);
        glTranslatef(0.0f, kPieceHeight, 0.0f);
        glRotatef(4.0f, 0.0f, 0.0f, 1.0f);
    }
    // Crown: fronds spread around y, each drooping about x.
    setColor(palette::kPalmLeaf);
    for (int i = 0; i < kFronds; ++i) {
        glPushMatrix();
        glRotatef(360.0f / kFronds * static_cast<float>(i), 0.0f, 1.0f, 0.0f);
        glRotatef(8.0f + 14.0f * static_cast<float>(i % 2), 1.0f, 0.0f, 0.0f);  // droop
        glTranslatef(0.0f, 0.0f, 1.2f);
        block(0.55f, 0.06f, 2.4f);
        glPopMatrix();
    }
    setColor(palette::kTrunk);  // coconuts
    for (int i = 0; i < 3; ++i) {
        glPushMatrix();
        glRotatef(120.0f * static_cast<float>(i), 0.0f, 1.0f, 0.0f);
        glTranslatef(0.18f, -0.15f, 0.0f);
        shapes::sphere(0.12f, 6, 4);
        glPopMatrix();
    }
    glPopMatrix();
}

void startingBlock() {
    setColor(palette::kSteel);  // pedestal
    block(0.45f, 0.35f, 0.45f);
    glPushMatrix();
    glTranslatef(0.0f, 0.35f, 0.0f);
    setColor(palette::kCanvasWhite);  // the sloped platform, higher at the back
    wedgePrism(0.52f, 0.62f, 0.4f, 0.3f);
    glPopMatrix();
    setColor(palette::kAccentBlue);  // lane number plate on the back
    blockAt({0.0f, 0.4f, -0.32f}, 0.4f, 0.22f, 0.02f);
    setColor(palette::kSteel);  // backstroke grip bar
    blockAt({0.0f, 0.62f, -0.27f}, 0.5f, 0.04f, 0.04f);
}

void spectatorSeat() {
    setColor(palette::kSteel);  // post
    blockAt({0.0f, 0.0f, 0.0f}, 0.06f, 0.42f, 0.06f);
    setColor(palette::kSeatBlue);
    blockAt({0.0f, 0.42f, 0.02f}, 0.46f, 0.05f, 0.42f);  // seat pan
    blockAt({0.0f, 0.47f, -0.18f}, 0.46f, 0.42f, 0.05f);  // backrest
}

void windowBay(float width, float height) {
    constexpr float kFrame = 0.12f;
    setColor(palette::kFrame);
    blockAt({0.0f, 0.0f, 0.0f}, width, kFrame, kFrame);                          // sill
    blockAt({0.0f, height - kFrame, 0.0f}, width, kFrame, kFrame);               // head
    blockAt({-(width - kFrame) * 0.5f, 0.0f, 0.0f}, kFrame, height, kFrame);    // jambs
    blockAt({(width - kFrame) * 0.5f, 0.0f, 0.0f}, kFrame, height, kFrame);
    blockAt({0.0f, 0.0f, 0.0f}, kFrame * 0.5f, height, kFrame * 0.5f);         // mullion
    beginTransparent(palette::kGlass);
    blockAt({0.0f, kFrame, 0.0f}, width - 2.0f * kFrame, height - 2.0f * kFrame, 0.03f);
    endTransparent();
}

void cafeTable() {
    setColor(palette::kSteel);
    shapes::cylinder(0.05f, 0.72f, 6);
    glPushMatrix();
    glTranslatef(0.0f, 0.72f, 0.0f);
    setColor(palette::kCanvasWhite);
    shapes::cylinder(0.45f, 0.04f, 12);
    glPopMatrix();
    setColor(palette::kAccentTeal);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(0.75f * static_cast<float>(side), 0.0f, 0.0f);
        shapes::cylinder(0.18f, 0.45f, 8);
        glPopMatrix();
    }
}

namespace {

constexpr float kBranchSpread = 32.0f;  // degrees between a branch and its children
constexpr float kBranchShrink = 0.68f;

void branch(int depth, float length, float radius) {
    setColor(palette::kTrunk);
    shapes::cylinder(radius, length, 5, false);
    glPushMatrix();
    glTranslatef(0.0f, length, 0.0f);  // the children start at the tip, in this branch's frame
    if (depth == 0) {
        setColor(palette::kTreeLeaf);
        block(1.1f, 0.9f, 1.1f);
    } else {
        for (int k = 0; k < 3; ++k) {
            glPushMatrix();
            glRotatef(120.0f * static_cast<float>(k) + 25.0f * static_cast<float>(depth), 0.0f, 1.0f, 0.0f);
            glRotatef(kBranchSpread, 0.0f, 0.0f, 1.0f);
            branch(depth - 1, length * kBranchShrink, radius * kBranchShrink);
            glPopMatrix();
        }
    }
    glPopMatrix();
}

}  // namespace

void branchingTree(int depth) { branch(depth, 2.6f, 0.2f); }

}  // namespace team14
