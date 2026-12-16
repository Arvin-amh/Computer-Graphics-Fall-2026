#pragma once

#include "Geometry.h"
#include "ScrantonOffice.h"

namespace team07 {

struct Finishes {
    GLuint signs{}, moon{}, district{}, wallpaper{}, panels{}, lights{}, concrete{};
    GLuint carpet{}, wood{}, ceiling{}, marble{}, code{};
    void init(citylab::Context& ctx, const ScrantonOffice& office);
};

inline constexpr float kPodium = 2.94f;
inline constexpr float kPlazaFront = 36.0f;
inline constexpr bool themed(int level) {
    return level >= 2 && level <= 6;
}

void drawLevel(const Finishes& f, int level, double time, const glm::vec3& eye);
void addLevelColliders(citylab::Context& ctx, int level, const glm::vec3& origin);
void drawSign(GLuint atlas, int index, glm::vec3 center, float width, float angle = 0.0f);
void drawPodium(const citylab::Context& ctx, const Finishes& f);
void addPodiumColliders(citylab::Context& ctx);

}  // namespace team07
