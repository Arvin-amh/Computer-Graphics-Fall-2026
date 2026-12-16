#pragma once

#include "Ground.h"
#include "Layout.h"

#include <vector>

namespace team03 {

struct GardenBed {
    Vec3 position;
    float treeScale;
};

std::vector<GardenBed> createLandscaping(const SceneLayout& layout, const GroundPlan& ground);

void drawLandscaping(const std::vector<GardenBed>& gardens);

}  // namespace team03
