#pragma once

#include <vector>
#include "Layout.h"

namespace team03 {

struct GroundPatch {
    float minX;
    float maxX;
    float minZ;
    float maxZ;
};

struct GroundPlan {
    std::vector<GroundPatch> paths;
};

GroundPlan createGroundPlan(const SceneLayout& layout);

void drawGround(const SceneLayout& layout, const GroundPlan& ground);

}  // namespace team03
