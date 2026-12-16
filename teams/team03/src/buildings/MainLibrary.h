#pragma once

#include "common/Types.h"
#include "objects/Furniture.h"

#include <citylab/Context.h>
#include <array>
#include <vector>

namespace team03 {

struct LibraryPart {
    Transform transform;
    Color color;
};

struct MainLibraryModel {
    BuildingPlacement placement;

    float floorHeight;

    std::array<std::vector<LibraryPart>, 2> floors;

    std::vector<LibraryPart> roof;

    std::array<std::vector<FurnitureInstance>, 2> furniture;
};

MainLibraryModel createMainLibrary(const BuildingPlacement& placement);

void drawMainLibrary(const MainLibraryModel& library);

void registerMainLibraryColliders(citylab::Context& ctx, const MainLibraryModel& library);

}  // namespace team03
