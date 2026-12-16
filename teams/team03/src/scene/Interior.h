#pragma once

#include "objects/Furniture.h"

#include <vector>

namespace team03 {

std::vector<FurnitureInstance> createMainLibraryInterior(int floor);

std::vector<FurnitureInstance> createReadingInterior();

std::vector<FurnitureInstance> createChildrenInterior();

}  // namespace team03
