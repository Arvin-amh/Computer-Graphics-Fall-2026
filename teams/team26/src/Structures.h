#pragma once

#include <array>
#include <citylab/CityLab.h>

#include "CustomGeometry.h"

namespace team26 {

inline const glm::vec3 kStructureIvory{0.88f, 0.88f, 0.80f};
inline const glm::vec3 kStructureTeal{0.10f, 0.42f, 0.43f};
inline const glm::vec3 kStructureNavy{0.12f, 0.20f, 0.27f};
inline const glm::vec3 kStructureGlass{0.28f, 0.61f, 0.70f};
inline const glm::vec3 kStructureConcrete{0.67f, 0.70f, 0.68f};
inline const glm::vec3 kStructureMetal{0.46f, 0.53f, 0.56f};
inline constexpr float kStructurePadHeight = 0.18f;
inline constexpr int kStructureCylinderSides = 8;

// Non-uniform scale belongs to this leaf, never to a building parent.
inline void structureBox(const glm::vec3& position, const glm::vec3& size,
                         const glm::vec3& color) {
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);
    glScalef(size.x, size.y, size.z);
    glColor3f(color.r, color.g, color.b);
    citylab::shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

inline void structureCylinder(const glm::vec3& base, float radius, float height,
                              const glm::vec3& color) {
    glPushMatrix();
    glTranslatef(base.x, base.y, base.z);
    glColor3f(color.r, color.g, color.b);
    citylab::shapes::cylinder(radius, height, kStructureCylinderSides);
    glPopMatrix();
}

// Three components; front is +z and the origin is the window centre.
inline void structureWindow(float width, float height) {
    constexpr float kFrameBorder = 0.12f;
    structureBox({0.0f, 0.0f, 0.0f}, {width, height, 0.12f}, kStructureNavy);
    structureBox({0.0f, 0.0f, 0.085f},
                 {width - 2.0f * kFrameBorder, height - 2.0f * kFrameBorder, 0.05f},
                 kStructureGlass);
    structureBox({0.0f, 0.0f, 0.13f}, {0.06f, height - kFrameBorder, 0.04f},
                 kStructureIvory);
}

inline void structurePlacedWindow(const glm::vec3& position, float yaw,
                                  float width, float height) {
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    structureWindow(width, height);
    glPopMatrix();
}

// Three components, with a 2.2 m glass door and a visible handle.
inline void structureDoor(float frontZ) {
    constexpr float kDoorHeight = 2.2f;
    constexpr float kDoorCentreY = kStructurePadHeight + kDoorHeight * 0.5f;
    structureBox({0.0f, kDoorCentreY, frontZ}, {1.7f, 2.3f, 0.12f}, kStructureNavy);
    structureBox({0.0f, kDoorCentreY, frontZ + 0.085f},
                 {1.45f, kDoorHeight, 0.05f}, kStructureGlass);
    structureBox({0.49f, kDoorCentreY, frontZ + 0.15f},
                 {0.05f, 0.38f, 0.08f}, kStructureIvory);
}

inline void structureRoof(const glm::vec3& base, const glm::vec3& size) {
    glPushMatrix();
    glTranslatef(base.x, base.y, base.z);
    glScalef(size.x, size.y, size.z);
    glColor3f(kStructureNavy.r, kStructureNavy.g, kStructureNavy.b);
    drawShedRoof();
    glPopMatrix();
}

// 62 components, two storeys. Bounds: x +/-7, z +/-6, y 0..7.4 m.
inline void drawControlBuilding() {
    constexpr float kStoreyHeight = 3.5f;
    constexpr float kFrontZ = 3.7f;
    constexpr std::array<float, 2> kFloorBases{{0.18f, 3.68f}};
    constexpr std::array<float, 4> kWindowXs{{-4.85f, -2.95f, 2.95f, 4.85f}};
    constexpr std::array<float, 2> kSideWindowZs{{-2.6f, 0.7f}};

    structureBox({0.0f, 0.09f, 0.0f}, {14.0f, kStructurePadHeight, 12.0f},
                 kStructureConcrete);
    for (float floorBase : kFloorBases) {
        glPushMatrix();
        glTranslatef(0.0f, floorBase, 0.0f);
        structureBox({0.0f, kStoreyHeight * 0.5f, -0.6f},
                     {12.4f, kStoreyHeight, 8.6f}, kStructureIvory);
        structureBox({0.0f, kStoreyHeight - 0.18f, kFrontZ + 0.055f},
                     {12.4f, 0.22f, 0.11f}, kStructureTeal);
        for (float x : kWindowXs) {
            structurePlacedWindow({x, 1.75f, kFrontZ + 0.06f}, 0.0f, 1.6f, 1.5f);
        }
        for (float z : kSideWindowZs) {
            structurePlacedWindow({-6.26f, 1.75f, z}, -90.0f, 1.7f, 1.5f);
            structurePlacedWindow({6.26f, 1.75f, z}, 90.0f, 1.7f, 1.5f);
        }
        glPopMatrix();
    }
    structureBox({0.0f, 7.29f, -0.6f}, {13.0f, 0.22f, 9.2f}, kStructureNavy);
    for (float x : {-6.05f, 6.05f}) {
        structureBox({x, 3.68f, kFrontZ + 0.15f}, {0.22f, 7.0f, 0.30f},
                     kStructureTeal);
    }
    structureDoor(kFrontZ + 0.06f);
    structureBox({0.0f, 2.65f, 4.7f}, {4.2f, 0.20f, 2.2f}, kStructureTeal);
    for (float x : {-1.75f, 1.75f}) {
        structureBox({x, 1.365f, 5.3f}, {0.16f, 2.37f, 0.16f}, kStructureNavy);
    }
}

// Ten components per door: casing, shutter, six ribs, and two guide rails.
inline void structureGarageDoor() {
    constexpr std::array<float, 6> kRibYs{{0.6f, 1.15f, 1.7f, 2.25f, 2.8f, 3.35f}};
    structureBox({0.0f, 2.03f, 0.0f}, {5.9f, 3.7f, 0.14f}, kStructureNavy);
    structureBox({0.0f, 1.95f, 0.10f}, {5.5f, 3.3f, 0.06f}, kStructureMetal);
    for (float y : kRibYs) {
        structureBox({0.0f, y, 0.17f}, {5.5f, 0.055f, 0.08f}, kStructureConcrete);
    }
    for (float x : {-2.82f, 2.82f}) {
        structureBox({x, 2.03f, 0.12f}, {0.09f, 3.7f, 0.10f}, kStructureTeal);
    }
}

// 31 components. Bounds: x +/-8, z +/-6, y 0..5.38 m.
inline void drawMaintenanceGarage() {
    constexpr float kFrontZ = 4.0f;
    structureBox({0.0f, 0.09f, 0.0f}, {16.0f, kStructurePadHeight, 12.0f},
                 kStructureConcrete);
    structureBox({0.0f, 2.33f, -0.5f}, {14.0f, 4.3f, 9.0f}, kStructureIvory);
    structureRoof({0.0f, 4.48f, -0.5f}, {14.6f, 1.2f, 9.8f});
    for (float x : {-3.6f, 3.6f}) {
        glPushMatrix();
        glTranslatef(x, 0.0f, kFrontZ + 0.07f);
        structureGarageDoor();
        glPopMatrix();
        structureBox({x, 4.05f, kFrontZ + 0.09f}, {0.7f, 0.14f, 0.18f},
                     {0.97f, 0.85f, 0.50f});
    }
    structurePlacedWindow({-7.06f, 2.5f, -1.0f}, -90.0f, 2.0f, 1.3f);
    structurePlacedWindow({7.06f, 2.5f, -1.0f}, 90.0f, 2.0f, 1.3f);
}

// 29 components. Bounds: x +/-7, z +/-5, y 0..4.1675 m.
inline void drawVisitorCenter() {
    constexpr float kFrontZ = 2.8f;
    constexpr std::array<float, 4> kWindowXs{{-4.2f, -2.1f, 2.1f, 4.2f}};
    structureBox({0.0f, 0.09f, 0.0f}, {14.0f, kStructurePadHeight, 10.0f},
                 kStructureConcrete);
    structureBox({0.0f, 1.63f, -0.7f}, {12.0f, 2.9f, 7.0f}, kStructureIvory);
    structureRoof({0.0f, 3.08f, -0.7f}, {12.6f, 1.45f, 7.6f});
    for (float x : kWindowXs) {
        structurePlacedWindow({x, 1.6f, kFrontZ + 0.06f}, 0.0f, 1.6f, 1.8f);
    }
    structurePlacedWindow({-6.06f, 1.6f, -0.7f}, -90.0f, 2.0f, 1.8f);
    structurePlacedWindow({6.06f, 1.6f, -0.7f}, 90.0f, 2.0f, 1.8f);
    structureDoor(kFrontZ + 0.06f);
    structureBox({0.0f, 2.7f, 3.8f}, {4.8f, 0.2f, 2.0f}, kStructureTeal);
    for (float x : {-2.1f, 2.1f}) {
        structureBox({x, 1.39f, 4.5f}, {0.14f, 2.42f, 0.14f}, kStructureNavy);
    }
    for (float x : {-5.7f, 5.7f}) {
        structureBox({x, 1.6f, kFrontZ + 0.11f}, {0.14f, 2.84f, 0.16f},
                     kStructureTeal);
    }
}

// 24 components. The origin is the transformer centre on its concrete pad.
inline void structureTransformer() {
    constexpr std::array<float, 6> kFinXs{{-1.05f, -0.63f, -0.21f, 0.21f, 0.63f, 1.05f}};
    constexpr std::array<float, 3> kTerminalXs{{-0.8f, 0.0f, 0.8f}};
    structureBox({0.0f, 0.35f, 0.0f}, {3.2f, 0.30f, 3.8f}, kStructureNavy);
    structureBox({0.0f, 1.45f, 0.0f}, {2.8f, 2.5f, 3.4f}, kStructureTeal);
    structureBox({0.0f, 2.75f, 0.0f}, {3.1f, 0.10f, 3.65f}, kStructureMetal);
    for (float x : kFinXs) {
        for (float z : {-1.86f, 1.86f}) {
            structureBox({x, 1.45f, z}, {0.10f, 1.8f, 0.32f}, kStructureMetal);
        }
    }
    for (float x : kTerminalXs) {
        structureCylinder({x, 2.8f, 0.0f}, 0.14f, 0.5f, kStructureNavy);
        structureCylinder({x, 2.91f, 0.0f}, 0.22f, 0.24f, kStructureIvory);
        structureCylinder({x, 3.3f, 0.0f}, 0.10f, 0.16f, kStructureMetal);
    }
}

// 76 components. Bounds: x +/-7, z +/-6, y 0..5.3 m.
inline void drawSubstation() {
    constexpr std::array<float, 6> kTerminalXs{{-4.0f, -2.4f, -0.8f, 0.8f, 2.4f, 4.0f}};
    constexpr std::array<glm::vec2, 6> kRailPosts{{
        {-6.2f, -5.5f}, {0.0f, -5.5f}, {6.2f, -5.5f},
        {-6.2f, 0.0f}, {-6.2f, 5.0f}, {6.2f, 5.0f}
    }};
    structureBox({0.0f, 0.10f, 0.0f}, {14.0f, 0.20f, 12.0f}, kStructureConcrete);
    for (float x : {-3.0f, 3.0f}) {
        glPushMatrix();
        glTranslatef(x, 0.0f, -0.8f);
        structureTransformer();
        glPopMatrix();
    }
    for (float x : {-5.6f, 5.6f}) {
        structureBox({x, 2.4f, -3.6f}, {0.28f, 4.4f, 0.28f}, kStructureNavy);
    }
    structureBox({0.0f, 4.7f, -3.6f}, {11.6f, 0.20f, 0.28f}, kStructureNavy);
    for (float x : kTerminalXs) {
        structureCylinder({x, 4.8f, -3.6f}, 0.12f, 0.5f, kStructureMetal);
        structureCylinder({x, 4.9f, -3.6f}, 0.24f, 0.25f, kStructureIvory);
    }
    structureBox({0.0f, 0.9f, 3.7f}, {2.0f, 1.4f, 1.0f}, kStructureIvory);
    structureBox({0.0f, 0.9f, 4.22f}, {1.75f, 1.15f, 0.04f}, kStructureNavy);
    structureBox({0.6f, 0.9f, 4.27f}, {0.07f, 0.25f, 0.06f},
                 {0.87f, 0.40f, 0.17f});
    structureBox({0.0f, 1.0f, -5.5f}, {12.4f, 0.08f, 0.08f}, kStructureMetal);
    for (float x : {-6.2f, 6.2f}) {
        structureBox({x, 1.0f, -0.25f}, {0.08f, 0.08f, 10.5f}, kStructureMetal);
    }
    for (const auto& post : kRailPosts) {
        structureBox({post.x, 0.7f, post.y}, {0.10f, 1.0f, 0.10f}, kStructureMetal);
    }
}

}  // namespace team26
