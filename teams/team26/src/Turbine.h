#pragma once

#include <algorithm>
#include <array>
#include <cmath>

#include "CustomGeometry.h"
#include "Furniture.h"

namespace team26 {

struct BladeSegment {
    glm::vec3 size;
    glm::vec3 position;
};

struct TurbineData {
    glm::vec3 position;
    float yaw;
    float towerHeight;
    float rotorAngle;
    std::array<BladeSegment, 4> segments;
    float coneHeight = 0.0f;
    float tubeBottom = 0.0f;
    float tubeHeight = 0.0f;
    bool showHatch = false;
    float antennaHeight = 0.0f;  // set by prepareTurbine(): beacon ends above the highest blade tip
};

namespace turbine_detail {

inline constexpr int kTowerSlices = 16;
inline constexpr int kHubSlices = 12;
inline constexpr int kHubStacks = 8;
inline constexpr float kBaseHeight = 0.28f;
inline constexpr float kFlangeHeight = 0.18f;
inline constexpr float kTowerStart = kBaseHeight + kFlangeHeight;
inline constexpr float kTowerRadius = 1.05f;
inline constexpr float kUpperRadiusFraction = 0.4f;
inline constexpr float kConeHeightFraction = 0.78f;
inline constexpr float kNacelleHalfHeight = 0.75f;
inline constexpr float kRotorZ = 2.7f;
inline constexpr float kBladeRootOffset = 0.55f;
inline constexpr float kAntennaZ = 0.9f;        // on the nacelle roof, between hatch and hub
inline constexpr float kBeaconClearance = 0.8f;  // beacon sits this far above the highest blade tip
inline constexpr float kAntennaRadius = 0.05f;
inline constexpr float kBeaconRadius = 0.16f;
inline constexpr float kHatchPivotX = -0.6f;
inline constexpr float kHatchAngle = 35.0f;
inline constexpr std::array<float, 3> kBladeAngles{{0.0f, 120.0f, 240.0f}};
inline const glm::vec3 kTowerColor{0.89f, 0.93f, 0.92f};
inline const glm::vec3 kBladeColor{0.97f, 0.96f, 0.87f};
inline const glm::vec3 kAccentColor{0.12f, 0.48f, 0.49f};

// Cone and upper tube overlap deliberately to form one tapered tower.
inline void drawTower(const TurbineData& data) {
    glColor3f(0.65f, 0.69f, 0.65f);
    citylab::shapes::cylinder(1.8f, kBaseHeight, kTowerSlices);
    glPushMatrix();
    glTranslatef(0.0f, kBaseHeight, 0.0f);
    glColor3f(kMetal.r, kMetal.g, kMetal.b);
    citylab::shapes::cylinder(1.2f, kFlangeHeight, kTowerSlices);
    glPopMatrix();

    glColor3f(kTowerColor.r, kTowerColor.g, kTowerColor.b);
    glPushMatrix();
    glTranslatef(0.0f, kTowerStart, 0.0f);
    glScalef(kTowerRadius, data.coneHeight, kTowerRadius);
    citylab::shapes::cone(1.0f, 1.0f, kTowerSlices);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, data.tubeBottom, 0.0f);
    citylab::shapes::cylinder(kTowerRadius * kUpperRadiusFraction,
                            data.tubeHeight, kTowerSlices);
    glPopMatrix();

    furnitureBox({0.0f, 1.4f, 1.0f}, {0.8f, 1.8f, 0.42f}, kAccentColor);
}

// Three parts: dark recess, hinge pin and an open cover.
inline void drawNacelleHatch() {
    glPushMatrix();
    glTranslatef(0.0f, kNacelleHalfHeight, -0.8f);
    furnitureBox({0.0f, 0.006f, 0.0f}, {1.28f, 0.012f, 1.48f}, kMetal);

    glPushMatrix();
    glTranslatef(kHatchPivotX, 0.0f, -0.7f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glColor3f(kMetal.r, kMetal.g, kMetal.b);
    citylab::shapes::cylinder(0.045f, 1.4f, kHubSlices);
    glPopMatrix();

    // p = (-0.6, 0, 0), the cover's left edge in its own local frame.
    glPushMatrix();
    glTranslatef(kHatchPivotX, 0.0f, 0.0f);   // T(p)
    glRotatef(kHatchAngle, 0.0f, 0.0f, 1.0f); // R
    glTranslatef(-kHatchPivotX, 0.0f, 0.0f);  // T(-p)
    furnitureBox({0.0f, 0.0f, 0.0f}, {1.2f, 0.08f, 1.4f}, kAccentColor);
    glPopMatrix();
    glPopMatrix();
}

// Thin mast with a base plate; the blinking beacon on top is drawn by the zone.
inline void drawAviationAntenna(const TurbineData& data) {
    furnitureBox({0.0f, kNacelleHalfHeight + 0.03f, kAntennaZ}, {0.3f, 0.06f, 0.3f}, kMetal);
    glPushMatrix();
    glTranslatef(0.0f, kNacelleHalfHeight, kAntennaZ);
    glColor3f(kMetal.r, kMetal.g, kMetal.b);
    citylab::shapes::cylinder(kAntennaRadius, data.antennaHeight, kHubSlices);
    glPopMatrix();
}

// The nacelle frame is translated once; children use local constants.
inline void drawNacelle(const TurbineData& data) {
    glPushMatrix();
    glTranslatef(0.0f, data.towerHeight, 0.0f);
    furnitureBox({0.0f, 0.0f, 0.0f}, {2.2f, 1.5f, 4.4f}, kTowerColor);
    furnitureBox({0.0f, -0.55f, 0.0f}, {2.24f, 0.16f, 4.44f}, kAccentColor);
    constexpr std::array<float, 3> kVentX{{-0.55f, 0.0f, 0.55f}};
    for (const float x : kVentX) {
        furnitureBox({x, 0.1f, -2.22f}, {0.16f, 0.7f, 0.06f}, kMetal);
    }

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 2.1f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glColor3f(kMetal.r, kMetal.g, kMetal.b);
    citylab::shapes::cylinder(0.42f, 0.7f, kTowerSlices);
    glPopMatrix();
    if (data.showHatch) drawNacelleHatch();
    drawAviationAntenna(data);
    glPopMatrix();
}

// Rotor -> three blade frames -> four section leaves per blade.
inline void drawRotor(const std::array<BladeSegment, 4>& segments) {
    glColor3f(kTowerColor.r, kTowerColor.g, kTowerColor.b);
    citylab::shapes::sphere(0.68f, kHubSlices, kHubStacks);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.4f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    citylab::shapes::cone(0.5f, 0.55f, kTowerSlices);
    glPopMatrix();

    glColor3f(kBladeColor.r, kBladeColor.g, kBladeColor.b);
    for (const float bladeAngle : kBladeAngles) {
        glPushMatrix();
        glRotatef(bladeAngle, 0.0f, 0.0f, 1.0f);
        glTranslatef(0.0f, kBladeRootOffset, 0.0f);
        for (const BladeSegment& segment : segments) {
            glPushMatrix();
            glTranslatef(segment.position.x, segment.position.y, segment.position.z);
            glScalef(segment.size.x, segment.size.y, segment.size.z);
            drawBladeSection();
            glPopMatrix();
        }
        glPopMatrix();
    }
}

}  // namespace turbine_detail

// Beacon centre in the turbine's own frame (top of the antenna).
inline glm::vec3 aviationBeaconLocal(const TurbineData& data) {
    return {0.0f, data.towerHeight + turbine_detail::kNacelleHalfHeight +
                      data.antennaHeight + turbine_detail::kBeaconRadius * 0.5f,
            turbine_detail::kAntennaZ};
}

// Call once from init(), after assigning the turbine's dimensions.
inline void prepareTurbine(TurbineData& data) {
    data.coneHeight = data.towerHeight * turbine_detail::kConeHeightFraction;
    data.tubeBottom = turbine_detail::kTowerStart +
                      data.coneHeight * (1.0f - turbine_detail::kUpperRadiusFraction);
    data.tubeHeight = data.towerHeight - turbine_detail::kNacelleHalfHeight - data.tubeBottom;

    // Highest blade tip above the hub: blade reach times the largest cosine of its angle.
    float bladeLength = 0.0f;
    for (const BladeSegment& segment : data.segments) bladeLength += segment.size.y;
    const float reach = turbine_detail::kBladeRootOffset + bladeLength;
    float highest = 0.0f;
    for (const float bladeAngle : turbine_detail::kBladeAngles) {
        const float radians = (data.rotorAngle + bladeAngle) * 3.14159265f / 180.0f;
        highest = std::max(highest, reach * std::cos(radians));
    }
    data.antennaHeight = highest + turbine_detail::kBeaconClearance - turbine_detail::kNacelleHalfHeight -
                         turbine_detail::kBeaconRadius * 0.5f;
}

// Edit only data.position or data.yaw to move every descendant together.
inline void drawTurbine(const TurbineData& data) {
    glPushMatrix();
    glTranslatef(data.position.x, data.position.y, data.position.z);
    glRotatef(data.yaw, 0.0f, 1.0f, 0.0f);

    turbine_detail::drawTower(data);
    turbine_detail::drawNacelle(data);

    glPushMatrix();
    glTranslatef(0.0f, data.towerHeight, turbine_detail::kRotorZ);
    glRotatef(data.rotorAngle, 0.0f, 0.0f, 1.0f);
    turbine_detail::drawRotor(data.segments);
    glPopMatrix();

    glPopMatrix();
}

}  // namespace team26
