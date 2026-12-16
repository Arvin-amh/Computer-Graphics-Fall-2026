#pragma once

#include "common/Drawing.h"
#include "common/Types.h"
#include "objects/Furniture.h"

#include <citylab/CityLab.h>
#include <vector>

namespace team03 {

struct BuildingPart {
    Transform transform;
    Color color;
    bool collidable;
};

struct SecondaryBuildingModel {
    BuildingPlacement placement;

    std::vector<BuildingPart> parts;

    std::vector<FurnitureInstance> furniture;
};

namespace buildingParts {

inline void addBlock(SecondaryBuildingModel& model, float minX, float maxX, float minY, float maxY, float minZ,
                     float maxZ, const Color& color, bool collidable = true) {
    Transform transform;

    transform.position = {(minX + maxX) / 2.0f, (minY + maxY) / 2.0f, (minZ + maxZ) / 2.0f};

    transform.scale = {maxX - minX, maxY - minY, maxZ - minZ};

    model.parts.push_back({transform, color, collidable});
}

inline void draw(const SecondaryBuildingModel& model) {
    glPushMatrix();

    glTranslatef(model.placement.position.x, model.placement.position.y, model.placement.position.z);

    // Draw architectural parts.
    for (const auto& part : model.parts) {
        drawing::drawBox(part.transform, part.color);
    }

    // Draw furniture in the building coordinate system.
    drawFurniture(model.furniture);

    glPopMatrix();
}

inline void registerColliders(citylab::Context& ctx, const SecondaryBuildingModel& model) {
    const auto& origin = model.placement.position;

    // Register architectural colliders.
    for (const auto& part : model.parts) {
        if (!part.collidable) {
            continue;
        }

        const auto& p = part.transform.position;
        const auto& s = part.transform.scale;

        ctx.addCollider({origin.x + p.x - s.x / 2.0f, origin.y + p.y - s.y / 2.0f, origin.z + p.z - s.z / 2.0f},
                        {origin.x + p.x + s.x / 2.0f, origin.y + p.y + s.y / 2.0f, origin.z + p.z + s.z / 2.0f});
    }

    // Register furniture colliders.
    registerFurnitureColliders(ctx, model.furniture, origin);
}

}  // namespace buildingParts

}  // namespace team03
