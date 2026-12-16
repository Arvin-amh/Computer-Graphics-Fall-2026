#pragma once

#include "MainLibrary.h"

#include <vector>

namespace team03 {

struct LibraryRoofModel {
    std::vector<Transform> modules;
};

LibraryRoofModel createLibraryRoof(const MainLibraryModel& library);

void drawLibraryRoof(const LibraryRoofModel& roof, const BuildingPlacement& placement);

}  // namespace team03
