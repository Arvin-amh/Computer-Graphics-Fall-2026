#include "Landmark.h"

#include <cmath>

namespace team11::landmark {

using namespace citylab;

namespace {

constexpr float kPlinthHeight = 0.5f;
constexpr float kTyreRingRadius = 4.2f, kTyreTubeRadius = 1.0f;       // outer radius = 5.2 m
constexpr float kRimRadius = 3.1f;
constexpr float kAxleHeight = kPlinthHeight + kWheelOuterRadius + 0.2f;
constexpr float kLegZ = -1.4f;                                        // the legs stand behind the wheel
constexpr float kLegFootX = 2.2f;
constexpr int kSpokes = 10;
constexpr int kLugNuts = 5;

}  // namespace

void draw(const Pose& pose) {
    glPushMatrix();
    applyPose(pose);

    // base: a round plinth with a glowing ring, and a plaque
    setColor(palette::kConcreteDark);
    shapes::cylinder(kPlinthRadius, kPlinthHeight, 24, true);
    setColor(palette::kAccent);
    glPushMatrix();
    glTranslatef(0.0f, kPlinthHeight, 0.0f);
    shapes::torus(kPlinthRadius - 0.4f, 0.08f, 24, 3);
    glPopMatrix();
    setColor(palette::kDarkMetal);
    scaledBox(0.0f, kPlinthHeight + 0.15f, kPlinthRadius - 1.0f, 2.6f, 0.3f, 0.15f);

    // two legs, leaning in towards the axle: Rz(+-angle) on a long thin box
    const float legRise = kAxleHeight - kPlinthHeight;
    const float legLength = std::sqrt(kLegFootX * kLegFootX + legRise * legRise);
    const float legAngle = toDegrees(std::atan2(kLegFootX, legRise));
    setColor(palette::kSteel);
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * 0.5f * kLegFootX, kPlinthHeight + 0.5f * legRise, kLegZ);
        glRotatef(side * legAngle, 0.0f, 0.0f, 1.0f);
        glScalef(0.35f, legLength, 0.35f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // everything of the wheel lives in the frame of its axle
    glPushMatrix();
    glTranslatef(0.0f, kAxleHeight, 0.0f);

    glPushMatrix();  // axle: a cylinder turned from standing (y) to lying (z)
    glTranslatef(0.0f, 0.0f, kLegZ - 0.2f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    setColor(palette::kDarkMetal);
    shapes::cylinder(0.22f, 2.0f, 12, true);
    glPopMatrix();

    glPushMatrix();  // tyre and rim: tori turned upright (the torus lies in the XZ plane)
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    setColor(palette::kTire);
    shapes::torus(kTyreRingRadius, kTyreTubeRadius, 24, 10);
    setColor(palette::kSteel);
    shapes::torus(kRimRadius, 0.14f, 24, 6);
    glPopMatrix();

    setColor(palette::kAccent);  // spokes: one box, turned about the hub by Rz(k * 36 degrees)
    for (int k = 0; k < kSpokes; ++k) {
        glPushMatrix();
        glRotatef(360.0f * static_cast<float>(k) / kSpokes, 0.0f, 0.0f, 1.0f);
        scaledBox(0.0f, 0.5f * (kRimRadius + 0.7f), 0.0f, 0.16f, kRimRadius - 0.7f, 0.12f);
        glPopMatrix();
    }

    glPushMatrix();  // hub, hub cap and lug nuts
    glTranslatef(0.0f, 0.0f, -0.25f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    setColor(palette::kSteel);
    shapes::cylinder(0.7f, 0.6f, 16, true);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.2f);
    glScalef(1.0f, 1.0f, 0.5f);  // a flattened cap
    setColor(palette::kRed);
    shapes::sphere(0.45f, 10, 6);
    glPopMatrix();
    setColor(palette::kWhite);
    for (int k = 0; k < kLugNuts; ++k) {
        glPushMatrix();
        glRotatef(72.0f * static_cast<float>(k), 0.0f, 0.0f, 1.0f);
        glTranslatef(0.0f, 0.58f, 0.32f);
        shapes::sphere(0.09f, 5, 3);
        glPopMatrix();
    }
    glPopMatrix();  // axle frame

    // four spot lights round the plinth, by a rule: every 90 degrees
    setColor(palette::kDarkMetal);
    for (int k = 0; k < 4; ++k) {
        glPushMatrix();
        glRotatef(45.0f + 90.0f * static_cast<float>(k), 0.0f, 1.0f, 0.0f);
        glTranslatef(kPlinthRadius - 0.5f, kPlinthHeight, 0.0f);
        shapes::cylinder(0.14f, 0.5f, 8, true);
        glPopMatrix();
    }
    glPopMatrix();
}

void addColliders(Context& ctx, const Pose& pose) {
    addColliderBox(ctx, poseMatrix(pose), {-kPlinthRadius, 0.0f, -kPlinthRadius}, {kPlinthRadius, kPlinthHeight + 0.3f, kPlinthRadius});
    addColliderBox(ctx, poseMatrix(pose), {-kWheelOuterRadius, 0.0f, -1.7f}, {kWheelOuterRadius, 2.0f * kWheelOuterRadius + 1.0f, 1.2f});
}

}  // namespace team11::landmark
