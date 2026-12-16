#include "Fixtures.h"

#include <cmath>

#include "Primitives.h"

namespace team29 {

using namespace citylab;

Rgb streamColor(Stream stream) {
    switch (stream) {
        case Stream::Paper: return {0.16f, 0.42f, 0.80f};
        case Stream::Cardboard: return {0.76f, 0.52f, 0.26f};
        case Stream::Plastic: return {0.97f, 0.78f, 0.12f};
        case Stream::Glass: return {0.16f, 0.56f, 0.28f};
        case Stream::Metal: return {0.82f, 0.25f, 0.20f};
        case Stream::Organic: return {0.50f, 0.34f, 0.18f};
        case Stream::General: return {0.34f, 0.35f, 0.37f};
    }
    return {1.0f, 1.0f, 1.0f};
}

Rgb baleColor(Stream stream) {
    switch (stream) {
        case Stream::Paper: return {0.86f, 0.87f, 0.91f};
        case Stream::Cardboard: return {0.68f, 0.53f, 0.35f};
        case Stream::Plastic: return {0.47f, 0.67f, 0.87f};
        case Stream::Glass: return {0.55f, 0.75f, 0.60f};
        case Stream::Metal: return {0.74f, 0.76f, 0.79f};
        case Stream::Organic: return palette::kCompost;
        case Stream::General: return {0.55f, 0.55f, 0.53f};
    }
    return {1.0f, 1.0f, 1.0f};
}

namespace fixtures {
namespace {

// A wheel whose axle lies along x, centred on the origin.
void wheel(float radius, float width, int slices) {
    glPushMatrix();
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);       // the cylinder's axis (y) now points along -x
    glTranslatef(0.0f, -0.5f * width, 0.0f);  // centre the tyre on the axle
    shapes::cylinder(radius, width, slices);
    glPopMatrix();
}

// ---- wheelie bin ----
constexpr float kBinWidth = 0.58f, kBinDepth = 0.72f, kBinHeight = 0.96f, kBinLift = 0.07f;
constexpr float kLidThickness = 0.05f, kLidOverhang = 0.03f;
constexpr float kBinWheelRadius = 0.11f, kBinWheelWidth = 0.06f;

// ---- skip ----
constexpr float kSkipBottomLength = 4.2f, kSkipBodyHeight = 1.6f, kSkipRunner = 0.15f;

// ---- window ----
constexpr float kFrame = 0.08f, kFrameDepth = 0.10f;

// ---- solar module ----
constexpr float kPanelWidth = 1.0f, kPanelLength = 1.7f, kPanelFrontHeight = 0.35f;
constexpr float kPanelTiltDegrees = 25.0f;

// ---- recursive tree ----
constexpr int kTreeDepth = 2;          // branching levels above the trunk
constexpr int kTreeChildren = 3;       // branches that grow from every tip
constexpr float kTrunkLength = 2.6f, kTrunkRadius = 0.2f;
constexpr float kBranchSpread = 30.0f;  // degrees between a branch and its parent
constexpr float kBranchShrink = 0.7f;   // length of a branch / length of its parent
constexpr float kLeafScale = 1.05f;     // crown radius / length of the last branch

// ---- refuse truck ----
constexpr float kTruckWheelRadius = 0.52f, kTruckWheelWidth = 0.36f, kTruckTrack = 2.0f;
constexpr float kAxleZ[] = {3.1f, -1.5f, -2.8f};
constexpr float kChassisTop = 0.35f;  // above the axle line

// One branch of the tree and, recursively, everything that grows from it.
void branch(int depth, float length, float radius, int variant) {
    paint(palette::kBark);
    shapes::cylinder(radius, length, 6, false);
    glTranslatef(0.0f, length, 0.0f);  // the children start at this branch's tip
    if (depth == 0) {
        paint(variant % 2 == 0 ? palette::kLeaves : palette::kLeavesLight);
        shapes::sphere(kLeafScale * length, 6, 4);
        return;
    }
    for (int i = 0; i < kTreeChildren; ++i) {
        glPushMatrix();
        glRotatef(360.0f / kTreeChildren * static_cast<float>(i) + 35.0f * static_cast<float>(depth), 0.0f, 1.0f,
                  0.0f);                                // around the parent
        glRotatef(kBranchSpread, 0.0f, 0.0f, 1.0f);     // away from the parent's axis
        branch(depth - 1, length * kBranchShrink, radius * 0.62f, variant + i);
        glPopMatrix();
    }
}

}  // namespace

void recyclingBin(Stream stream, float lidOpenDegrees) {
    const Rgb color = streamColor(stream);

    paint(color);  // body
    glPushMatrix();
    glTranslatef(0.0f, kBinLift + 0.5f * kBinHeight, 0.0f);
    prim::block(kBinWidth, kBinHeight, kBinDepth);
    glPopMatrix();

    paint(palette::kLineWhite);  // label on the front
    glPushMatrix();
    glTranslatef(0.0f, kBinLift + 0.62f * kBinHeight, 0.5f * kBinDepth + 0.005f);
    prim::block(0.26f, 0.26f, 0.01f);
    glPopMatrix();

    // The lid turns about the hinge on its back edge.
    const float lidWidth = kBinWidth + 2.0f * kLidOverhang, lidDepth = kBinDepth + 2.0f * kLidOverhang;
    const glm::vec3 hinge{0.0f, -0.5f * kLidThickness, -0.5f * lidDepth};  // p, in the lid's frame
    paint(shade(color, 0.8f));
    glPushMatrix();
    glTranslatef(0.0f, kBinLift + kBinHeight + 0.5f * kLidThickness, 0.0f);  // the lid on the body
    glTranslatef(hinge.x, hinge.y, hinge.z);                                // T(p)
    glRotatef(-lidOpenDegrees, 1.0f, 0.0f, 0.0f);                           // R
    glTranslatef(-hinge.x, -hinge.y, -hinge.z);                             // T(-p)
    prim::block(lidWidth, kLidThickness, lidDepth);
    glPopMatrix();

    paint(palette::kSteelDark);  // handle and wheels at the back
    glPushMatrix();
    glTranslatef(0.0f, kBinLift + kBinHeight - 0.06f, -0.5f * kBinDepth - 0.05f);
    prim::block(0.8f * kBinWidth, 0.04f, 0.05f);
    glPopMatrix();
    paint(palette::kRubber);
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(s * 0.5f * (kBinWidth + kBinWheelWidth), kBinWheelRadius, -0.5f * kBinDepth + 0.08f);
        wheel(kBinWheelRadius, kBinWheelWidth, 8);
        glPopMatrix();
    }
}

void bale(Stream stream) {
    glPushMatrix();
    glTranslatef(0.0f, 0.5f * kBaleHeight, 0.0f);
    paint(baleColor(stream));
    prim::block(kBaleWidth, kBaleHeight, kBaleLength);
    paint(palette::kSteelDark);  // two wire straps around the bale
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, s * 0.28f * kBaleLength);
        prim::block(kBaleWidth + 0.02f, kBaleHeight + 0.02f, 0.04f);
        glPopMatrix();
    }
    glPopMatrix();
}

void skipContainer(Stream stream) {
    const Rgb color = streamColor(stream);

    paint(palette::kSteelDark);  // runners
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, 0.5f * kSkipRunner, s * 0.35f * kSkipWidth);
        prim::block(kSkipBottomLength + 0.4f, kSkipRunner, 0.18f);
        glPopMatrix();
    }

    paint(color);  // body: the hand-made trapezoid prism
    glPushMatrix();
    glTranslatef(0.0f, kSkipRunner, 0.0f);
    prim::trapezoidPrism(kSkipBottomLength, kSkipLength, kSkipBodyHeight, kSkipWidth);
    glPopMatrix();

    const float rimY = kSkipRunner + kSkipBodyHeight;
    paint(baleColor(stream));  // what the skip holds, heaped above the rim
    glPushMatrix();
    glTranslatef(0.0f, rimY + 0.06f, 0.0f);
    prim::block(kSkipLength - 0.5f, 0.28f, kSkipWidth - 0.3f);
    glPopMatrix();

    paint(shade(color, 0.7f));  // rim and lifting lugs
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, rimY, s * 0.5f * kSkipWidth);
        prim::block(kSkipLength + 0.1f, 0.14f, 0.1f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(s * 0.5f * kSkipLength, rimY, 0.0f);
        prim::block(0.1f, 0.14f, kSkipWidth + 0.1f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(s * (0.5f * kSkipLength - 0.25f), kSkipRunner + 0.75f * kSkipBodyHeight, 0.0f);
        prim::block(0.3f, 0.25f, 1.4f);
        glPopMatrix();
    }
}

void window(float width, float height) {
    paint(palette::kGlass);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.02f);
    prim::block(width - kFrame, height - kFrame, 0.04f);
    glPopMatrix();

    paint(palette::kFrame);
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();  // head and bottom rail
        glTranslatef(0.0f, s * 0.5f * (height - kFrame), 0.5f * kFrameDepth);
        prim::block(width, kFrame, kFrameDepth);
        glPopMatrix();
        glPushMatrix();  // jambs
        glTranslatef(s * 0.5f * (width - kFrame), 0.0f, 0.5f * kFrameDepth);
        prim::block(kFrame, height, kFrameDepth);
        glPopMatrix();
    }
    glPushMatrix();  // mullion
    glTranslatef(0.0f, 0.0f, 0.5f * kFrameDepth);
    prim::block(0.6f * kFrame, height - 2.0f * kFrame, 0.8f * kFrameDepth);
    glPopMatrix();

    paint(palette::kConcrete);  // sill
    glPushMatrix();
    glTranslatef(0.0f, -0.5f * height - 0.04f, 0.09f);
    prim::block(width + 0.16f, 0.08f, 0.18f);
    glPopMatrix();
}

void solarPanel() {
    // The module turns about its lower (front) edge.
    const glm::vec3 edge{0.0f, 0.0f, 0.5f * kPanelLength};  // p, in the module's frame
    glPushMatrix();
    glTranslatef(0.0f, kPanelFrontHeight, 0.0f);
    glTranslatef(edge.x, edge.y, edge.z);            // T(p)
    glRotatef(kPanelTiltDegrees, 1.0f, 0.0f, 0.0f);  // R
    glTranslatef(-edge.x, -edge.y, -edge.z);         // T(-p)
    paint(palette::kSteel);
    prim::block(kPanelWidth + 0.04f, 0.03f, kPanelLength + 0.04f);  // frame
    glTranslatef(0.0f, 0.025f, 0.0f);
    paint(palette::kSolarBlue);
    prim::block(kPanelWidth, 0.02f, kPanelLength);  // cells
    glPopMatrix();

    // The stand: where the tilted edges end up decides the post heights.
    const float tilt = glm::radians(kPanelTiltDegrees);
    const float backZ = 0.5f * kPanelLength - kPanelLength * std::cos(tilt);
    const float backHeight = kPanelFrontHeight + kPanelLength * std::sin(tilt);
    paint(palette::kSteelDark);
    for (const float x : {-0.4f, 0.4f}) {
        glPushMatrix();
        glTranslatef(x, 0.0f, 0.5f * kPanelLength - 0.06f);
        prim::blockOnGround(0.05f, kPanelFrontHeight, 0.05f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(x, 0.0f, backZ + 0.06f);
        prim::blockOnGround(0.05f, backHeight - 0.05f, 0.05f);
        glPopMatrix();
    }
}

void tree() {
    glPushMatrix();
    branch(kTreeDepth, kTrunkLength, kTrunkRadius, 0);
    glPopMatrix();
}

void recyclingSymbol(const Rgb& color, float radius) {
    const float sideLength = radius * std::sqrt(3.0f);  // side of the triangle
    const float inradius = 0.5f * radius;               // centre to the middle of a side
    const float thickness = 0.16f * radius;             // width of an arrow's bar
    const float depth = 0.12f * radius;
    const float gap = 0.22f * radius;  // the arrows stop short of the corners
    const float head = 0.42f * radius;
    const float barStart = -0.5f * sideLength + gap;
    const float headStart = 0.5f * sideLength - gap - head;

    paint(color);
    for (int i = 0; i < 3; ++i) {
        glPushMatrix();
        glRotatef(120.0f * static_cast<float>(i), 0.0f, 0.0f, 1.0f);  // the next side of the triangle
        glTranslatef(0.0f, -inradius, 0.0f);                           // out to that side
        glPushMatrix();
        glTranslatef(0.5f * (barStart + headStart), 0.0f, 0.0f);
        prim::block(headStart - barStart, thickness, depth);
        glPopMatrix();
        glTranslatef(headStart, 0.0f, 0.0f);
        prim::arrowHead(2.4f * thickness, head, depth);
        glPopMatrix();
    }
}

void wasteTruck(const Rgb& bodyColor) {
    glPushMatrix();
    glTranslatef(0.0f, kTruckWheelRadius, 0.0f);  // chassis frame: on the axle line

    paint(palette::kSteelDark);  // chassis rails
    glPushMatrix();
    glTranslatef(0.0f, 0.5f * kChassisTop, -0.5f);
    prim::block(1.1f, kChassisTop, 8.0f);
    glPopMatrix();

    for (const float z : kAxleZ) {  // axles, each with its two wheels
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, z);
        paint(palette::kSteelDark);
        prim::block(kTruckTrack, 0.12f, 0.12f);
        for (const float s : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(s * 0.5f * kTruckTrack, 0.0f, 0.0f);
            paint(palette::kRubber);
            wheel(kTruckWheelRadius, kTruckWheelWidth, 12);
            paint(palette::kSteel);
            wheel(0.26f, kTruckWheelWidth + 0.02f, 8);
            glPopMatrix();
        }
        glPopMatrix();
    }

    glPushMatrix();  // cab
    glTranslatef(0.0f, kChassisTop + 1.2f, 3.3f);
    paint(palette::kCabWhite);
    prim::block(kTruckWidth, 2.4f, 2.0f);
    paint(palette::kGlass);
    glPushMatrix();
    glTranslatef(0.0f, 0.45f, 1.01f);
    prim::block(2.2f, 0.95f, 0.04f);  // windscreen
    glPopMatrix();
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(s * 1.26f, 0.45f, 0.25f);
        prim::block(0.04f, 0.8f, 1.0f);  // side windows
        glPopMatrix();
    }
    paint(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, -1.05f, 1.05f);
    prim::block(kTruckWidth, 0.3f, 0.2f);  // bumper
    glPopMatrix();
    glPopMatrix();

    glPushMatrix();  // body
    glTranslatef(0.0f, kChassisTop + 1.4f, -1.2f);
    paint(bodyColor);
    prim::block(kTruckWidth, 2.8f, 5.0f);
    paint(palette::kCabWhite);
    glPushMatrix();
    glTranslatef(0.0f, -0.8f, 0.0f);
    prim::block(kTruckWidth + 0.02f, 0.22f, 5.02f);  // stripe
    glPopMatrix();
    for (const float s : {-1.0f, 1.0f}) {  // the symbol on both sides
        glPushMatrix();
        glTranslatef(s * (0.5f * kTruckWidth + 0.04f), 0.25f, 0.0f);
        glRotatef(90.0f * s, 0.0f, 1.0f, 0.0f);
        recyclingSymbol(palette::kCabWhite, 0.75f);
        glPopMatrix();
    }
    glPopMatrix();

    glPushMatrix();  // rear loader
    glTranslatef(0.0f, kChassisTop + 1.25f, -4.15f);
    paint(shade(bodyColor, 0.75f));
    prim::block(kTruckWidth - 0.1f, 2.5f, 1.3f);
    glPopMatrix();

    glPopMatrix();
}

void bollard() {
    paint(palette::kSafetyYellow);
    shapes::cylinder(0.11f, 1.0f, 10);
    paint(palette::kRubber);
    glPushMatrix();
    glTranslatef(0.0f, 0.72f, 0.0f);
    shapes::cylinder(0.115f, 0.12f, 10, false);
    glPopMatrix();
}

}  // namespace fixtures
}  // namespace team29
