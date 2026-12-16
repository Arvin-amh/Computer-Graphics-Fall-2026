#include "Site.h"

#include <cmath>

#include "Fixtures.h"
#include "Geometry.h"
#include "Palette.h"

namespace team23 {

using namespace citylab;

namespace {

// Layer heights keep coplanar surfaces from z-fighting.
constexpr float kLawnY = 0.01f;
constexpr float kPavementY = 0.02f;
constexpr float kMarkingY = 0.03f;
constexpr float kCurbHeight = 0.12f;
constexpr float kFenceInset = 0.3f;
constexpr float kFencePanel = 8.0f;

void flatArea(const Rect& r, float y, const Rgb& colour) {
    paint(colour);
    glPushMatrix();
    glTranslatef(r.centerX(), y, r.centerZ());
    shapes::plane(r.width(), r.depth());
    glPopMatrix();
}

void raisedArea(const Rect& r, float height, const Rgb& colour) {  // a curb-high slab
    paint(colour);
    glPushMatrix();
    glTranslatef(r.centerX(), 0.5f * height, r.centerZ());
    scaledBox(r.width(), height, r.depth());
    glPopMatrix();
}

// A straight run of fence panels from (x0, z) along +x (or along the rotated axis).
void fenceRun(float length) {
    const int panels = static_cast<int>(std::ceil(length / kFencePanel));
    const float panel = length / static_cast<float>(panels);
    for (int i = 0; i < panels; ++i) {
        glPushMatrix();
        glTranslatef(panel * static_cast<float>(i), 0.0f, 0.0f);
        drawFenceSegment(panel);
        glPopMatrix();
    }
}

}  // namespace

void drawGround(const Layout& l) {
    const Rect plot{-l.halfWidth, -l.halfDepth, l.halfWidth, l.halfDepth};
    flatArea(plot, kLawnY, palette::lawn);

    flatArea(l.mainRoad, kPavementY, palette::asphalt);
    flatArea(l.truckYard, kPavementY, palette::asphalt);
    flatArea(l.truckParking, kPavementY, palette::asphalt);
    flatArea(l.visitorParking, kPavementY, palette::asphalt);
    flatArea(l.containerYard, kPavementY, palette::yardConcrete);
    flatArea(l.lawnPath, kPavementY, palette::paving);
    flatArea(l.towerPlaza, kPavementY, palette::paving);

    raisedArea(l.officePlaza, kCurbHeight, palette::paving);
    // The sidewalk stops where the car-park aisle crosses it (the zebra crossing).
    raisedArea({l.sidewalk.x0, l.sidewalk.z0, l.sidewalk.x1, 37.5f}, kCurbHeight, palette::paving);
    raisedArea({l.sidewalk.x0, 43.5f, l.sidewalk.x1, l.sidewalk.z1}, kCurbHeight, palette::paving);
    flatArea({l.sidewalk.x0, 37.5f, l.sidewalk.x1, 43.5f}, kPavementY, palette::asphalt);

    // Hedge strip between the car park and the street fence.
    paint(palette::hedge);
    glPushMatrix();
    glTranslatef(l.visitorParking.centerX(), 0.45f, 0.5f * (l.visitorParking.z1 + l.halfDepth - kFenceInset));
    scaledBox(l.visitorParking.width(), 0.9f, 0.8f);
    glPopMatrix();

    paint(palette::markingWhite);
    for (const Rect& r : l.whiteLines) flatArea(r, kMarkingY, palette::markingWhite);
    for (const Rect& r : l.yellowLines) flatArea(r, kMarkingY, palette::markingYellow);
}

void drawFence(const Layout& l, float gateWidth) {
    const float x = l.halfWidth - kFenceInset, z = l.halfDepth - kFenceInset;
    const float gateEdge = 0.5f * gateWidth + 0.2f;

    glPushMatrix();  // back fence, along +x
    glTranslatef(-x, 0.0f, -z);
    fenceRun(2.0f * x);
    glPopMatrix();

    for (int side = -1; side <= 1; side += 2) {  // side fences, from the back towards the street
        glPushMatrix();
        glTranslatef(side * x, 0.0f, -z);
        glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);  // the run now heads along +z
        fenceRun(2.0f * z);
        glPopMatrix();
    }

    glPushMatrix();  // street fence, left of the gate
    glTranslatef(-x, 0.0f, z);
    fenceRun(x - gateEdge);
    glPopMatrix();
    glPushMatrix();  // street fence, right of the gate
    glTranslatef(gateEdge, 0.0f, z);
    fenceRun(x - gateEdge);
    glPopMatrix();
}

}  // namespace team23
