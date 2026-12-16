#include "Interior.h"

#include "common/Colors.h"

namespace team03 {

namespace {

constexpr float MainFloorSurface = 0.20f;
constexpr float PavilionFloorSurface = 0.12f;
constexpr float ChildrenFloorSurface = 0.16f;
constexpr float RugSurfaceHeight = 0.038f;

FurnitureInstance makeItem(FurnitureKind kind, const Vec3& position, const Vec3& scale, float rotationY,
                           const Color& primary, const Color& secondary, bool collidable = true) {
    FurnitureInstance item{};

    item.kind = kind;
    item.transform.position = position;
    item.transform.scale = scale;
    item.rotationY = rotationY;
    item.primaryColor = primary;
    item.secondaryColor = secondary;
    item.collidable = collidable;

    return item;
}

// Create a study table with four chairs.
void addStudySet(std::vector<FurnitureInstance>& items, float x, float z, float width, float depth, float chairOffsetX,
                 float chairOffsetZ) {
    items.push_back(makeItem(FurnitureKind::StudyTable, {x, MainFloorSurface, z}, {width, 0.78f, depth}, 0.0f,
                             colors::LightWood, colors::Metal));

    for (float dx : {-chairOffsetX, chairOffsetX}) {
        for (float dz : {-chairOffsetZ, chairOffsetZ}) {
            items.push_back(makeItem(FurnitureKind::Chair, {x + dx, MainFloorSurface, z + dz}, {0.60f, 0.82f, 0.60f},
                                     dz > 0.0f ? 180.0f : 0.0f, colors::DarkWood, colors::Metal));
        }
    }
}

}  // namespace

// ============================================================
// Main library interior
// ============================================================

std::vector<FurnitureInstance> createMainLibraryInterior(int floor) {
    std::vector<FurnitureInstance> items;

    if (floor == 0) {
        // Reception area.
        items.push_back(makeItem(FurnitureKind::ReceptionDesk, {0.0f, MainFloorSurface, 8.8f}, {5.6f, 1.20f, 1.7f},
                                 0.0f, colors::LightWood, colors::DarkWood));

        // Ground-floor study tables.
        for (float z : {3.5f, -1.0f, -5.5f}) {
            for (float x : {-6.5f, 6.5f}) {
                addStudySet(items, x, z, 4.2f, 1.8f, 1.35f, 1.35f);
            }
        }

        // Side bookshelves.
        for (float z : {-8.5f, -4.5f, -0.5f, 3.5f}) {
            for (float side : {-1.0f, 1.0f}) {
                items.push_back(makeItem(FurnitureKind::TallBookshelf, {side * 16.2f, MainFloorSurface, z},
                                         {1.55f, 2.35f, 0.50f}, side < 0.0f ? 90.0f : -90.0f, colors::DarkWood,
                                         colors::LightWood));
            }
        }

        // Rear bookshelves.
        for (float x : {-6.0f, 0.0f, 6.0f}) {
            items.push_back(makeItem(FurnitureKind::TallBookshelf, {x, MainFloorSurface, -10.8f}, {2.4f, 2.35f, 0.50f},
                                     0.0f, colors::DarkWood, colors::LightWood));
        }

    } else {
        // Keep the staircase and landing clear.
        // Staircase bounds:
        // X: 9.5 to 12.5
        // Z: -4.25 to 7.0

        constexpr float ShelfXs[] = {-14.0f, -2.0f, 16.0f};

        constexpr float ShelfZs[] = {-7.0f, -2.0f, 3.0f};

        for (float x : ShelfXs) {
            for (float z : ShelfZs) {
                items.push_back(makeItem(FurnitureKind::TallBookshelf, {x, MainFloorSurface, z}, {2.4f, 2.30f, 0.55f},
                                         0.0f, colors::DarkWood, colors::LightWood));
            }
        }

        // Upper-floor quiet study area.
        for (float z : {8.0f, 3.0f}) {
            for (float x : {-7.0f, 6.0f}) {
                addStudySet(items, x, z, 4.0f, 1.7f, 1.25f, 1.25f);
            }
        }
    }

    return items;
}

// ============================================================
// Reading pavilion interior
// ============================================================

std::vector<FurnitureInstance> createReadingInterior() {
    std::vector<FurnitureInstance> items;

    // Perimeter benches.
    for (float x : {-8.5f, 8.5f}) {
        for (float z : {-8.0f, 8.0f}) {
            const float rotation = x * z > 0.0f ? 45.0f : -45.0f;

            items.push_back(makeItem(FurnitureKind::ReadingBench, {x, PavilionFloorSurface, z}, {4.0f, 0.82f, 1.20f},
                                     rotation, colors::LightWood, colors::DarkWood));
        }
    }

    // Central lounge tables.
    for (float x : {-5.5f, 0.0f, 5.5f}) {
        items.push_back(makeItem(FurnitureKind::RoundKidsTable, {x, PavilionFloorSurface, 0.0f}, {2.1f, 0.65f, 2.1f},
                                 0.0f, colors::LightWood, colors::Metal));

        for (float side : {-1.0f, 1.0f}) {
            items.push_back(makeItem(FurnitureKind::Stool, {x + side * 1.55f, PavilionFloorSurface, 0.0f},
                                     {0.55f, 0.46f, 0.55f}, 0.0f, colors::DarkWood, colors::Metal));
        }
    }

    return items;
}

// ============================================================
// Children's library interior
// ============================================================

std::vector<FurnitureInstance> createChildrenInterior() {
    std::vector<FurnitureInstance> items;

    constexpr Color Yellow{0.90f, 0.68f, 0.33f};
    constexpr Color Blue{0.44f, 0.66f, 0.73f};
    constexpr Color Coral{0.84f, 0.51f, 0.42f};
    constexpr Color Green{0.57f, 0.68f, 0.46f};
    constexpr Color Cream{0.96f, 0.93f, 0.88f};

    constexpr float FloorY = ChildrenFloorSurface;

    constexpr float CushionY = ChildrenFloorSurface + RugSurfaceHeight;

    // Main colorful rug.
    items.push_back(makeItem(FurnitureKind::Rug, {0.0f, FloorY, 0.5f}, {11.0f, 0.03f, 8.5f}, 0.0f,
                             {0.92f, 0.80f, 0.36f}, Coral, false));

    // Rear reading nook rug.
    items.push_back(makeItem(FurnitureKind::Rug, {0.0f, FloorY, -8.0f}, {8.5f, 0.03f, 4.4f}, 0.0f, Blue, Green, false));

    // Reception desk.
    items.push_back(makeItem(FurnitureKind::ReceptionDesk, {-7.2f, FloorY, 8.8f}, {3.6f, 1.05f, 1.45f}, 0.0f,
                             colors::LightWood, colors::DarkWood));

    // Rear low bookshelves.
    for (float x : {-8.0f, -3.0f, 2.5f, 8.0f}) {
        items.push_back(makeItem(FurnitureKind::LowBookshelf, {x, FloorY, -10.5f}, {3.0f, 1.20f, 0.70f}, 0.0f,
                                 colors::LightWood, colors::DarkWood));
    }

    // Side low bookshelves.
    for (float side : {-1.0f, 1.0f}) {
        for (float z : {-2.5f, 3.5f}) {
            items.push_back(makeItem(FurnitureKind::LowBookshelf, {side * 11.5f, FloorY, z}, {2.5f, 1.10f, 0.65f},
                                     side < 0.0f ? 90.0f : -90.0f, colors::LightWood, colors::DarkWood));
        }
    }

    // Round activity tables.
    for (float x : {-4.2f, 4.2f}) {
        items.push_back(makeItem(FurnitureKind::RoundKidsTable, {x, FloorY, 1.8f}, {2.3f, 0.58f, 2.3f}, 0.0f, Cream,
                                 colors::LightWood));

        items.push_back(makeItem(FurnitureKind::Stool, {x - 1.55f, FloorY, 1.8f}, {0.52f, 0.40f, 0.52f}, 0.0f, Coral,
                                 colors::Metal));

        items.push_back(makeItem(FurnitureKind::Stool, {x + 1.55f, FloorY, 1.8f}, {0.52f, 0.40f, 0.52f}, 0.0f, Blue,
                                 colors::Metal));

        items.push_back(
            makeItem(FurnitureKind::Stool, {x, FloorY, 0.35f}, {0.52f, 0.40f, 0.52f}, 0.0f, Green, colors::Metal));

        items.push_back(
            makeItem(FurnitureKind::Stool, {x, FloorY, 3.25f}, {0.52f, 0.40f, 0.52f}, 0.0f, Yellow, colors::Metal));
    }

    // Reading cushions on the rear rug.
    for (float x : {-3.0f, 0.0f, 3.0f}) {
        items.push_back(
            makeItem(FurnitureKind::Cushion, {x, CushionY, -8.0f}, {1.05f, 0.20f, 1.05f}, 0.0f, Yellow, Coral, false));
    }

    items.push_back(
        makeItem(FurnitureKind::Cushion, {-1.5f, CushionY, -6.4f}, {1.05f, 0.20f, 1.05f}, 0.0f, Blue, Green, false));

    items.push_back(
        makeItem(FurnitureKind::Cushion, {1.5f, CushionY, -6.4f}, {1.05f, 0.20f, 1.05f}, 0.0f, Green, Blue, false));

    // Toy storage boxes.
    items.push_back(
        makeItem(FurnitureKind::ToyBox, {-8.8f, FloorY, 7.5f}, {1.35f, 0.80f, 0.95f}, 0.0f, Coral, colors::LightWood));

    items.push_back(
        makeItem(FurnitureKind::ToyBox, {8.8f, FloorY, 7.5f}, {1.35f, 0.80f, 0.95f}, 0.0f, Blue, colors::LightWood));

    // Parent reading benches.
    for (float side : {-1.0f, 1.0f}) {
        items.push_back(makeItem(FurnitureKind::ReadingBench, {side * 8.8f, FloorY, -6.8f}, {3.4f, 0.78f, 1.05f},
                                 side < 0.0f ? 90.0f : -90.0f, colors::LightWood, colors::DarkWood));
    }

    return items;
}

}  // namespace team03
