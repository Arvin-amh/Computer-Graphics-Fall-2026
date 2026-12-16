#pragma once

#include "common/Types.h"
#include "scene/Layout.h"

#include <citylab/Context.h>
#include <array>

namespace team03 {

struct BonusGeometryModel {
    std::array<Vec3, 2> informationStands;
    std::array<Vec3, 4> recursiveTrees;
    std::array<Vec3, 2> decorativeVases;
};

BonusGeometryModel createBonusGeometry(const SceneLayout& layout);

void drawBonusGeometry(const BonusGeometryModel& model);

void registerBonusColliders(citylab::Context& ctx, const BonusGeometryModel& model);

}  // namespace team03
