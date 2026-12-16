#pragma once

#include <array>
#include <cmath>

#include "CustomGeometry.h"
#include "Furniture.h"

namespace team26 {
inline constexpr bool kShowVertexMarker = false;
inline constexpr bool kSwapSolarOrder = false;
inline constexpr float kSolarAngle = 30.0f;
inline constexpr float kSolarRootHeight = 1.4f;
inline constexpr glm::vec3 kSolarHinge{0.0f, 0.0f, 2.0f};
inline constexpr glm::vec3 kSolarSize{2.0f, 0.1f, 4.0f};
// Independent hand calculation, before the station's root transform.
inline constexpr glm::vec3 kHandCalculatedVertex{1.0f, 2.064951906f, -1.426601615f};

struct SolarSupport {
    glm::vec3 center;
    glm::vec3 size;
};
using SolarSupports = std::array<SolarSupport, 4>;

// Init only: the legs meet the tilted panel's front and back lower edges.
inline SolarSupports prepareSolarSupports() {
    const float angle = glm::radians(kSolarAngle);
    const float backY = kSolarSize.z * std::sin(angle);
    const float backZ = kSolarHinge.z - kSolarSize.z * std::cos(angle);
    SolarSupports supports{};
    std::size_t i = 0;
    for (float x : {-0.82f, 0.82f}) {
        supports[i++] = {{x, -kSolarRootHeight * 0.5f, kSolarHinge.z},
                         {0.1f, kSolarRootHeight, 0.1f}};
        supports[i++] = {{x, (backY - kSolarRootHeight) * 0.5f, backZ},
                         {0.1f, backY + kSolarRootHeight, 0.1f}};
    }
    return supports;
}

inline void applySolarPivot() {
    if constexpr (kSwapSolarOrder) {
        // Experiment: swap the first two calls, so the hinge moves.
        glRotatef(kSolarAngle, 1.0f, 0.0f, 0.0f);                       // R
        glTranslatef(kSolarHinge.x, kSolarHinge.y, kSolarHinge.z);    // T(p)
    } else {
        // p is in the physical panel frame, in metres, before rotation.
        glTranslatef(kSolarHinge.x, kSolarHinge.y, kSolarHinge.z);    // T(p)
        glRotatef(kSolarAngle, 1.0f, 0.0f, 0.0f);                       // R
    }
    glTranslatef(-kSolarHinge.x, -kSolarHinge.y, -kSolarHinge.z);      // T(-p)
}

inline void drawSolarSurface() {
    glPushMatrix();
    glScalef(kSolarSize.x, kSolarSize.y, kSolarSize.z);
    glColor3f(0.09f, 0.23f, 0.38f);
    drawShedRoof();
    glPopMatrix();

    constexpr float kGridSlopeDegrees = 0.716160f;
    constexpr std::array<float, 5> kGridXs{{-0.9f, -0.45f, 0.0f, 0.45f, 0.9f}};
    constexpr std::array<float, 5> kGridZs{{-1.8f, -0.9f, 0.0f, 0.9f, 1.8f}};
    constexpr std::array<float, 5> kGridYs{{0.0875f, 0.07625f, 0.065f, 0.05375f, 0.0425f}};
    for (float x : kGridXs) {
        glPushMatrix();
        glTranslatef(x, 0.065f, 0.0f);
        glRotatef(kGridSlopeDegrees, 1.0f, 0.0f, 0.0f);
        furnitureBox({0.0f, 0.0f, 0.0f}, {0.018f, 0.015f, 3.95f}, kCream);
        glPopMatrix();
    }
    for (std::size_t i = 0; i < kGridZs.size(); ++i) {
        furnitureBox({0.0f, kGridYs[i], kGridZs[i]}, {1.92f, 0.015f, 0.018f}, kCream);
    }
}

inline void drawSolarStation(const SolarSupports& supports) {
    for (const auto& support : supports) furnitureBox(support.center, support.size, kMetal);
    glPushMatrix();
    glTranslatef(-1.1f, 0.0f, kSolarHinge.z);
    glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);
    glColor3f(kMetal.r, kMetal.g, kMetal.b);
    citylab::shapes::cylinder(0.065f, 2.2f, 12);
    glPopMatrix();
    glPushMatrix();
    applySolarPivot();
    drawSolarSurface();
    glPopMatrix();
}

inline void drawVertexMarker(const glm::vec3& point) {
    if constexpr (kShowVertexMarker) {
        glPushMatrix();
        glTranslatef(point.x, point.y, point.z);
        glColor3f(0.95f, 0.05f, 0.65f);
        citylab::shapes::sphere(0.085f, 12, 8);
        glPopMatrix();
    }
}
}  // namespace team26
