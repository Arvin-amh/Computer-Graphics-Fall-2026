#pragma once

#include <array>
#include <glm/glm.hpp>

namespace team01 {

struct Constellation {
    std::array<glm::vec2, 8> stars;
    int count;
    std::array<glm::ivec2, 8> links;
    int linkCount;
};

// Schematic silhouettes of Orion, Cassiopeia, the Big Dipper and Cygnus.
inline constexpr std::array<Constellation, 4> constellations{{
    {{{{-0.83f, 0.77f}, {0.68f, 0.84f}, {-0.33f, 0.04f}, {0.0f, -0.02f},
       {0.34f, -0.08f}, {-0.69f, -0.88f}, {0.79f, -0.78f}}}, 7,
     {{{0, 2}, {2, 3}, {3, 4}, {1, 4}, {2, 5}, {4, 6}, {0, 1}}}, 7},
    {{{{-0.95f, 0.46f}, {-0.51f, -0.39f}, {-0.10f, 0.34f}, {0.37f, -0.26f},
       {0.92f, 0.63f}}}, 5, {{{0, 1}, {1, 2}, {2, 3}, {3, 4}}}, 4},
    {{{{-0.96f, 0.58f}, {-0.63f, 0.39f}, {-0.25f, 0.40f}, {0.15f, 0.25f},
       {0.38f, -0.46f}, {0.92f, -0.48f}, {0.84f, 0.19f}}}, 7,
     {{{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, {6, 3}}}, 7},
    {{{{-0.14f, 0.92f}, {0.0f, 0.18f}, {0.23f, -0.89f}, {-0.45f, 0.34f},
       {-0.94f, 0.47f}, {0.54f, 0.03f}, {0.93f, -0.12f}}}, 7,
     {{{0, 1}, {1, 2}, {1, 3}, {3, 4}, {1, 5}, {5, 6}}}, 6},
}};

}  // namespace team01
