#include "Site.h"

#include <algorithm>
#include <cmath>

#include "Structures.h"

namespace team29 {

using namespace citylab;

namespace {

// The transform of one copy of a reused object.
void placeAt(const Placement& p) {
    glTranslatef(p.position.x, p.position.y, p.position.z);
    glRotatef(p.yaw, 0.0f, 1.0f, 0.0f);
    glScalef(p.scale, p.scale, p.scale);
}

void drawReusedObjects(const SiteLayout& site) {
    for (const BinPlacement& bin : site.bins) {
        glPushMatrix();
        placeAt(bin.at);
        fixtures::recyclingBin(bin.stream, bin.lidOpenDegrees);
        glPopMatrix();
    }
    for (const StreamPlacement& bale : site.bales) {
        glPushMatrix();
        placeAt(bale.at);
        fixtures::bale(bale.stream);
        glPopMatrix();
    }
    for (const StreamPlacement& skip : site.skips) {
        glPushMatrix();
        placeAt(skip.at);
        fixtures::skipContainer(skip.stream);
        glPopMatrix();
    }
    for (const TruckPlacement& truck : site.trucks) {
        glPushMatrix();
        placeAt(truck.at);
        fixtures::wasteTruck(truck.bodyColor);
        glPopMatrix();
    }
    for (const Placement& tree : site.trees) {
        glPushMatrix();
        placeAt(tree);
        fixtures::tree();
        glPopMatrix();
    }
    for (const Placement& bollard : site.bollards) {
        glPushMatrix();
        placeAt(bollard);
        fixtures::bollard();
        glPopMatrix();
    }

    // The city's own props complete the space.
    for (const Placement& lamp : site.streetLamps) {
        glPushMatrix();
        placeAt(lamp);
        props::streetLamp();
        glPopMatrix();
    }
    for (const Placement& lamp : site.parkLamps) {
        glPushMatrix();
        placeAt(lamp);
        props::parkLamp();
        glPopMatrix();
    }
    for (const Placement& bench : site.benches) {
        glPushMatrix();
        placeAt(bench);
        props::bench();
        glPopMatrix();
    }
}

// ---- colliders ----

void addBox(Context& ctx, const Rect& r, float y0, float y1) { ctx.addCollider({r.x0, y0, r.z0}, {r.x1, y1, r.z1}); }

// The ground rectangle a local box (x0..x1, z0..z1) covers once placed.
Rect footprintAt(const Placement& p, float x0, float x1, float z0, float z1) {
    const float a = glm::radians(p.yaw), c = std::cos(a), s = std::sin(a);
    Rect r{1e9f, -1e9f, 1e9f, -1e9f};
    for (const float x : {x0, x1}) {
        for (const float z : {z0, z1}) {
            const float wx = p.position.x + p.scale * (x * c + z * s);  // Ry(yaw), as glRotatef turns it
            const float wz = p.position.z + p.scale * (-x * s + z * c);
            r.x0 = std::min(r.x0, wx);
            r.x1 = std::max(r.x1, wx);
            r.z0 = std::min(r.z0, wz);
            r.z1 = std::max(r.z1, wz);
        }
    }
    return r;
}

Rect around(const glm::vec3& c, float halfX, float halfZ) { return {c.x - halfX, c.x + halfX, c.z - halfZ, c.z + halfZ}; }

}  // namespace

SiteMeshes buildMeshes() {
    SiteMeshes meshes;
    meshes.siloShell = prim::revolve(siloProfile(), kSiloSlices);
    return meshes;
}

void drawSite(const SiteLayout& site, const SiteMeshes& meshes) {
    drawGrounds(site);
    drawFence(site);
    drawGarden(site.garden);

    drawSortingHall(site.hall);
    drawConveyor(site.hall);
    drawVisitorCenter(site.visitorCenter);
    drawBaleShed(site.baleShed);
    for (const glm::vec3& silo : site.silos) drawSilo(silo, meshes.siloShell);
    drawSiloPipes(site.silos, site.hall);
    drawGatehouse(site.gatehouse);
    drawDropOff(site.dropOff, site.skips);
    drawLandmark(site.landmark);

    drawReusedObjects(site);
}

void addColliders(Context& ctx, const SiteLayout& site) {
    // Buildings
    const SortingHallSpec& hall = site.hall;
    addBox(ctx, hall.footprint, 0.0f, hall.wallHeight + hall.toothHeight);
    addBox(ctx, around({hall.conveyorPivot.x + 1.0f, 0.0f, hall.conveyorPivot.z}, 1.3f, 1.1f), 0.0f, 3.3f);

    const VisitorCenterSpec& vc = site.visitorCenter;
    const float vcHeight = vc.storeyHeight * static_cast<float>(vc.storeys) + vc.roofThickness;
    addBox(ctx, around(vc.position, 0.5f * vc.width, 0.5f * vc.depth), 0.0f, vcHeight);

    const Rect& shed = site.baleShed.footprint;
    addBox(ctx, {shed.x0, shed.x1, shed.z0, shed.z0 + 0.3f}, 0.0f, 3.0f);  // push walls
    addBox(ctx, {shed.x0, shed.x0 + 0.3f, shed.z0, shed.z1}, 0.0f, 3.0f);
    addBox(ctx, {shed.x1 - 0.3f, shed.x1, shed.z0, shed.z1}, 0.0f, 3.0f);

    for (const glm::vec3& silo : site.silos) addBox(ctx, around(silo, kSiloRadius, kSiloRadius), 0.0f, kSiloHeight);

    addBox(ctx, site.gatehouse.booth, 0.0f, 3.2f);

    // The drop-off deck, and its ramp as steps low enough to walk up.
    const DropOffSpec& drop = site.dropOff;
    addBox(ctx, drop.deck, 0.0f, drop.deckHeight);
    const int steps = static_cast<int>(std::ceil(drop.deckHeight / 0.3f));
    for (int k = 1; k <= steps; ++k) {
        const float zEnd = drop.ramp.z1 - drop.ramp.depth() * (static_cast<float>(k) - 0.5f) / static_cast<float>(steps);
        addBox(ctx, {drop.ramp.x0, drop.ramp.x1, drop.ramp.z0, zEnd}, 0.0f, drop.deckHeight * k / steps);
    }

    addBox(ctx, around(site.landmark, 2.2f, 2.2f), 0.0f, 6.2f);

    // Reused objects
    using namespace fixtures;
    for (const StreamPlacement& bale : site.bales) {
        const Rect r = footprintAt(bale.at, -0.5f * kBaleWidth, 0.5f * kBaleWidth, -0.5f * kBaleLength, 0.5f * kBaleLength);
        addBox(ctx, r, bale.at.position.y, bale.at.position.y + kBaleHeight);
    }
    for (const StreamPlacement& skip : site.skips)
        addBox(ctx, footprintAt(skip.at, -0.5f * kSkipLength, 0.5f * kSkipLength, -0.5f * kSkipWidth, 0.5f * kSkipWidth),
               0.0f, kSkipHeight);
    for (const TruckPlacement& truck : site.trucks) {
        const Rect r = footprintAt(truck.at, -0.5f * kTruckWidth, 0.5f * kTruckWidth, -kTruckRearOverhang,
                                   kTruckLength - kTruckRearOverhang);
        addBox(ctx, r, 0.0f, kTruckHeight);
    }
    for (const Placement& tree : site.trees) addBox(ctx, around(tree.position, 0.3f, 0.3f), 0.0f, 3.0f);
    for (const Placement& bay : site.garden.compostBays)
        addBox(ctx, footprintAt(bay, -1.25f, 1.25f, -1.15f, 1.1f), 0.0f, 1.0f);

    // The fence on the sides and the back.
    const float hw = site.halfWidth, hd = site.halfDepth;
    addBox(ctx, {-hw + 0.3f, -hw + 0.5f, -hd, hd - 0.3f}, 0.0f, 2.0f);
    addBox(ctx, {hw - 0.5f, hw - 0.3f, -hd, hd - 0.3f}, 0.0f, 2.0f);
    addBox(ctx, {-hw, hw, -hd + 0.3f, -hd + 0.5f}, 0.0f, 2.0f);
}

}  // namespace team29
