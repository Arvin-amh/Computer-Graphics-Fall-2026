#pragma once

#include <citylab/Context.h>
#include "common/Types.h"

namespace team03 {

struct SceneLayout {
    float width;
    float depth;
    float halfWidth;
    float halfDepth;

    float mainPathWidth;

    BuildingPlacement mainLibrary;
    BuildingPlacement readingPavilion;
    BuildingPlacement childrenLibrary;
    BuildingPlacement landmark;
};

SceneLayout createLayout(const citylab::PlotInfo& plot);

}  // namespace team03
