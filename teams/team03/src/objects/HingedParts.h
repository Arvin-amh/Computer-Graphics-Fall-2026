#pragma once

#include "common/Types.h"

#include <citylab/Context.h>

namespace team03 {

enum class HingeAxis { X, Y };

struct HingedPart {
    Vec3 position;
    Vec3 dimensions;
    Vec3 pivot;

    HingeAxis axis;

    float angle;

    Color color;

    bool isDoor;
};

HingedPart createMainDoor(const BuildingPlacement& placement);

HingedPart createChildrenWindow(const BuildingPlacement& placement);

void drawHingedPart(const BuildingPlacement& placement, const HingedPart& part);

void registerHingedCollider(citylab::Context& ctx, const BuildingPlacement& placement, const HingedPart& part);

}  // namespace team03
