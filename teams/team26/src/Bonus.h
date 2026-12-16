#pragma once

// Bonus items: shear matrix (glMultMatrixf), recursive tree, surface of revolution.
// The display-list bonus lives in MyZone.cpp (WindFarmZone::init / draw).

#include <array>
#include <cmath>
#include <vector>

#include <citylab/CityLab.h>

#include "Furniture.h"

namespace team26 {

// ---------------------------------------------------------------------------
// Bonus 2: custom matrix with glMultMatrixf (shear).
// ---------------------------------------------------------------------------

// x' = x + k * y, y' = y, z' = z. OpenGL reads the 16 floats column by column:
// m[column * 4 + row], so the shear factor k sits in column 1, row 0 -> m[4].
//
//        | 1  k  0  0 |
//   H =  | 0  1  0  0 |      array: {1,0,0,0,  k,1,0,0,  0,0,1,0,  0,0,0,1}
//        | 0  0  1  0 |
//        | 0  0  0  1 |
inline void multiplyShearX(float k) {
    const GLfloat m[16] = {1.0f, 0.0f, 0.0f, 0.0f,   // column 0
                           k,    1.0f, 0.0f, 0.0f,   // column 1  (m[4] = k)
                           0.0f, 0.0f, 1.0f, 0.0f,   // column 2
                           0.0f, 0.0f, 0.0f, 1.0f};  // column 3
    glMultMatrixf(m);
}

struct SculptureSlab {
    float bottom;      // y of the lower face, before shear
    float height;
    float halfWidth;   // x and z half size
};

// A "wind-bent" tower: six stacked slabs. The whole stack leans because ONE shear
// matrix is applied to the parent frame; the slabs are authored as straight boxes.
inline constexpr float kSculptureShear = -0.30f;  // top leans 0.3 m per metre of height
inline constexpr std::array<SculptureSlab, 6> kSculptureSlabs{{
    {0.30f, 1.10f, 0.80f}, {1.45f, 1.10f, 0.72f}, {2.60f, 1.10f, 0.64f},
    {3.75f, 1.10f, 0.56f}, {4.90f, 1.10f, 0.48f}, {6.05f, 1.10f, 0.40f}}};

inline void drawWindSculpture() {
    glColor3f(0.67f, 0.70f, 0.68f);
    citylab::shapes::cylinder(1.3f, 0.30f, 16);  // plinth, not sheared
    glPushMatrix();
    multiplyShearX(kSculptureShear);
    int index = 0;
    for (const SculptureSlab& slab : kSculptureSlabs) {
        const glm::vec3 color = (index++ % 2 == 0) ? glm::vec3(0.88f, 0.88f, 0.80f)
                                                    : glm::vec3(0.10f, 0.42f, 0.43f);
        furnitureBox({0.0f, slab.bottom + slab.height * 0.5f, 0.0f},
                     {slab.halfWidth * 2.0f, slab.height, slab.halfWidth * 2.0f}, color);
    }
    glPopMatrix();
}

// ---------------------------------------------------------------------------
// Bonus 3: recursive tree (L-system idea, three children per branch).
// ---------------------------------------------------------------------------

inline constexpr int kRecursiveTreeLevels = 4;     // level 0 = trunk, level 3 = tips
inline constexpr int kBranchChildren = 3;
inline constexpr float kBranchScale = 0.72f;       // uniform, so radius shrinks too
inline constexpr float kBranchTiltDegrees = 38.0f;
inline constexpr float kBranchTwistDegrees = 25.0f;  // extra azimuth added per level
inline constexpr float kTrunkLength = 2.0f;
inline constexpr float kTrunkRadius = 0.13f;
inline constexpr int kBranchSlices = 6;
inline constexpr int kLeafSlices = 5;

// Draws one branch in its own frame (growing along +y) and recurses for the children.
inline void drawBranch(int level) {
    const float t = static_cast<float>(level) / static_cast<float>(kRecursiveTreeLevels - 1);
    glColor3f(0.43f - 0.19f * t, 0.29f + 0.14f * t, 0.17f + 0.09f * t);  // brown -> green
    citylab::shapes::cylinder(kTrunkRadius, kTrunkLength, kBranchSlices);
    if (level == kRecursiveTreeLevels - 1) {
        glPushMatrix();
        glTranslatef(0.0f, kTrunkLength * 0.9f, 0.0f);
        glColor3f(0.30f, 0.52f, 0.28f);
        citylab::shapes::cone(1.5f, 2.6f, kLeafSlices);
        glPopMatrix();
        return;
    }
    for (int i = 0; i < kBranchChildren; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, kTrunkLength * 0.92f, 0.0f);                     // up to the fork
        glRotatef(360.0f * static_cast<float>(i) / kBranchChildren +
                      kBranchTwistDegrees * static_cast<float>(level),
                  0.0f, 1.0f, 0.0f);                                         // spread around
        glRotatef(kBranchTiltDegrees, 0.0f, 0.0f, 1.0f);                     // lean outwards
        glScalef(kBranchScale, kBranchScale, kBranchScale);                  // smaller child
        drawBranch(level + 1);
        glPopMatrix();
    }
}

inline void drawRecursiveTree() { drawBranch(0); }

// ---------------------------------------------------------------------------
// Bonus 4: surface of revolution about the y axis.
// ---------------------------------------------------------------------------

struct ProfilePoint {
    float r;  // distance from the axis
    float y;  // height
};

struct RevolvedSurface {
    int slices = 0;
    int rings = 0;
    std::vector<glm::vec3> positions;  // rings * slices, ring-major
    std::vector<glm::vec3> normals;
};

// Ry(theta), written out by hand (column-major glm constructor: columns are listed).
//   | cos  0  sin |
//   |  0   1   0  |
//   |-sin  0  cos |
inline glm::mat3 rotationY(float theta) {
    const float c = std::cos(theta);
    const float s = std::sin(theta);
    return glm::mat3(c, 0.0f, -s,   // column 0
                     0.0f, 1.0f, 0.0f,
                     s, 0.0f, c);
}

// The profile is listed from the bottom up, outside on its right-hand side.
// Init only: every vertex is Ry(2*pi*i/slices) * (r, y, 0).
inline RevolvedSurface buildRevolvedSurface(const std::vector<ProfilePoint>& profile, int slices) {
    RevolvedSurface surface;
    surface.slices = slices;
    surface.rings = static_cast<int>(profile.size());
    const float kTwoPi = 6.28318530718f;
    for (int j = 0; j < surface.rings; ++j) {
        const ProfilePoint& before = profile[j > 0 ? j - 1 : j];
        const ProfilePoint& after = profile[j + 1 < surface.rings ? j + 1 : j];
        glm::vec2 tangent(after.r - before.r, after.y - before.y);
        tangent = glm::normalize(tangent);
        const glm::vec3 profileNormal(tangent.y, -tangent.x, 0.0f);  // outward, in the r-y plane
        for (int i = 0; i < slices; ++i) {
            const glm::mat3 ry = rotationY(kTwoPi * static_cast<float>(i) / static_cast<float>(slices));
            surface.positions.push_back(ry * glm::vec3(profile[j].r, profile[j].y, 0.0f));
            surface.normals.push_back(ry * profileNormal);
        }
    }
    return surface;
}

inline void drawRevolvedSurface(const RevolvedSurface& surface) {
    for (int j = 0; j + 1 < surface.rings; ++j) {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= surface.slices; ++i) {
            const int column = i % surface.slices;  // last pair closes the seam
            const std::size_t upper = static_cast<std::size_t>((j + 1) * surface.slices + column);
            const std::size_t lower = static_cast<std::size_t>(j * surface.slices + column);
            glNormal3f(surface.normals[upper].x, surface.normals[upper].y, surface.normals[upper].z);
            glVertex3f(surface.positions[upper].x, surface.positions[upper].y, surface.positions[upper].z);
            glNormal3f(surface.normals[lower].x, surface.normals[lower].y, surface.normals[lower].z);
            glVertex3f(surface.positions[lower].x, surface.positions[lower].y, surface.positions[lower].z);
        }
        glEnd();
    }
}

inline constexpr float kTankRadius = 1.9f;
inline constexpr float kTankLegHeight = 0.4f;
inline constexpr float kTankWallTop = 3.2f;
inline constexpr float kTankDomeHeight = 1.5f;
inline constexpr float kTankHeight = kTankWallTop + kTankDomeHeight;
inline constexpr int kTankSlices = 24;
inline constexpr int kTankDomeSteps = 6;

// Flat bottom, rounded lower edge, straight wall and an elliptical dome.
inline std::vector<ProfilePoint> energyTankProfile() {
    std::vector<ProfilePoint> profile{
        {0.0f, kTankLegHeight}, {kTankRadius - 0.25f, kTankLegHeight},
        {kTankRadius - 0.05f, kTankLegHeight + 0.12f}, {kTankRadius, kTankLegHeight + 0.35f},
        {kTankRadius, kTankWallTop}};
    for (int step = 1; step <= kTankDomeSteps; ++step) {
        const float phi = 1.5707963f * static_cast<float>(step) / kTankDomeSteps;
        profile.push_back({kTankRadius * std::cos(phi), kTankWallTop + kTankDomeHeight * std::sin(phi)});
    }
    return profile;
}

// Storage tank for the wind farm's surplus energy; origin on the ground at its axis.
inline void drawEnergyTank(const RevolvedSurface& surface) {
    glColor3f(0.84f, 0.90f, 0.88f);
    drawRevolvedSurface(surface);
    for (float x : {-1.1f, 1.1f}) {
        for (float z : {-1.1f, 1.1f}) {
            furnitureBox({x, kTankLegHeight * 0.5f, z}, {0.22f, kTankLegHeight + 0.05f, 0.22f}, kMetal);
        }
    }
    for (float y : {1.4f, 2.7f}) {
        glPushMatrix();
        glTranslatef(0.0f, y, 0.0f);
        glColor3f(0.10f, 0.42f, 0.43f);
        citylab::shapes::cylinder(kTankRadius + 0.04f, 0.14f, 20);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, kTankRadius - 0.1f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  // pipe along +z, towards the street
    glColor3f(kMetal.r, kMetal.g, kMetal.b);
    citylab::shapes::cylinder(0.12f, 0.9f, 10);
    glPopMatrix();
    furnitureBox({0.0f, 1.0f, kTankRadius + 0.9f}, {0.4f, 0.4f, 0.3f}, kCream);
}

}  // namespace team26
