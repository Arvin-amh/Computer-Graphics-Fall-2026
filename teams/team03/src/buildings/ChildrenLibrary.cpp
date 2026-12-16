#include "ChildrenLibrary.h"

#include "common/Colors.h"
#include "objects/HingedParts.h"
#include "scene/Interior.h"

namespace team03 {

namespace {

constexpr float FloorThickness = 0.12f;
constexpr float WallThickness = 0.30f;
constexpr float RoofThickness = 0.40f;

constexpr float DoorWidth = 4.0f;
constexpr float DoorHeight = 2.85f;

constexpr float WindowBottom = 1.00f;
constexpr float WindowTop = 3.85f;

constexpr float FrameWidth = 0.25f;
constexpr float MullionWidth = 0.12f;
constexpr float OpeningClearance = 0.01f;

constexpr int WindowsPerSide = 2;

constexpr Color Yellow{0.90f, 0.68f, 0.33f};
constexpr Color Blue{0.44f, 0.66f, 0.73f};
constexpr Color Coral{0.84f, 0.51f, 0.42f};
constexpr Color Green{0.57f, 0.68f, 0.46f};

constexpr Color RoofColor{0.42f, 0.60f, 0.57f};
constexpr Color FloorWood{0.72f, 0.59f, 0.42f};
constexpr Color InteriorCream{0.96f, 0.93f, 0.88f};

constexpr Color FrameColors[] = {Yellow, Blue, Coral, Green};

void addWindowBay(SecondaryBuildingModel& model, float left, float right, float frontZ, float wallTop,
                  const Color& frameColor, const HingedPart* hingedWindow = nullptr) {
    using buildingParts::addBlock;

    const float backZ = frontZ - WallThickness;

    const float innerLeft = left + FrameWidth;
    const float innerRight = right - FrameWidth;

    const float innerBottom = WindowBottom + FrameWidth;
    const float innerTop = WindowTop - FrameWidth;

    // Lower wall.
    addBlock(model, left, right, FloorThickness, WindowBottom, backZ, frontZ, colors::White);

    // Upper wall.
    addBlock(model, left, right, WindowTop, wallTop, backZ, frontZ, colors::White);

    // Left frame.
    addBlock(model, left, innerLeft, WindowBottom, WindowTop, backZ, frontZ, frameColor);

    // Right frame.
    addBlock(model, innerRight, right, WindowBottom, WindowTop, backZ, frontZ, frameColor);

    // Window sill.
    addBlock(model, innerLeft, innerRight, WindowBottom, innerBottom, backZ, frontZ, frameColor);

    // Upper frame.
    addBlock(model, innerLeft, innerRight, innerTop, WindowTop, backZ, frontZ, frameColor);

    if (hingedWindow == nullptr) {
        addBlock(model, innerLeft, innerRight, innerBottom, innerTop, frontZ - 0.15f, frontZ - 0.08f, colors::Glass);

        return;
    }

    const float openingLeft = hingedWindow->position.x - hingedWindow->dimensions.x / 2.0f - OpeningClearance;

    addBlock(model, innerLeft, openingLeft - MullionWidth, innerBottom, innerTop, frontZ - 0.15f, frontZ - 0.08f,
             colors::Glass);

    addBlock(model, openingLeft - MullionWidth, openingLeft, innerBottom, innerTop, backZ, frontZ, frameColor);
}

// Add warm interior floor and colorful wall bands.
void addInteriorDecoration(SecondaryBuildingModel& model, float halfWidth, float halfDepth, float wallTop) {
    using buildingParts::addBlock;

    // Warm wooden interior floor overlay.
    addBlock(model, -halfWidth + 0.65f, halfWidth - 0.65f, FloorThickness, FloorThickness + 0.04f, -halfDepth + 0.65f,
             halfDepth - 0.65f, FloorWood, false);

    // Ceiling inner panel.
    addBlock(model, -halfWidth + 0.45f, halfWidth - 0.45f, wallTop - 0.12f, wallTop - 0.02f, -halfDepth + 0.45f,
             halfDepth - 0.45f, InteriorCream, false);

    // Rear wall colorful panels.
    addBlock(model, -halfWidth + 1.2f, -2.0f, 0.12f, 1.45f, -halfDepth + 0.31f, -halfDepth + 0.36f, Yellow, false);

    addBlock(model, -1.7f, 1.7f, 0.12f, 1.45f, -halfDepth + 0.31f, -halfDepth + 0.36f, Blue, false);

    addBlock(model, 2.0f, halfWidth - 1.2f, 0.12f, 1.45f, -halfDepth + 0.31f, -halfDepth + 0.36f, Coral, false);

    // Side lower wall bands.
    addBlock(model, -halfWidth + 0.31f, -halfWidth + 0.36f, 0.12f, 1.35f, -halfDepth + 1.0f, halfDepth - 1.0f, Green,
             false);

    addBlock(model, halfWidth - 0.36f, halfWidth - 0.31f, 0.12f, 1.35f, -halfDepth + 1.0f, halfDepth - 1.0f, Yellow,
             false);

    // Decorative wall boards on rear wall.
    addBlock(model, -5.2f, -2.4f, 2.0f, 3.0f, -halfDepth + 0.32f, -halfDepth + 0.35f, Green, false);

    addBlock(model, -1.2f, 1.2f, 2.1f, 3.3f, -halfDepth + 0.32f, -halfDepth + 0.35f, Coral, false);

    addBlock(model, 2.4f, 5.2f, 2.0f, 3.0f, -halfDepth + 0.32f, -halfDepth + 0.35f, Blue, false);
}

}  // namespace

SecondaryBuildingModel createChildrenLibrary(const BuildingPlacement& placement) {
    SecondaryBuildingModel model{};

    model.placement = placement;

    using buildingParts::addBlock;

    const float halfWidth = placement.dimensions.x / 2.0f;
    const float halfDepth = placement.dimensions.z / 2.0f;
    const float height = placement.dimensions.y;

    const float wallTop = height - RoofThickness;
    const float halfDoor = DoorWidth / 2.0f;

    const HingedPart hingedWindow = createChildrenWindow(placement);

    // 1. Floor.
    addBlock(model, -halfWidth, halfWidth, 0.0f, FloorThickness, -halfDepth, halfDepth, colors::Concrete);

    // 2. Left wall.
    addBlock(model, -halfWidth, -halfWidth + WallThickness, FloorThickness, wallTop, -halfDepth, halfDepth,
             colors::White);

    // 3. Right wall.
    addBlock(model, halfWidth - WallThickness, halfWidth, FloorThickness, wallTop, -halfDepth, halfDepth,
             colors::White);

    // 4. Rear wall.
    addBlock(model, -halfWidth + WallThickness, halfWidth - WallThickness, FloorThickness, wallTop, -halfDepth,
             -halfDepth + WallThickness, colors::White);

    // 5. Front windows.
    const float bayWidth = (halfWidth - WallThickness - halfDoor) / WindowsPerSide;

    for (int i = 0; i < WindowsPerSide; ++i) {
        const float left = -halfWidth + WallThickness + i * bayWidth;

        addWindowBay(model, left, left + bayWidth, halfDepth, wallTop, FrameColors[i]);

        const float right = halfDoor + i * bayWidth;

        const bool hasHingedPanel = i == WindowsPerSide - 1;

        addWindowBay(model, right, right + bayWidth, halfDepth, wallTop, FrameColors[i + WindowsPerSide],
                     hasHingedPanel ? &hingedWindow : nullptr);
    }

    // 6. Wall above entrance.
    addBlock(model, -halfDoor, halfDoor, DoorHeight, wallTop, halfDepth - WallThickness, halfDepth, colors::White);

    // 7. Entrance canopy.
    addBlock(model, -3.2f, 3.2f, DoorHeight + 0.10f, DoorHeight + 0.38f, halfDepth, halfDepth + 1.40f, RoofColor);

    // 8. Lower roof slab.
    addBlock(model, -halfWidth, halfWidth, wallTop, wallTop + 0.22f, -halfDepth, halfDepth, colors::Concrete);

    // 9. Colored roof layer.
    addBlock(model, -halfWidth, halfWidth, wallTop + 0.22f, height, -halfDepth, halfDepth, RoofColor);

    // 10. Interior decorative architecture.
    addInteriorDecoration(model, halfWidth, halfDepth, wallTop);

    // 11. Children's furniture.
    model.furniture = createChildrenInterior();

    return model;
}

}  // namespace team03
