#include "HingedParts.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

#include <algorithm>
#include <cmath>
#include <limits>

namespace team03 {

namespace {

constexpr float Pi = 3.14159265f;

constexpr Color DoorColor{0.48f, 0.32f, 0.19f};

// Draw a box in the current coordinate system.
void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform;

    transform.position = position;
    transform.scale = dimensions;

    drawing::drawBox(transform, color);
}

// Apply the three transformations around the pivot.
void applyPivotRotation(const HingedPart& part) {
    const auto& p = part.pivot;

    // T(p): translate to the pivot.
    glTranslatef(p.x, p.y, p.z);

    // R: rotate around the hinge axis.
    if (part.axis == HingeAxis::X) {
        glRotatef(part.angle, 1.0f, 0.0f, 0.0f);
    } else {
        glRotatef(part.angle, 0.0f, 1.0f, 0.0f);
    }

    // T(-p): translate back.
    glTranslatef(-p.x, -p.y, -p.z);
}

// Draw the door and its handle.
void drawDoorGeometry(const HingedPart& part) {
    const auto& size = part.dimensions;

    // Main wooden door panel.
    drawLocalBox({0.0f, 0.0f, 0.0f}, size, part.color);

    // Front handle.
    drawLocalBox({size.x / 2.0f - 0.20f, -0.25f, size.z / 2.0f + 0.04f}, {0.18f, 0.05f, 0.08f}, colors::Metal);

    // Rear handle.
    drawLocalBox({size.x / 2.0f - 0.20f, -0.25f, -size.z / 2.0f - 0.04f}, {0.18f, 0.05f, 0.08f}, colors::Metal);
}

// Draw the framed window panel.
void drawWindowGeometry(const HingedPart& part) {
    const auto& size = part.dimensions;

    constexpr float FrameWidth = 0.08f;

    // Glass panel.
    drawLocalBox({0.0f, 0.0f, 0.0f}, {size.x - 2.0f * FrameWidth, size.y - 2.0f * FrameWidth, size.z}, part.color);

    // Left and right frame.
    for (float side : {-1.0f, 1.0f}) {
        drawLocalBox({side * (size.x / 2.0f - FrameWidth / 2.0f), 0.0f, 0.0f}, {FrameWidth, size.y, size.z + 0.04f},
                     colors::Metal);
    }

    // Top and bottom frame.
    for (float side : {-1.0f, 1.0f}) {
        drawLocalBox({0.0f, side * (size.y / 2.0f - FrameWidth / 2.0f), 0.0f},
                     {size.x - 2.0f * FrameWidth, FrameWidth, size.z + 0.04f}, colors::Metal);
    }
}

// Transform a local point around the pivot.
Vec3 rotatePointAroundPivot(const Vec3& point, const HingedPart& part) {
    const auto& p = part.pivot;

    // T(-p)
    const float x = point.x - p.x;
    const float y = point.y - p.y;
    const float z = point.z - p.z;

    const float radians = part.angle * Pi / 180.0f;

    const float c = std::cos(radians);
    const float s = std::sin(radians);

    Vec3 rotated{};

    // R
    if (part.axis == HingeAxis::X) {
        rotated = {x, y * c - z * s, y * s + z * c};
    } else {
        rotated = {x * c + z * s, y, -x * s + z * c};
    }

    // T(p)
    return {rotated.x + p.x, rotated.y + p.y, rotated.z + p.z};
}

}  // namespace

HingedPart createMainDoor(const BuildingPlacement& placement) {
    HingedPart door{};

    door.dimensions = {1.80f, 2.90f, 0.12f};

    // Position inside the existing entrance.
    door.position = {-1.05f, 1.65f, placement.dimensions.z / 2.0f - 0.20f};

    // Hinge on the left edge.
    door.pivot = {-door.dimensions.x / 2.0f, 0.0f, 0.0f};

    door.axis = HingeAxis::Y;

    // Open inward.
    door.angle = 80.0f;

    door.color = DoorColor;

    door.isDoor = true;

    return door;
}

HingedPart createChildrenWindow(const BuildingPlacement& placement) {
    HingedPart window{};

    window.dimensions = {1.18f, 1.98f, 0.07f};

    const float halfWidth = placement.dimensions.x / 2.0f;

    const float halfDepth = placement.dimensions.z / 2.0f;

    constexpr float WallThickness = 0.30f;
    constexpr float FrameWidth = 0.25f;
    constexpr float OpeningWidth = 1.20f;

    // Right inner edge of the rightmost window.
    const float innerRight = halfWidth - WallThickness - FrameWidth;

    window.position = {innerRight - OpeningWidth / 2.0f, 2.15f, halfDepth - 0.115f};

    // Hinge on the upper edge.
    window.pivot = {0.0f, window.dimensions.y / 2.0f, 0.0f};

    window.axis = HingeAxis::X;

    // Open outward.
    window.angle = -30.0f;

    window.color = colors::Glass;

    window.isDoor = false;

    return window;
}

void drawHingedPart(const BuildingPlacement& placement, const HingedPart& part) {
    glPushMatrix();

    // Building coordinate system.
    glTranslatef(placement.position.x, placement.position.y, placement.position.z);

    // Object coordinate system.
    glTranslatef(part.position.x, part.position.y, part.position.z);

    // Rotate around the hinge.
    applyPivotRotation(part);

    if (part.isDoor) {
        drawDoorGeometry(part);
    } else {
        drawWindowGeometry(part);
    }

    glPopMatrix();
}

void registerHingedCollider(citylab::Context& ctx, const BuildingPlacement& placement, const HingedPart& part) {
    const float halfX = part.dimensions.x / 2.0f;

    const float halfY = part.dimensions.y / 2.0f;

    const float halfZ = part.dimensions.z / 2.0f + (part.isDoor ? 0.08f : 0.02f);

    const float infinity = std::numeric_limits<float>::infinity();

    Vec3 minPoint{infinity, infinity, infinity};

    Vec3 maxPoint{-infinity, -infinity, -infinity};

    // Transform all eight corners.
    for (float sx : {-1.0f, 1.0f}) {
        for (float sy : {-1.0f, 1.0f}) {
            for (float sz : {-1.0f, 1.0f}) {
                const Vec3 corner{sx * halfX, sy * halfY, sz * halfZ};

                Vec3 point = rotatePointAroundPivot(corner, part);

                // Convert to plot coordinates.
                point.x += placement.position.x + part.position.x;

                point.y += placement.position.y + part.position.y;

                point.z += placement.position.z + part.position.z;

                minPoint.x = (std::min)(minPoint.x, point.x);

                minPoint.y = (std::min)(minPoint.y, point.y);

                minPoint.z = (std::min)(minPoint.z, point.z);

                maxPoint.x = (std::max)(maxPoint.x, point.x);

                maxPoint.y = (std::max)(maxPoint.y, point.y);

                maxPoint.z = (std::max)(maxPoint.z, point.z);
            }
        }
    }

    ctx.addCollider({minPoint.x, minPoint.y, minPoint.z}, {maxPoint.x, maxPoint.y, maxPoint.z});
}

}  // namespace team03
