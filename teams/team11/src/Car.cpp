#include "Car.h"

#include "CustomShapes.h"

namespace team11 {

using namespace citylab;

namespace {

// The numbers that make a sports car different from an SUV. The parts are
// sized with these numbers (not scaled as a whole), so wheels stay round.
struct CarShape {
    float length, width;
    float wheelRadius, clearance;  // ground clearance under the body
    float bodyHeight;
    float cabinX;                  // where the cabin stands along the car
    float cabinBaseLength, cabinTopLength, cabinHeight, cabinTopShift;
    bool spoiler;
};

constexpr CarShape kShapes[4] = {
    //  L     W     wheel  clear body   cabinX base  top   height shift  spoiler
    {4.40f, 1.90f, 0.33f, 0.18f, 0.55f, -0.30f, 2.30f, 1.30f, 0.48f, -0.30f, true},   // Sport
    {4.70f, 1.85f, 0.34f, 0.20f, 0.65f, -0.20f, 2.70f, 1.70f, 0.60f, -0.25f, false},  // Sedan
    {4.60f, 1.95f, 0.40f, 0.30f, 0.85f, -0.25f, 3.00f, 2.40f, 0.78f, -0.15f, false},  // Suv
    {3.90f, 1.75f, 0.32f, 0.20f, 0.70f, -0.30f, 2.50f, 1.90f, 0.66f, -0.30f, false},  // Hatch
};

constexpr float kTyreWidth = 0.28f;
constexpr float kBumperDepth = 0.14f;

const CarShape& shapeOf(CarStyle style) { return kShapes[static_cast<int>(style)]; }

// One wheel: a tyre and a rim, both cylinders. A cylinder stands along y, so
// Rx(90) lays it down along z. The wheel's middle is the origin.
void drawWheel(const CarShape& s) {
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);                // Rx: from standing to lying (axis along z)
    glTranslatef(0.0f, -0.5f * kTyreWidth, 0.0f);      // centre the cylinder on its own middle
    setColor(palette::kTire);
    shapes::cylinder(s.wheelRadius, kTyreWidth, 10, true);
    setColor(palette::kSteel);
    glTranslatef(0.0f, -0.01f, 0.0f);
    shapes::cylinder(0.62f * s.wheelRadius, kTyreWidth + 0.02f, 6, true);
    glPopMatrix();
}

// The door panel on one side, in the car's frame. The caller rotates it.
void drawDoorPanel(const CarShape& s, float side, const Rgb& paint) {
    const float bodyBottom = s.clearance;
    const float length = s.cabinBaseLength - 0.35f;
    const float centreX = s.cabinX - 0.05f;
    setColor(paint);
    scaledBox(centreX, bodyBottom + 0.5f * (s.bodyHeight - 0.06f) + 0.04f, side * (0.5f * s.width + 0.02f), length,
              s.bodyHeight - 0.10f, 0.04f);
}

}  // namespace

float carLength(CarStyle style) { return shapeOf(style).length; }
float carWidth(CarStyle style) { return shapeOf(style).width; }

void drawCar(const CarSpec& spec) {
    const CarShape& s = shapeOf(spec.style);
    const float halfL = 0.5f * s.length, halfW = 0.5f * s.width;
    const float bodyBottom = s.clearance, bodyTop = s.clearance + s.bodyHeight;

    // 1. the lower body: a unit cube stretched by S(length, height, width)
    setColor(spec.paint);
    scaledBox(0.0f, bodyBottom + 0.5f * s.bodyHeight, 0.0f, s.length, s.bodyHeight, s.width);

    // 2. the cabin: a hand-made tapered block (raked windscreen), glass-dark
    setColor({0.10f, 0.14f, 0.20f});
    glPushMatrix();
    glTranslatef(s.cabinX, bodyTop, 0.0f);
    handmade::taperedBlock(s.cabinBaseLength, 0.90f * s.width, s.cabinTopLength, 0.78f * s.width, s.cabinHeight,
                           s.cabinTopShift);
    glPopMatrix();

    // 3. the roof panel, in the colour of the paint
    setColor(spec.paint);
    scaledBox(s.cabinX + s.cabinTopShift, bodyTop + s.cabinHeight + 0.02f, 0.0f, s.cabinTopLength, 0.04f,
              0.78f * s.width);

    // 4. the four wheels: a loop over the corners, mirrored by the signs
    const float wheelBase = 0.62f * s.length;
    for (int axle = 0; axle < 2; ++axle) {
        for (int side = 0; side < 2; ++side) {
            const float x = (axle == 0 ? 0.5f : -0.5f) * wheelBase;
            const float z = (side == 0 ? 1.0f : -1.0f) * (halfW - 0.06f);
            glPushMatrix();
            glTranslatef(x, s.wheelRadius, z);
            drawWheel(s);
            glPopMatrix();
        }
    }

    // 5. lights, bumpers and mirrors: small parts with their own size
    setColor({0.98f, 0.95f, 0.75f});  // headlights
    for (float side : {-1.0f, 1.0f}) scaledBox(halfL - 0.02f, bodyBottom + 0.65f * s.bodyHeight, side * (halfW - 0.36f), 0.06f, 0.12f, 0.38f);
    setColor(palette::kRed);          // tail lights
    for (float side : {-1.0f, 1.0f}) scaledBox(-halfL + 0.02f, bodyBottom + 0.65f * s.bodyHeight, side * (halfW - 0.36f), 0.06f, 0.12f, 0.38f);
    setColor(palette::kDarkMetal);    // bumpers
    scaledBox(halfL - 0.5f * kBumperDepth + 0.03f, bodyBottom + 0.13f, 0.0f, kBumperDepth, 0.26f, 0.98f * s.width);
    scaledBox(-halfL + 0.5f * kBumperDepth - 0.03f, bodyBottom + 0.13f, 0.0f, kBumperDepth, 0.26f, 0.98f * s.width);
    setColor(spec.paint);             // mirrors
    for (float side : {-1.0f, 1.0f})
        scaledBox(s.cabinX + 0.5f * s.cabinBaseLength - 0.35f, bodyTop + 0.14f, side * (halfW + 0.08f), 0.14f, 0.10f, 0.18f);

    // 6. a rear wing for the sports car: two stands and a plate
    if (s.spoiler) {
        setColor(palette::kDarkMetal);
        for (float side : {-1.0f, 1.0f}) scaledBox(-halfL + 0.35f, bodyTop + 0.12f, side * 0.55f, 0.10f, 0.24f, 0.06f);
        scaledBox(-halfL + 0.35f, bodyTop + 0.27f, 0.0f, 0.42f, 0.04f, 1.55f);
    }

    // 7. the doors. The left one is closed. The right one may stand ajar: it
    //    turns about its front edge, which is a point other than its centre, so
    //    the turn is  T(p) * R * T(-p)  with p = the hinge.
    drawDoorPanel(s, -1.0f, spec.paint);
    const float hingeX = s.cabinX - 0.05f + 0.5f * (s.cabinBaseLength - 0.35f);  // front edge of the door
    const float hingeZ = halfW + 0.02f;
    glPushMatrix();
    glTranslatef(hingeX, 0.0f, hingeZ);                  // T(p): put the hinge back where it was
    glRotatef(spec.doorAjarDegrees, 0.0f, 1.0f, 0.0f);   // R: swing the door about the vertical axis
    glTranslatef(-hingeX, 0.0f, -hingeZ);                // T(-p): bring the hinge to the origin
    drawDoorPanel(s, 1.0f, spec.paint);
    glPopMatrix();
}

}  // namespace team11
