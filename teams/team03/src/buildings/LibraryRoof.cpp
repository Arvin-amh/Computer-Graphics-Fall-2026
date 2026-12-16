#include "LibraryRoof.h"

#include "common/Colors.h"
#include "common/Drawing.h"
#include "objects/CustomShapes.h"

#include <citylab/CityLab.h>

namespace team03 {

namespace {

constexpr int RoofModuleCount = 5;

constexpr float RoofMargin = 0.60f;
constexpr float ModuleGap = 0.18f;

constexpr float ExistingRoofThickness = 0.30f;

}  // namespace

LibraryRoofModel createLibraryRoof(const MainLibraryModel& library) {
    LibraryRoofModel roof;

    const auto& dimensions = library.placement.dimensions;

    const float usableWidth = dimensions.x - 2.0f * RoofMargin;

    const float usableDepth = dimensions.z - 2.0f * RoofMargin;

    const float moduleSpacing = usableWidth / RoofModuleCount;

    const float moduleWidth = moduleSpacing - ModuleGap;

    const float roofBase = 2.0f * library.floorHeight + ExistingRoofThickness;

    const float roofHeight = dimensions.y - roofBase;

    const float startX = -dimensions.x / 2.0f + RoofMargin;

    for (int i = 0; i < RoofModuleCount; ++i) {
        Transform module;

        module.position = {startX + i * moduleSpacing, roofBase, 0.0f};

        module.scale = {moduleWidth, roofHeight, usableDepth};

        roof.modules.push_back(module);
    }

    return roof;
}

void drawLibraryRoof(const LibraryRoofModel& roof, const BuildingPlacement& placement) {
    glPushMatrix();

    // Building coordinate system.
    glTranslatef(placement.position.x, placement.position.y, placement.position.z);

    for (const auto& module : roof.modules) {
        glPushMatrix();

        drawing::applyTransform(module);

        customShapes::drawRoofPrism(colors::White, colors::Glass, colors::Concrete);

        glPopMatrix();
    }

    glPopMatrix();
}

}  // namespace team03
