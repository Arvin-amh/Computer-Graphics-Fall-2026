#include "Furniture.h"

#include "Bookshelf.h"
#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

#include <cmath>

namespace team03 {

namespace {

constexpr float Pi = 3.14159265f;

void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform{};
    transform.position = position;
    transform.scale = dimensions;

    drawing::drawBox(transform, color);
}

BookshelfPalette makeBookshelfPalette(const FurnitureInstance& item) {
    BookshelfPalette palette{};

    palette.bodyColor = item.primaryColor;
    palette.shelfColor = item.secondaryColor;

    palette.bookColorA = {0.83f, 0.37f, 0.34f};
    palette.bookColorB = {0.37f, 0.55f, 0.76f};
    palette.bookColorC = {0.44f, 0.67f, 0.43f};
    palette.bookColorD = {0.90f, 0.70f, 0.25f};

    return palette;
}

void drawStudyTable(const FurnitureInstance& item) {
    const float w = item.transform.scale.x;
    const float h = item.transform.scale.y;
    const float d = item.transform.scale.z;

    drawLocalBox({0.0f, h - 0.05f, 0.0f}, {w, 0.10f, d}, item.primaryColor);

    for (float sx : {-1.0f, 1.0f}) {
        for (float sz : {-1.0f, 1.0f}) {
            drawLocalBox({sx * (w / 2.0f - 0.10f), h / 2.0f - 0.05f, sz * (d / 2.0f - 0.10f)},
                         {0.10f, h - 0.10f, 0.10f}, item.secondaryColor);
        }
    }
}

void drawRoundKidsTable(const FurnitureInstance& item) {
    const float w = item.transform.scale.x;
    const float h = item.transform.scale.y;
    const float d = item.transform.scale.z;

    drawLocalBox({0.0f, h - 0.04f, 0.0f}, {w * 0.72f, 0.08f, d * 0.72f}, item.primaryColor);

    drawLocalBox({0.0f, h - 0.04f, 0.0f}, {w * 0.52f, 0.08f, d * 0.94f}, item.primaryColor);

    drawLocalBox({0.0f, h / 2.0f - 0.04f, 0.0f}, {0.14f, h - 0.08f, 0.14f}, item.secondaryColor);

    drawLocalBox({0.0f, 0.10f, 0.0f}, {0.85f, 0.08f, 0.85f}, item.secondaryColor);
}

void drawChair(const FurnitureInstance& item) {
    const float w = item.transform.scale.x;
    const float d = item.transform.scale.z;

    drawLocalBox({0.0f, 0.42f, 0.0f}, {w, 0.08f, d}, item.primaryColor);

    for (float sx : {-1.0f, 1.0f}) {
        for (float sz : {-1.0f, 1.0f}) {
            drawLocalBox({sx * (w / 2.0f - 0.08f), 0.21f, sz * (d / 2.0f - 0.08f)}, {0.08f, 0.42f, 0.08f},
                         item.secondaryColor);
        }
    }

    drawLocalBox({0.0f, 0.68f, -d / 2.0f + 0.06f}, {w, 0.44f, 0.08f}, item.primaryColor);
}

void drawStool(const FurnitureInstance& item) {
    const float w = item.transform.scale.x;
    const float h = item.transform.scale.y;
    const float d = item.transform.scale.z;

    drawLocalBox({0.0f, h - 0.05f, 0.0f}, {w, 0.10f, d}, item.primaryColor);

    for (float sx : {-1.0f, 1.0f}) {
        for (float sz : {-1.0f, 1.0f}) {
            drawLocalBox({sx * (w / 2.0f - 0.08f), (h - 0.10f) / 2.0f, sz * (d / 2.0f - 0.08f)},
                         {0.07f, h - 0.10f, 0.07f}, item.secondaryColor);
        }
    }
}

void drawReadingBench(const FurnitureInstance& item) {
    const float w = item.transform.scale.x;
    const float d = item.transform.scale.z;

    drawLocalBox({0.0f, 0.42f, 0.0f}, {w, 0.10f, d}, item.primaryColor);

    drawLocalBox({0.0f, 0.74f, -d / 2.0f + 0.08f}, {w, 0.34f, 0.10f}, item.primaryColor);

    for (float sx : {-1.0f, 1.0f}) {
        for (float sz : {-1.0f, 1.0f}) {
            drawLocalBox({sx * (w / 2.0f - 0.12f), 0.21f, sz * (d / 2.0f - 0.10f)}, {0.10f, 0.42f, 0.10f},
                         item.secondaryColor);
        }
    }
}

void drawReceptionDesk(const FurnitureInstance& item) {
    const float w = item.transform.scale.x;
    const float h = item.transform.scale.y;
    const float d = item.transform.scale.z;

    drawLocalBox({0.0f, h / 2.0f - 0.08f, 0.0f}, {w, h - 0.16f, d}, item.primaryColor);

    drawLocalBox({0.0f, h - 0.04f, 0.0f}, {w + 0.18f, 0.08f, d + 0.18f}, item.secondaryColor);

    drawLocalBox({0.0f, h * 0.55f, d / 2.0f - 0.05f}, {w * 0.74f, h * 0.34f, 0.08f}, {0.95f, 0.94f, 0.90f});
}

void drawRug(const FurnitureInstance& item) {
    const auto& size = item.transform.scale;

    drawLocalBox({0.0f, size.y / 2.0f, 0.0f}, size, item.primaryColor);

    drawLocalBox({0.0f, size.y + 0.003f, 0.0f}, {size.x * 0.70f, 0.01f, size.z * 0.70f}, item.secondaryColor);
}

void drawCushion(const FurnitureInstance& item) {
    const float w = item.transform.scale.x;
    const float h = item.transform.scale.y;
    const float d = item.transform.scale.z;

    drawLocalBox({0.0f, h / 2.0f, 0.0f}, {w, h, d}, item.primaryColor);

    drawLocalBox({0.0f, h * 0.72f, 0.0f}, {w * 0.68f, h * 0.25f, d * 0.68f}, item.secondaryColor);
}

void drawToyBox(const FurnitureInstance& item) {
    const float w = item.transform.scale.x;
    const float h = item.transform.scale.y;
    const float d = item.transform.scale.z;

    drawLocalBox({0.0f, h / 2.0f, 0.0f}, {w, h, d}, item.primaryColor);

    drawLocalBox({0.0f, h - 0.06f, 0.0f}, {w + 0.10f, 0.12f, d + 0.10f}, item.secondaryColor);
}

// Support the books on the lowest shelf.
void drawBottomShelfSupport(const FurnitureInstance& item) {
    const float w = item.transform.scale.x;
    const float d = item.transform.scale.z;

    constexpr float SideThickness = 0.08f;
    constexpr float ExistingBoardTop = 0.07f;
    constexpr float BookBottom = 0.10f;

    const float thickness = BookBottom - ExistingBoardTop;

    drawLocalBox({0.0f, ExistingBoardTop + thickness / 2.0f, 0.0f}, {w - 2.0f * SideThickness, thickness, d - 0.02f},
                 item.secondaryColor);
}

void drawFurnitureItem(const FurnitureInstance& item) {
    glPushMatrix();

    glTranslatef(item.transform.position.x, item.transform.position.y, item.transform.position.z);

    glRotatef(item.rotationY, 0.0f, 1.0f, 0.0f);

    switch (item.kind) {
        case FurnitureKind::StudyTable: drawStudyTable(item); break;

        case FurnitureKind::RoundKidsTable: drawRoundKidsTable(item); break;

        case FurnitureKind::Chair: drawChair(item); break;

        case FurnitureKind::Stool: drawStool(item); break;

        case FurnitureKind::ReadingBench: drawReadingBench(item); break;

        case FurnitureKind::ReceptionDesk: drawReceptionDesk(item); break;

        case FurnitureKind::Rug: drawRug(item); break;

        case FurnitureKind::Cushion: drawCushion(item); break;

        case FurnitureKind::ToyBox: drawToyBox(item); break;

        case FurnitureKind::TallBookshelf: {
            Transform local{};
            local.scale = item.transform.scale;

            drawTallBookshelf(local, makeBookshelfPalette(item));

            break;
        }

        case FurnitureKind::LowBookshelf: {
            Transform local{};
            local.scale = item.transform.scale;

            drawLowBookshelf(local, makeBookshelfPalette(item));

            // Add support beneath the lowest books.
            drawBottomShelfSupport(item);

            break;
        }
    }

    glPopMatrix();
}

// Return the actual local dimensions of each item.
Vec3 getCollisionDimensions(const FurnitureInstance& item) {
    Vec3 size = item.transform.scale;

    switch (item.kind) {
        case FurnitureKind::LowBookshelf:
            // Include display books above the shelf.
            size.y += 0.44f;
            break;

        case FurnitureKind::ReceptionDesk:
            // Include the extended countertop.
            size.x += 0.18f;
            size.z += 0.18f;
            break;

        case FurnitureKind::ToyBox:
            // Include the lid.
            size.x += 0.10f;
            size.z += 0.10f;
            break;

        case FurnitureKind::Chair: size.y = 0.90f; break;

        case FurnitureKind::ReadingBench: size.y = 0.91f; break;

        default: break;
    }

    return size;
}

// Calculate an AABB after rotation around Y.
void registerRotatedCollider(citylab::Context& ctx, const FurnitureInstance& item, const Vec3& origin) {
    const Vec3 size = getCollisionDimensions(item);

    const float radians = item.rotationY * Pi / 180.0f;

    const float c = std::abs(std::cos(radians));

    const float s = std::abs(std::sin(radians));

    const float localHalfX = size.x / 2.0f;
    const float localHalfZ = size.z / 2.0f;

    // Calculate the rotated bounding box.
    const float halfX = c * localHalfX + s * localHalfZ;

    const float halfZ = s * localHalfX + c * localHalfZ;

    const Vec3 position{origin.x + item.transform.position.x, origin.y + item.transform.position.y,
                        origin.z + item.transform.position.z};

    ctx.addCollider({position.x - halfX, position.y, position.z - halfZ},
                    {position.x + halfX, position.y + size.y, position.z + halfZ});
}

}  // namespace

void drawFurniture(const std::vector<FurnitureInstance>& items) {
    for (const auto& item : items) {
        drawFurnitureItem(item);
    }
}

void registerFurnitureColliders(citylab::Context& ctx, const std::vector<FurnitureInstance>& items,
                                const Vec3& origin) {
    for (const auto& item : items) {
        if (!item.collidable) {
            continue;
        }

        registerRotatedCollider(ctx, item, origin);
    }
}

}  // namespace team03
