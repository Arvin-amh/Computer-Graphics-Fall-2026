#pragma once

#include <array>
#include <citylab/CityLab.h>

namespace team26 {
namespace custom_detail {

struct Vertex {
    float x;
    float y;
    float z;
};

inline constexpr float kSectionLength = 1.0f;
inline constexpr float kRootHalfWidth = 0.5f;
inline constexpr float kTipHalfWidth = 0.36f;
inline constexpr float kRootHalfThickness = 0.12f;
inline constexpr float kTipHalfThickness = 0.08f;
inline constexpr float kBevelWidthFraction = 0.8f;
inline constexpr float kBevelThicknessFraction = 0.5f;

// Each octagonal ring is counter-clockwise in the x-z coordinate plane.
inline constexpr std::array<Vertex, 16> kBladeVertices{{
    {kRootHalfWidth, 0.0f, kRootHalfThickness * kBevelThicknessFraction},
    {kRootHalfWidth * kBevelWidthFraction, 0.0f, kRootHalfThickness},
    {-kRootHalfWidth * kBevelWidthFraction, 0.0f, kRootHalfThickness},
    {-kRootHalfWidth, 0.0f, kRootHalfThickness * kBevelThicknessFraction},
    {-kRootHalfWidth, 0.0f, -kRootHalfThickness * kBevelThicknessFraction},
    {-kRootHalfWidth * kBevelWidthFraction, 0.0f, -kRootHalfThickness},
    {kRootHalfWidth * kBevelWidthFraction, 0.0f, -kRootHalfThickness},
    {kRootHalfWidth, 0.0f, -kRootHalfThickness * kBevelThicknessFraction},
    {kTipHalfWidth, kSectionLength, kTipHalfThickness * kBevelThicknessFraction},
    {kTipHalfWidth * kBevelWidthFraction, kSectionLength, kTipHalfThickness},
    {-kTipHalfWidth * kBevelWidthFraction, kSectionLength, kTipHalfThickness},
    {-kTipHalfWidth, kSectionLength, kTipHalfThickness * kBevelThicknessFraction},
    {-kTipHalfWidth, kSectionLength, -kTipHalfThickness * kBevelThicknessFraction},
    {-kTipHalfWidth * kBevelWidthFraction, kSectionLength, -kTipHalfThickness},
    {kTipHalfWidth * kBevelWidthFraction, kSectionLength, -kTipHalfThickness},
    {kTipHalfWidth, kSectionLength, -kTipHalfThickness * kBevelThicknessFraction},
}};

// Eight side patches, split to avoid non-planar quads; both ends are capped.
inline constexpr std::array<std::array<int, 3>, 28> kBladeFaces{{
    {{0, 8, 9}}, {{0, 9, 1}},
    {{1, 9, 10}}, {{1, 10, 2}},
    {{2, 10, 11}}, {{2, 11, 3}},
    {{3, 11, 12}}, {{3, 12, 4}},
    {{4, 12, 13}}, {{4, 13, 5}},
    {{5, 13, 14}}, {{5, 14, 6}},
    {{6, 14, 15}}, {{6, 15, 7}},
    {{7, 15, 8}}, {{7, 8, 0}},
    {{0, 1, 2}}, {{0, 2, 3}}, {{0, 3, 4}},
    {{0, 4, 5}}, {{0, 5, 6}}, {{0, 6, 7}},
    {{8, 10, 9}}, {{8, 11, 10}}, {{8, 12, 11}},
    {{8, 13, 12}}, {{8, 14, 13}}, {{8, 15, 14}},
}};

inline constexpr float kRoofHalfFootprint = 0.5f;
inline constexpr float kRoofFrontHeight = 0.25f;
inline constexpr float kRoofBackHeight = 0.75f;

inline constexpr std::array<Vertex, 8> kRoofVertices{{
    {-kRoofHalfFootprint, 0.0f, -kRoofHalfFootprint},
    {kRoofHalfFootprint, 0.0f, -kRoofHalfFootprint},
    {kRoofHalfFootprint, 0.0f, kRoofHalfFootprint},
    {-kRoofHalfFootprint, 0.0f, kRoofHalfFootprint},
    {-kRoofHalfFootprint, kRoofBackHeight, -kRoofHalfFootprint},
    {kRoofHalfFootprint, kRoofBackHeight, -kRoofHalfFootprint},
    {kRoofHalfFootprint, kRoofFrontHeight, kRoofHalfFootprint},
    {-kRoofHalfFootprint, kRoofFrontHeight, kRoofHalfFootprint},
}};

inline constexpr std::array<std::array<int, 4>, 6> kRoofFaces{{
    {{0, 1, 2, 3}},  // Bottom.
    {{4, 7, 6, 5}},  // Sloped top.
    {{0, 4, 5, 1}},  // Back.
    {{3, 2, 6, 7}},  // Front.
    {{0, 3, 7, 4}},  // Left.
    {{1, 5, 6, 2}},  // Right.
}};

inline void emitVertex(const Vertex& vertex) {
    glVertex3f(vertex.x, vertex.y, vertex.z);
}

}  // namespace custom_detail

// Closed tapered blade section: 28 triangles, 84 emitted vertices, y in [0, 1].
inline void drawBladeSection() {
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLES);
    for (const auto& face : custom_detail::kBladeFaces) {
        for (const int index : face) {
            custom_detail::emitVertex(custom_detail::kBladeVertices[index]);
        }
    }
    glEnd();
}

// Closed single-slope roof: six quad faces, 24 emitted vertices, base at y = 0.
inline void drawShedRoof() {
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (const auto& face : custom_detail::kRoofFaces) {
        for (const int index : face) {
            custom_detail::emitVertex(custom_detail::kRoofVertices[index]);
        }
    }
    glEnd();
}

}  // namespace team26
