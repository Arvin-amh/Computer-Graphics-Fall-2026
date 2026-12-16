#include "Displays.h"

#include <cmath>

#include "Car.h"
#include "Props.h"

namespace team11::displays {

using namespace citylab;

namespace {

constexpr float kBaseHeight = 0.3f;
constexpr float kPlateLength = 14.0f, kPlateWidth = 6.0f, kPlateThickness = 0.2f;
constexpr float kPistonRadius = 0.12f;
constexpr int kTurntablePosts = 12;

// Experiment for the report: when true, the hinge turn is written in the wrong
// order, R then T(p), instead of T(p) R T(-p). The ramp then swings about the
// middle of the base and no longer stays on its hinge.
constexpr bool kSwapOrderExperiment = false;

}  // namespace

void drawHillClimb(const Pose& pose) {
    glPushMatrix();
    applyPose(pose);

    setColor(palette::kConcrete);
    scaledBoxOnBase(0.0f, 0.0f, 0.0f, kRampBaseWidth, kBaseHeight, kRampBaseDepth);  // the foundation

    // The hinge p is the low end of the plate, in the display's frame.
    const float hingeX = -0.5f * kPlateLength, hingeY = kBaseHeight;
    const float tilt = kRampTiltDegrees;

    // two pistons: they hold the plate up where it is tilted by `tilt`
    setColor(palette::kSteel);
    const float reach = 0.8f * kPlateLength;
    const float pistonX = hingeX + reach * std::cos(toRadians(tilt));
    const float pistonTop = hingeY + reach * std::sin(toRadians(tilt));
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(pistonX, hingeY, side * 2.0f);
        shapes::cylinder(kPistonRadius, pistonTop - hingeY, 8, true);
        glPopMatrix();
    }

    glPushMatrix();
    if (kSwapOrderExperiment) {
        glRotatef(tilt, 0.0f, 0.0f, 1.0f);                  // R first ...
        glTranslatef(hingeX, hingeY, 0.0f);                 // ... then T(p): wrong order
    } else {
        glTranslatef(hingeX, hingeY, 0.0f);                 // T(p): the hinge goes back to its place
        glRotatef(tilt, 0.0f, 0.0f, 1.0f);                  // R: tilt about z (not about y)
        glTranslatef(-hingeX, -hingeY, 0.0f);               // T(-p): the hinge goes to the origin
    }
    // everything below is the tilted plate and what stands on it
    setColor({0.22f, 0.23f, 0.26f});
    scaledBox(0.0f, kBaseHeight + 0.5f * kPlateThickness, 0.0f, kPlateLength, kPlateThickness, kPlateWidth);
    setColor(palette::kYellow);
    for (float side : {-1.0f, 1.0f})
        scaledBox(0.0f, kBaseHeight + kPlateThickness + 0.02f, side * (0.5f * kPlateWidth - 0.15f), kPlateLength, 0.04f, 0.2f);
    glPushMatrix();
    glTranslatef(0.5f, kBaseHeight + kPlateThickness, 0.0f);  // the SUV stands on the plate
    CarSpec suv;
    suv.style = CarStyle::Suv;
    suv.paint = {0.92f, 0.45f, 0.08f};
    drawCar(suv);
    glPopMatrix();
    glPopMatrix();

    glPopMatrix();
}

void drawOutdoorTurntable(const Pose& pose) {
    glPushMatrix();
    applyPose(pose);
    setColor(palette::kConcreteDark);
    shapes::cylinder(kTurntableBaseRadius, 0.3f, 24, true);
    glTranslatef(0.0f, 0.3f, 0.0f);
    setColor({0.20f, 0.21f, 0.24f});
    shapes::cylinder(kTurntableBaseRadius - 0.6f, 0.12f, 24, true);
    setColor(palette::kAccent);
    glPushMatrix();
    glTranslatef(0.0f, 0.1f, 0.0f);
    shapes::torus(kTurntableBaseRadius - 0.9f, 0.05f, 24, 3);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, 0.12f, 0.0f);
    glRotatef(25.0f, 0.0f, 1.0f, 0.0f);
    CarSpec coupe;
    coupe.style = CarStyle::Sport;
    coupe.paint = palette::kYellow;
    coupe.doorAjarDegrees = 45.0f;
    drawCar(coupe);
    glPopMatrix();
    glPopMatrix();

    // a ring of rope posts round the platform: positions come from a circle
    glPushMatrix();
    applyPose(pose);
    for (int k = 0; k < kTurntablePosts; ++k) {
        const float a = 2.0f * kPi * static_cast<float>(k) / kTurntablePosts;
        glPushMatrix();
        glTranslatef((kTurntableBaseRadius + 0.7f) * std::cos(a), 0.0f, (kTurntableBaseRadius + 0.7f) * std::sin(a));
        drawStanchion();
        glPopMatrix();
    }
    glPopMatrix();
}

void addColliders(Context& ctx, const Pose& ramp, const Pose& turntable) {
    addColliderBox(ctx, poseMatrix(ramp), {-0.5f * kRampBaseWidth, 0.0f, -0.5f * kRampBaseDepth}, {0.5f * kRampBaseWidth, 6.0f, 0.5f * kRampBaseDepth});
    const float r = kTurntableBaseRadius + 0.9f;
    addColliderBox(ctx, poseMatrix(turntable), {-r, 0.0f, -r}, {r, 2.5f, r});
}

}  // namespace team11::displays
