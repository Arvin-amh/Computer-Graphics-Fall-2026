#pragma once

#include <array>
#include <vector>

#include "Geometry.h"

namespace team07 {

inline constexpr int kScrantonLevel = 1;

struct ScrantonVertex {
    glm::vec3 position;
    glm::vec2 texCoord;
    std::array<GLubyte, 3> color;
};

struct ScrantonOffice {
    static constexpr unsigned materialCount = 5;
    GLuint prints{};
    GLuint carpet{};
    GLuint wood{};
    GLuint tile{};
    GLuint ceiling{};
    std::vector<ScrantonVertex> vertices;
    // Solid paint, printed graphics, carpet, wood grain and ceramic tile.
    std::array<std::vector<unsigned>, materialCount> faces;
    std::vector<Block> colliders;
};

ScrantonOffice loadScrantonOffice(citylab::Context& ctx);
void drawScrantonEntrance(const ScrantonOffice& office, float frontWall);
void drawScrantonOffice(const ScrantonOffice& office);
void addScrantonColliders(citylab::Context& ctx, const ScrantonOffice& office,
                         const glm::vec3& levelOrigin);

}  // namespace team07
