#include "MainLibrary.h"

#include "common/Colors.h"
#include "common/Drawing.h"
#include "scene/Interior.h"

#include <citylab/CityLab.h>

namespace team03 {

namespace {

constexpr float WallThickness = 0.40f;
constexpr float SlabThickness = 0.20f;

constexpr float DoorWidth = 4.0f;
constexpr float DoorHeight = 3.25f;

constexpr float WindowBottom = 0.95f;
constexpr float WindowFrameWidth = 0.30f;
constexpr float WindowLintelHeight = 0.80f;

constexpr int WindowsPerSide = 3;

constexpr float RoofThickness = 0.30f;

constexpr int StairCount = 25;
constexpr float StairTread = 0.45f;
constexpr float StairWidth = 3.0f;
constexpr float StairCenterX = 11.0f;
constexpr float StairStartZ = 7.0f;

constexpr float StairEndZ = StairStartZ - StairCount * StairTread;

constexpr float StairLeft = StairCenterX - StairWidth / 2.0f;

constexpr float StairRight = StairCenterX + StairWidth / 2.0f;

constexpr float RailingHeight = 1.10f;
constexpr float RailingThickness = 0.12f;

// Create a rectangular part using its boundaries.
void addBlock(std::vector<LibraryPart>& parts, float minX, float maxX, float minY, float maxY, float minZ, float maxZ,
              const Color& color) {
    Transform transform;

    transform.position = {(minX + maxX) / 2.0f, (minY + maxY) / 2.0f, (minZ + maxZ) / 2.0f};

    transform.scale = {maxX - minX, maxY - minY, maxZ - minZ};

    parts.push_back({transform, color});
}

// Create a framed window section.
void addWindowBay(std::vector<LibraryPart>& parts, float left, float right, float frontZ, float floorHeight) {
    const float backZ = frontZ - WallThickness;

    const float windowTop = floorHeight - WindowLintelHeight;

    // Lower wall.
    addBlock(parts, left, right, SlabThickness, WindowBottom, backZ, frontZ, colors::Concrete);

    // Upper wall.
    addBlock(parts, left, right, windowTop, floorHeight, backZ, frontZ, colors::Concrete);

    // Left frame.
    addBlock(parts, left, left + WindowFrameWidth, WindowBottom, windowTop, backZ, frontZ, colors::LightWood);

    // Right frame.
    addBlock(parts, right - WindowFrameWidth, right, WindowBottom, windowTop, backZ, frontZ, colors::LightWood);

    const float middle = (left + right) / 2.0f;

    // Left window panel.
    addBlock(parts, left + WindowFrameWidth, middle - 0.06f, WindowBottom, windowTop, frontZ - 0.20f, frontZ - 0.12f,
             colors::Glass);

    // Right window panel.
    addBlock(parts, middle + 0.06f, right - WindowFrameWidth, WindowBottom, windowTop, frontZ - 0.20f, frontZ - 0.12f,
             colors::Glass);

    // Central frame.
    addBlock(parts, middle - 0.06f, middle + 0.06f, WindowBottom, windowTop, backZ, frontZ, colors::Metal);
}

// Create the front facade.
void addFacade(std::vector<LibraryPart>& parts, float halfWidth, float halfDepth, float floorHeight, bool groundFloor) {
    const float left = -halfWidth + WallThickness;
    const float right = halfWidth - WallThickness;

    const float halfDoor = DoorWidth / 2.0f;

    const float bayWidth = (right - halfDoor) / WindowsPerSide;

    for (int i = 0; i < WindowsPerSide; ++i) {
        const float leftStart = left + i * bayWidth;

        addWindowBay(parts, leftStart, leftStart + bayWidth, halfDepth, floorHeight);

        const float rightStart = halfDoor + i * bayWidth;

        addWindowBay(parts, rightStart, rightStart + bayWidth, halfDepth, floorHeight);
    }

    if (groundFloor) {
        // Leave the central entrance open.
        addBlock(parts, -halfDoor, halfDoor, DoorHeight, floorHeight, halfDepth - WallThickness, halfDepth,
                 colors::Concrete);

        // Entrance canopy.
        addBlock(parts, -3.0f, 3.0f, DoorHeight + 0.10f, DoorHeight + 0.40f, halfDepth - 0.20f, halfDepth + 1.60f,
                 colors::LightWood);
    } else {
        // Central window on the upper floor.
        addWindowBay(parts, -halfDoor, halfDoor, halfDepth, floorHeight);
    }
}

// Create the side and rear walls.
void addWalls(std::vector<LibraryPart>& parts, float halfWidth, float halfDepth, float floorHeight) {
    // Left wall.
    addBlock(parts, -halfWidth, -halfWidth + WallThickness, SlabThickness, floorHeight, -halfDepth, halfDepth,
             colors::Concrete);

    // Right wall.
    addBlock(parts, halfWidth - WallThickness, halfWidth, SlabThickness, floorHeight, -halfDepth, halfDepth,
             colors::Concrete);

    // Rear wall.
    addBlock(parts, -halfWidth + WallThickness, halfWidth - WallThickness, SlabThickness, floorHeight, -halfDepth,
             -halfDepth + WallThickness, colors::Concrete);
}

// Create the floor slab.
void addFloorSlab(std::vector<LibraryPart>& parts, float halfWidth, float halfDepth, bool groundFloor) {
    if (groundFloor) {
        addBlock(parts, -halfWidth, halfWidth, 0.0f, SlabThickness, -halfDepth, halfDepth, colors::Concrete);

        return;
    }

    // Upper floor: leave an opening for the stairs.

    addBlock(parts, -halfWidth, StairLeft, 0.0f, SlabThickness, -halfDepth, halfDepth, colors::Concrete);

    addBlock(parts, StairRight, halfWidth, 0.0f, SlabThickness, -halfDepth, halfDepth, colors::Concrete);

    addBlock(parts, StairLeft, StairRight, 0.0f, SlabThickness, -halfDepth, StairEndZ, colors::Concrete);

    addBlock(parts, StairLeft, StairRight, 0.0f, SlabThickness, StairStartZ, halfDepth, colors::Concrete);
}

// Create the staircase.
void addStairs(std::vector<LibraryPart>& parts, float floorHeight) {
    const float stepRise = floorHeight / StairCount;

    for (int i = 0; i < StairCount; ++i) {
        const float frontZ = StairStartZ - i * StairTread;

        const float stepTop = SlabThickness + (i + 1) * stepRise;

        addBlock(parts, StairLeft, StairRight, SlabThickness, stepTop, frontZ - StairTread, frontZ, colors::LightWood);
    }
}

// Protect the upper-floor stair opening.
void addRailings(std::vector<LibraryPart>& parts) {
    const float top = SlabThickness + RailingHeight;

    addBlock(parts, StairLeft - RailingThickness, StairLeft, SlabThickness, top, StairEndZ, StairStartZ,
             colors::DarkWood);

    addBlock(parts, StairRight, StairRight + RailingThickness, SlabThickness, top, StairEndZ, StairStartZ,
             colors::DarkWood);

    addBlock(parts, StairLeft, StairRight, SlabThickness, top, StairStartZ, StairStartZ + RailingThickness,
             colors::DarkWood);
}

// Draw parts in their parent's coordinate system.
void drawParts(const std::vector<LibraryPart>& parts) {
    for (const auto& part : parts) {
        drawing::drawBox(part.transform, part.color);
    }
}

// Convert local bounding boxes to plot coordinates.
void registerParts(citylab::Context& ctx, const std::vector<LibraryPart>& parts, const Vec3& origin) {
    for (const auto& part : parts) {
        const auto& p = part.transform.position;
        const auto& s = part.transform.scale;

        ctx.addCollider({origin.x + p.x - s.x / 2.0f, origin.y + p.y - s.y / 2.0f, origin.z + p.z - s.z / 2.0f},
                        {origin.x + p.x + s.x / 2.0f, origin.y + p.y + s.y / 2.0f, origin.z + p.z + s.z / 2.0f});
    }
}

}  // namespace

MainLibraryModel createMainLibrary(const BuildingPlacement& placement) {
    MainLibraryModel library{};

    library.placement = placement;

    const float halfWidth = placement.dimensions.x / 2.0f;

    const float halfDepth = placement.dimensions.z / 2.0f;

    library.floorHeight = (placement.dimensions.y - 1.0f) / 2.0f;

    // Create both floors.
    for (int floor = 0; floor < 2; ++floor) {
        auto& parts = library.floors[floor];

        const bool groundFloor = floor == 0;

        addFloorSlab(parts, halfWidth, halfDepth, groundFloor);

        addWalls(parts, halfWidth, halfDepth, library.floorHeight);

        addFacade(parts, halfWidth, halfDepth, library.floorHeight, groundFloor);

        // Create the furniture for this floor.
        library.furniture[floor] = createMainLibraryInterior(floor);
    }

    addStairs(library.floors[0], library.floorHeight);

    addRailings(library.floors[1]);

    // Temporary flat roof.
    addBlock(library.roof, -halfWidth, halfWidth, 0.0f, RoofThickness, -halfDepth, halfDepth, colors::White);

    // Front parapet.
    addBlock(library.roof, -halfWidth, halfWidth, RoofThickness, 1.0f, halfDepth - WallThickness, halfDepth,
             colors::Concrete);

    // Rear parapet.
    addBlock(library.roof, -halfWidth, halfWidth, RoofThickness, 1.0f, -halfDepth, -halfDepth + WallThickness,
             colors::Concrete);

    // Left parapet.
    addBlock(library.roof, -halfWidth, -halfWidth + WallThickness, RoofThickness, 1.0f, -halfDepth + WallThickness,
             halfDepth - WallThickness, colors::Concrete);

    // Right parapet.
    addBlock(library.roof, halfWidth - WallThickness, halfWidth, RoofThickness, 1.0f, -halfDepth + WallThickness,
             halfDepth - WallThickness, colors::Concrete);

    return library;
}

void drawMainLibrary(const MainLibraryModel& library) {
    glPushMatrix();

    // Building coordinate system.
    glTranslatef(library.placement.position.x, library.placement.position.y, library.placement.position.z);

    // Floor coordinate systems.
    for (int floor = 0; floor < 2; ++floor) {
        glPushMatrix();

        glTranslatef(0.0f, floor * library.floorHeight, 0.0f);

        // Draw architectural parts.
        drawParts(library.floors[floor]);

        // Draw furniture in the floor coordinate system.
        drawFurniture(library.furniture[floor]);

        glPopMatrix();
    }

    // Roof coordinate system.
    glPushMatrix();

    glTranslatef(0.0f, 2.0f * library.floorHeight, 0.0f);

    drawParts(library.roof);

    glPopMatrix();

    glPopMatrix();
}

void registerMainLibraryColliders(citylab::Context& ctx, const MainLibraryModel& library) {
    for (int floor = 0; floor < 2; ++floor) {
        Vec3 origin = library.placement.position;

        origin.y += floor * library.floorHeight;

        // Register architectural colliders.
        registerParts(ctx, library.floors[floor], origin);

        // Register furniture colliders.
        registerFurnitureColliders(ctx, library.furniture[floor], origin);
    }

    Vec3 roofOrigin = library.placement.position;

    roofOrigin.y += 2.0f * library.floorHeight;

    registerParts(ctx, library.roof, roofOrigin);
}

}  // namespace team03
