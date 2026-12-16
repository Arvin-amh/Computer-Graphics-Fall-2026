#pragma once

#include "common/Types.h"

#include <citylab/Context.h>
#include <vector>

namespace team03 {

enum class FurnitureKind {
    StudyTable,
    RoundKidsTable,
    Chair,
    Stool,
    ReadingBench,
    ReceptionDesk,
    Rug,
    Cushion,
    ToyBox,
    TallBookshelf,
    LowBookshelf
};

struct FurnitureInstance {
    FurnitureKind kind;
    Transform transform;
    float rotationY = 0.0f;
    Color primaryColor;
    Color secondaryColor;
    bool collidable = true;
};

void drawFurniture(const std::vector<FurnitureInstance>& items);

void registerFurnitureColliders(citylab::Context& ctx, const std::vector<FurnitureInstance>& items, const Vec3& origin);

}  // namespace team03
