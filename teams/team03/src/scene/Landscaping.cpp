#include "Landscaping.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

namespace team03 {

namespace {

constexpr float GridSpacing = 10.0f;
constexpr float EdgeMargin = 5.0f;
constexpr float GardenClearance = 2.5f;

constexpr float BedSize = 3.8f;
constexpr float BedHeight = 0.2f;
constexpr float GroundHeight = 0.01f;

constexpr Color SoilColor{0.40f, 0.30f, 0.20f};
constexpr Color LeafColor{0.22f, 0.48f, 0.18f};

bool nearBuilding(float x, float z, const BuildingPlacement& building) {
    const float halfWidth = building.dimensions.x / 2.0f + GardenClearance;

    const float halfDepth = building.dimensions.z / 2.0f + GardenClearance;

    return x >= building.position.x - halfWidth && x <= building.position.x + halfWidth &&
           z >= building.position.z - halfDepth && z <= building.position.z + halfDepth;
}

bool nearPath(float x, float z, const GroundPlan& ground) {
    for (const auto& patch : ground.paths) {
        if (x >= patch.minX - GardenClearance && x <= patch.maxX + GardenClearance &&
            z >= patch.minZ - GardenClearance && z <= patch.maxZ + GardenClearance) {
            return true;
        }
    }

    return false;
}

void drawTree() {
    // Tree trunk.
    Transform trunk;

    trunk.position = {0.0f, 0.9f, 0.0f};
    trunk.scale = {0.3f, 1.8f, 0.3f};

    drawing::drawBox(trunk, colors::DarkWood);

    // Tree canopy.
    glPushMatrix();

    drawing::setColor(LeafColor);

    glTranslatef(0.0f, 2.15f, 0.0f);
    glScalef(1.0f, 1.2f, 1.0f);

    citylab::shapes::sphere(1.05f, 8, 6);

    glPopMatrix();
}

void drawGardenBed(const GardenBed& garden) {
    // Raised planting bed.
    Transform bed;

    bed.position = {garden.position.x, GroundHeight + BedHeight / 2.0f, garden.position.z};

    bed.scale = {BedSize, BedHeight, BedSize};

    drawing::drawBox(bed, SoilColor);

    // Place the tree on the planting bed.
    glPushMatrix();

    glTranslatef(garden.position.x, GroundHeight + BedHeight, garden.position.z);

    glScalef(garden.treeScale, garden.treeScale, garden.treeScale);

    drawTree();

    glPopMatrix();
}

}  // namespace

std::vector<GardenBed> createLandscaping(const SceneLayout& layout, const GroundPlan& ground) {
    std::vector<GardenBed> gardens;

    int index = 0;

    for (float x = -layout.halfWidth + EdgeMargin; x <= layout.halfWidth - EdgeMargin; x += GridSpacing) {
        for (float z = -layout.halfDepth + EdgeMargin; z <= layout.halfDepth - EdgeMargin; z += GridSpacing) {
            if (nearBuilding(x, z, layout.mainLibrary) || nearBuilding(x, z, layout.readingPavilion) ||
                nearBuilding(x, z, layout.childrenLibrary) || nearBuilding(x, z, layout.landmark) ||
                nearPath(x, z, ground)) {
                continue;
            }

            const float scale = 0.85f + 0.15f * (index % 3);

            gardens.push_back({{x, 0.0f, z}, scale});

            ++index;
        }
    }

    return gardens;
}

void drawLandscaping(const std::vector<GardenBed>& gardens) {
    for (const auto& garden : gardens) {
        drawGardenBed(garden);
    }
}

}  // namespace team03
