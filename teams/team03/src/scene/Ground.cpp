#include "Ground.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

namespace team03 {

namespace {

constexpr float GroundHeight = 0.01f;
constexpr float PathHeight = 0.025f;
constexpr float AccentHeight = 0.045f;

constexpr float LibraryApronDepth = 4.0f;
constexpr float LibraryApronHalfWidth = 12.0f;

constexpr float PlazaBackOffset = 5.0f;
constexpr float PlazaFrontOffset = 9.0f;
constexpr float PlazaHalfWidth = 22.0f;

constexpr float SideEntranceMargin = 2.0f;

constexpr Color PavingColor{0.54f, 0.50f, 0.44f};

constexpr Color AccentColor{0.38f, 0.36f, 0.32f};

void drawPatch(const GroundPatch& patch, const Color& color, float height) {
    const float width = patch.maxX - patch.minX;

    const float depth = patch.maxZ - patch.minZ;

    const float centerX = (patch.minX + patch.maxX) / 2.0f;

    const float centerZ = (patch.minZ + patch.maxZ) / 2.0f;

    glPushMatrix();

    drawing::setColor(color);

    glTranslatef(centerX, height, centerZ);

    citylab::shapes::plane(width, depth);

    glPopMatrix();
}

// Draw contrasting walkways around the central landmark.
void drawPlazaAccents(const SceneLayout& layout) {
    const float x = layout.landmark.position.x;

    const float z = layout.landmark.position.z;

    const float back = z - PlazaBackOffset;

    const float front = z + PlazaFrontOffset;

    constexpr float InnerWidth = 4.0f;
    constexpr float OuterWidth = 8.0f;

    // Left walkway.
    drawPatch({x - OuterWidth, x - InnerWidth, back + 1.0f, front - 2.0f}, AccentColor, AccentHeight);

    // Right walkway.
    drawPatch({x + InnerWidth, x + OuterWidth, back + 1.0f, front - 2.0f}, AccentColor, AccentHeight);

    // Connect both walkways behind the landmark.
    drawPatch({x - OuterWidth, x + OuterWidth, back, back + 1.0f}, AccentColor, AccentHeight);

    // Connect both walkways in front of the landmark.
    drawPatch({x - OuterWidth, x + OuterWidth, front - 2.0f, front}, AccentColor, AccentHeight);
}

}  // namespace

GroundPlan createGroundPlan(const SceneLayout& layout) {
    GroundPlan ground;

    const float pathHalfWidth = layout.mainPathWidth / 2.0f;

    const float libraryFront = layout.mainLibrary.position.z + layout.mainLibrary.dimensions.z / 2.0f;

    const float sideBuildingFront = layout.readingPavilion.position.z + layout.readingPavilion.dimensions.z / 2.0f;

    const float plazaBack = layout.landmark.position.z - PlazaBackOffset;

    const float plazaFront = layout.landmark.position.z + PlazaFrontOffset;

    // Main library entrance apron.
    ground.paths.push_back(
        {-LibraryApronHalfWidth, LibraryApronHalfWidth, libraryFront, libraryFront + LibraryApronDepth});

    // Main pedestrian path.
    ground.paths.push_back({-pathHalfWidth, pathHalfWidth, libraryFront + LibraryApronDepth, plazaBack});

    // Path to the reading pavilion.
    ground.paths.push_back({layout.readingPavilion.position.x - SideEntranceMargin,

                            -pathHalfWidth,

                            sideBuildingFront, plazaBack});

    // Path to the children's library.
    ground.paths.push_back({pathHalfWidth,

                            layout.childrenLibrary.position.x + SideEntranceMargin,

                            sideBuildingFront, plazaBack});

    // Entrance plaza with a fixed architectural width.
    ground.paths.push_back({-PlazaHalfWidth, PlazaHalfWidth, plazaBack, plazaFront});

    // Connect the plaza to the city gate.
    ground.paths.push_back({-pathHalfWidth, pathHalfWidth, plazaFront, layout.halfDepth});

    return ground;
}

void drawGround(const SceneLayout& layout, const GroundPlan& ground) {
    // Draw the grass surface.
    glPushMatrix();

    drawing::setColor(colors::Grass);

    glTranslatef(0.0f, GroundHeight, 0.0f);

    citylab::shapes::plane(layout.width, layout.depth);

    glPopMatrix();

    // Draw all pedestrian surfaces.
    for (const auto& patch : ground.paths) {
        drawPatch(patch, PavingColor, PathHeight);
    }

    // Highlight the walkways around the monument.
    drawPlazaAccents(layout);
}

}  // namespace team03
