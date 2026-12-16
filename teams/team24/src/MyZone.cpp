// team24 - Central Prison (Phase 1: Build the Plot)
//
// Coordinates are plot-local metres:
// x from -width/2 to +width/2, z from -depth/2 (back) to +depth/2 (street gate),
// y up from 0 to 40.

#include <algorithm>
#include <cmath>

#include <citylab/CityLab.h>

#include "AdminBuilding.h"
#include "Cellblock.h"
#include "Courtyard.h"
#include "Gatehouse.h"
#include "Perimeter.h"
#include "PrisonTypes.h"
#include "Signboard.h"
#include "Watchtower.h"

namespace team24 {

using namespace citylab;

class PrisonZone : public Zone {
public:
    void init(Context& ctx) override {
        const PlotInfo& plot = ctx.plot();
        layout_.plotWidth = plot.width;
        layout_.plotDepth = plot.depth;
        layout_.halfW = plot.width * 0.5f;
        layout_.halfD = plot.depth * 0.5f;
        layout_.gateHalfClear = plot.gateWidth * 0.5f + fence_dim::kGateClearMargin;
        layout_.fenceX = layout_.halfW - fence_dim::kPlotInset;
        layout_.fenceZ = layout_.halfD - fence_dim::kPlotInset;

        layout_.grassTexture = createGrassTexture(ctx);
        constexpr unsigned char kSignBg[3] = {24, 30, 42};
        constexpr unsigned char kSignBorder[3] = {224, 174, 42};
        constexpr unsigned char kSignText[3] = {244, 246, 250};
        layout_.gatehouseSignTexture = createSignTexture(ctx, "SECURITY GATE", kSignBg, kSignBorder, kSignText);
        layout_.adminSignTexture = createSignTexture(ctx, "ADMINISTRATION", kSignBg, kSignBorder, kSignText);
        layout_.cellblockSignTexture = createSignTexture(ctx, "CELLBLOCK", kSignBg, kSignBorder, kSignText);

        buildPerimeterLayout();
        buildWatchtowerLayout();
        buildCellblockLayout();
        buildAdminBuildingLayout();
        buildLawnLayout();
        buildGatehouseLayout();
        buildCourtyardDetailsLayout();
        registerColliders(ctx);

        if (staticDisplayList_ != 0) {
            glDeleteLists(staticDisplayList_, 1);
            staticDisplayList_ = 0;
        }
        staticDisplayList_ = glGenLists(1);
        if (staticDisplayList_ != 0) {
            glNewList(staticDisplayList_, GL_COMPILE);
            renderStaticScene();
            glEndList();
        }

        ctx.log("initialized Central Prison (all enterable buildings & signs) on plot " + plot.id);
    }

    void update(const Frame&) override {}

    void draw(const Context&) const override {
        if (staticDisplayList_ != 0) {
            glCallList(staticDisplayList_);
        } else {
            renderStaticScene();
        }
    }

    void reset() override {}
    void onKey(int) override {}

private:
    void renderStaticScene() const {
        drawGround(layout_);
        drawPerimeterFence(layout_);
        for (const WatchtowerSpec& tower : layout_.watchtowers) {
            drawWatchtower(tower);
        }
        for (const GatehouseSpec& g : layout_.gatehouses) {
            drawSecurityGatehouse(g, layout_.gatehouseSignTexture);
        }
        drawAdminBuilding(layout_.adminBuilding, layout_.adminSignTexture);
        drawCellblock(layout_.cellblock, layout_.cellblockSignTexture);
        drawCourtyardDetails(layout_);

        // Transparent see-through window glass pass rendered after all opaque walls & interiors.
        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        for (const GatehouseSpec& g : layout_.gatehouses) {
            drawGatehouseGlass(g);
        }
        drawAdminBuildingGlass(layout_.adminBuilding);
        drawCellblockGlass(layout_.cellblock);
        drawCourtyardGlass(layout_);
        glPopAttrib();
    }
    void buildPerimeterLayout() {
        const float fx = layout_.fenceX;
        const float fz = layout_.fenceZ;
        const float gateX = layout_.gateHalfClear;

        layout_.fenceSegments = {
            {-fx, -fz, fx, -fz, true, true},
            {-fx, -fz, -fx, fz, false, true},
            {fx, -fz, fx, fz, false, true},
            {-fx, fz, -gateX, fz, false, false},
            {gateX, fz, fx, fz, false, false},
        };
    }

    void buildWatchtowerLayout() {
        constexpr float kTowerInsetFromPlot = 4.30f;
        const float tx = layout_.halfW - kTowerInsetFromPlot;
        const float tz = layout_.halfD - kTowerInsetFromPlot;

        layout_.watchtowers = {{
            {-tx, -tz, 45.0f},
            {tx, -tz, -45.0f},
            {-tx, tz, 135.0f},
            {tx, tz, -135.0f},
        }};
    }

    void buildLawnLayout() {
        const float innerMaxX = layout_.halfW - 6.8f;    // clears watchtowers and side strips
        const float frontLawnZ = layout_.halfD - 14.5f;  // ~35.5 m on 100d
        const float frontSideStart = 15.2f;
        const float frontSideW = std::max(6.0f, innerMaxX - frontSideStart);

        // Front-west lawn wing
        layout_.lawnBeds.push_back(
            {-(frontSideStart + frontSideW * 0.5f), frontLawnZ, frontSideW, 17.5f, 2.5f, true, true});

        // Front-east lawn wing (leaves [15.2, 25.0] concrete apron clear for Armored Transport Van bay)
        const float eastGrassStart = frontSideStart + 10.0f;
        const float eastGrassW = std::max(6.0f, innerMaxX - eastGrassStart);
        layout_.lawnBeds.push_back(
            {eastGrassStart + eastGrassW * 0.5f, frontLawnZ, eastGrassW, 17.5f, 2.5f, true, true});

        // Unified fenced Exercise Yard grass field on east compound (scales cleanly with halfW / halfD)
        const float yardW = layout_.yardMaxX - layout_.yardMinX;
        const float yardD = layout_.yardMaxZ - layout_.yardMinZ;
        layout_.lawnBeds.push_back(
            {0.5f * (layout_.yardMinX + layout_.yardMaxX), 0.5f * (layout_.yardMinZ + layout_.yardMaxZ),
             yardW, yardD, 2.6f, true, false});

        // West courtyard lawns (scaled between admin/center and west corridor)
        const float westW = std::max(8.0f, layout_.halfW - 19.0f);
        const float westCx = -14.5f - westW * 0.5f;
        const float southLawnCz = layout_.adminBuilding.z - 14.5f;
        const float northLawnCz = layout_.yardMinZ + 7.0f;
        layout_.lawnBeds.push_back({westCx, southLawnCz, westW, 10.0f, 2.5f, false, true});
        layout_.lawnBeds.push_back({westCx, northLawnCz, westW, 11.5f, 2.5f, false, true});

        // Rear lawn belt behind the back patrol road
        const float rearW = layout_.plotWidth - 18.0f;
        layout_.lawnBeds.push_back({0.0f, layout_.waterTowerZ, rearW, 6.2f, 2.5f, false, true});
    }

    void buildGatehouseLayout() {
        const float gz = layout_.halfD - 14.5f;
        const float bx = layout_.gateHalfClear - 0.10f;
        layout_.gatehouses = {{
            {10.2f, gz, 0.0f, bx, gz, -42.0f, -82.0f},
            {-10.2f, gz, 180.0f, -bx, gz, -42.0f, -82.0f},
        }};
    }

    void buildAdminBuildingLayout() {
        layout_.adminBuilding.x = -(layout_.halfW - 18.0f);
        layout_.adminBuilding.z = layout_.fenceZ - 32.95f;  // +16.0 on 100d, +66.0 on 200d
        layout_.adminBuilding.yawDeg = 90.0f;
        layout_.adminBuilding.doorAngleDeg = 82.0f;
    }

    void buildCellblockLayout() {
        layout_.cellblock.x = 0.0f;
        layout_.cellblock.z = -layout_.halfD + 21.0f;  // -29.0 on 100d, -79.0 on 200d
        layout_.cellblock.yawDeg = 0.0f;
        layout_.cellblock.floors = 5;
        layout_.cellblock.width = 38.0f;
        layout_.cellblock.depth = 13.0f;
        layout_.cellblock.floorHeight = 3.50f;

        // Plot-adaptive derived anchors computed dynamically from halfW & halfD.
        layout_.rearRoadZ = -layout_.halfD + 11.2f;
        layout_.waterTowerZ = -layout_.halfD + 5.3f;
        layout_.waterTowerHalfOffset = std::min(22.5f, layout_.halfW - 17.5f);
        layout_.yardMinX = 10.5f;
        layout_.yardMaxX = layout_.halfW - 3.5f;
        layout_.yardMinZ = layout_.cellblock.z + layout_.cellblock.depth * 0.5f + 2.0f;
        layout_.yardMaxZ = layout_.fenceZ - 24.45f;
        layout_.checkpointZ = 0.5f * (layout_.yardMinZ + layout_.yardMaxZ) + 7.0f;
        layout_.shelterX = -(layout_.halfW - 27.4f);
        layout_.shelterZ = layout_.fenceZ - 24.95f;
        layout_.patrolBayX = 20.1f;
        layout_.patrolBayZ = layout_.halfD - 14.5f;
        layout_.basementCutMinX = layout_.cellblock.x + 7.20f;
        layout_.basementCutMaxX = layout_.cellblock.x + 9.20f;
        layout_.basementCutMinZ = layout_.cellblock.z + 1.55f;
        layout_.basementCutMaxZ = layout_.cellblock.z + 4.85f;
    }

    void buildCourtyardDetailsLayout() {
        const float frontLawnZ = layout_.halfD - 14.5f;
        const float innerMaxX = layout_.halfW - 6.8f;
        const float southLawnCz = layout_.adminBuilding.z - 14.5f;
        const float northLawnCz = layout_.yardMinZ + 7.0f;

        // 6 recursive L-system fractal trees across all non-prisoner lawns.
        layout_.trees = {
            {-27.2f, frontLawnZ + 2.0f, 25.0f, 1.12f},
            {-18.8f, frontLawnZ - 4.3f, 140.0f, 0.88f},
            {innerMaxX - 3.8f, frontLawnZ, -55.0f, 1.08f},
            {-28.5f, southLawnCz + 0.3f, 15.0f, 1.02f},
            {-19.8f, northLawnCz - 1.5f, -110.0f, 1.06f},
            {-30.2f, northLawnCz + 2.7f, 45.0f, 0.86f},
        };

        // 12 plot-adaptive compound security floodlight poles.
        layout_.securityLamps = {
            {-5.8f, layout_.halfD - 9.0f, 90.0f, 1.00f},
            {-5.8f, layout_.yardMaxZ + 1.5f, 90.0f, 1.00f},
            {5.8f, layout_.yardMaxZ + 1.5f, -90.0f, 1.00f},
            {-9.5f, layout_.yardMaxZ - 5.0f, 90.0f, 0.92f},
            {9.2f, layout_.yardMaxZ - 5.0f, -90.0f, 0.92f},
            {-9.5f, 0.5f * (layout_.yardMinZ + layout_.yardMaxZ) - 4.0f, 90.0f, 1.08f},
            {9.2f, 0.5f * (layout_.yardMinZ + layout_.yardMaxZ) - 4.0f, -90.0f, 1.08f},
            {layout_.yardMaxX - 0.7f, layout_.yardMinZ + 6.5f, -90.0f, 1.12f},
            {layout_.yardMaxX - 0.7f, layout_.yardMaxZ - 18.5f, -90.0f, 1.12f},
            {-9.5f, layout_.yardMinZ + 1.5f, 90.0f, 0.95f},
            {9.2f, layout_.yardMinZ + 1.5f, -90.0f, 0.95f},
            {0.0f, layout_.rearRoadZ - 2.7f, 180.0f, 0.90f},
        };
    }

    void registerColliders(Context& ctx) const {
        const float fx = layout_.fenceX;
        const float fz = layout_.fenceZ;
        const float gateX = layout_.gateHalfClear;
        constexpr float kFenceColHalf = 0.35f;
        constexpr float kFenceColTop = 4.50f;

        // Perimeter fence colliders (gate opening [-gateX, +gateX] remains clear).
        ctx.addCollider({-fx - kFenceColHalf, 0.0f, -fz - kFenceColHalf},
                        {fx + kFenceColHalf, kFenceColTop, -fz + kFenceColHalf});
        ctx.addCollider({-fx - kFenceColHalf, 0.0f, -fz},
                        {-fx + kFenceColHalf, kFenceColTop, fz + kFenceColHalf});
        ctx.addCollider({fx - kFenceColHalf, 0.0f, -fz},
                        {fx + kFenceColHalf, kFenceColTop, fz + kFenceColHalf});
        ctx.addCollider({-fx, 0.0f, fz - kFenceColHalf},
                        {-gateX + 0.35f, kFenceColTop, fz + kFenceColHalf});
        ctx.addCollider({gateX - 0.35f, 0.0f, fz - kFenceColHalf},
                        {fx, kFenceColTop, fz + kFenceColHalf});

        // 4 corner watchtower colliders.
        constexpr float kTowerColHalf = 2.25f;
        constexpr float kTowerColTop = 14.50f;
        for (const WatchtowerSpec& t : layout_.watchtowers) {
            ctx.addCollider({t.x - kTowerColHalf, 0.0f, t.z - kTowerColHalf},
                            {t.x + kTowerColHalf, kTowerColTop, t.z + kTowerColHalf});
        }

        // Twin facing Gatehouse booths (open doorways, furnished interiors, canopies, and dual boom barriers).
        for (const GatehouseSpec& g : layout_.gatehouses) {
            auto addGateBox = [&](float x0, float y0, float z0, float x1, float y1, float z1) {
                const float rad = g.yawDeg * (kPi / 180.0f);
                const float co = std::cos(rad), si = std::sin(rad);
                auto xf = [&](float lx, float lz) {
                    return glm::vec2{g.x + lx * co + lz * si, g.z - lx * si + lz * co};
                };
                const glm::vec2 p0 = xf(x0, z0), p1 = xf(x1, z1), p2 = xf(x0, z1), p3 = xf(x1, z0);
                ctx.addCollider({std::min({p0.x, p1.x, p2.x, p3.x}), y0, std::min({p0.y, p1.y, p2.y, p3.y})},
                                {std::max({p0.x, p1.x, p2.x, p3.x}), y1, std::max({p0.y, p1.y, p2.y, p3.y})});
            };
            addGateBox(-2.65f, 0.0f, -2.35f, 2.65f, 0.28f, 2.35f);
            addGateBox(-2.60f, 0.28f, -2.30f, 2.60f, 4.5f, -2.08f);
            addGateBox(-2.60f, 0.28f, 2.08f, 2.60f, 4.5f, 2.30f);
            addGateBox(2.38f, 0.28f, -2.30f, 2.60f, 4.5f, 2.30f);
            addGateBox(-2.60f, 0.28f, -2.30f, -2.38f, 4.5f, 0.65f);
            addGateBox(-2.60f, 0.28f, 2.00f, -2.38f, 4.5f, 2.30f);
            // Open inward-swung booth entry door (hinged at (-2.60, 0.28, 2.00), swung -82 deg inward).
            addGateBox(-2.60f, 0.28f, 1.76f, -1.25f, 2.48f, 2.05f);
            addGateBox(-1.55f, 0.28f, -2.00f, -0.70f, 1.5f, -0.15f);
            addGateBox(1.85f, 0.28f, -1.30f, 2.35f, 2.5f, 1.35f);
            addGateBox(-4.65f, 0.0f, -2.85f, -4.45f, 3.8f, -2.30f);
            addGateBox(-4.65f, 0.0f, 2.30f, -4.45f, 3.8f, 2.85f);
            ctx.addCollider({g.barrierX - 0.35f, 0.0f, g.barrierZ - 0.35f},
                            {g.barrierX + 0.35f, 1.5f, g.barrierZ + 0.35f});
        }

        // Admin & Visitation Building walkable colliders (local-to-plot rotated around y by spec.yawDeg).
        const AdminBuildingSpec& a = layout_.adminBuilding;
        auto addAdminBox = [&](float x0, float y0, float z0, float x1, float y1, float z1) {
            const float rad = a.yawDeg * (kPi / 180.0f);
            const float c = std::cos(rad), s = std::sin(rad);
            auto xform = [&](float lx, float lz) {
                return glm::vec2{a.x + lx * c + lz * s, a.z - lx * s + lz * c};
            };
            const glm::vec2 p0 = xform(x0, z0);
            const glm::vec2 p1 = xform(x1, z1);
            const glm::vec2 p2 = xform(x0, z1);
            const glm::vec2 p3 = xform(x1, z0);
            const float minX = std::min({p0.x, p1.x, p2.x, p3.x});
            const float maxX = std::max({p0.x, p1.x, p2.x, p3.x});
            const float minZ = std::min({p0.y, p1.y, p2.y, p3.y});
            const float maxZ = std::max({p0.y, p1.y, p2.y, p3.y});
            ctx.addCollider({minX, y0, minZ}, {maxX, y1, maxZ});
        };

        // Ground plinth + 4 front porch steps (each 0.15 m high -> steppable).
        addAdminBox(-8.15f, 0.0f, -5.65f, 8.15f, 0.60f, 5.65f);
        addAdminBox(-2.40f, 0.0f, 5.50f, 2.40f, 0.60f, 7.48f);  // top landing + 4th step tread
        for (int i = 0; i < 3; ++i) {
            const float topY = static_cast<float>(i + 1) * 0.15f;
            const float zF = 8.62f - static_cast<float>(i) * 0.38f;
            addAdminBox(-2.40f, 0.0f, zF - 0.38f, 2.40f, topY, zF);
        }
        // Exterior walls (front doorway [-0.85, +0.85] & back prisoner visitation doorway [5.25, 7.05] open).
        addAdminBox(-8.00f, 0.60f, -5.50f, 5.25f, 4.10f, -5.24f);   // back-west ground
        addAdminBox(7.05f, 0.60f, -5.50f, 8.00f, 4.10f, -5.24f);    // back-east ground
        addAdminBox(-8.00f, 3.10f, -5.50f, 8.00f, 8.20f, -5.24f);   // back 2nd floor + lintel
        addAdminBox(-8.00f, 0.60f, -5.50f, -7.74f, 8.20f, 5.50f);   // left wall
        addAdminBox(7.74f, 0.60f, -5.50f, 8.00f, 8.20f, 5.50f);     // right wall
        addAdminBox(-8.00f, 0.60f, 5.24f, -0.85f, 4.10f, 5.50f);    // front-left ground
        addAdminBox(0.85f, 0.60f, 5.24f, 8.00f, 4.10f, 5.50f);      // front-right ground
        addAdminBox(-8.00f, 3.06f, 5.24f, 8.00f, 8.20f, 5.50f);     // front 2nd floor + lintel
        // Open front entrance door (outward onto porch) & open prisoner visitation door (inward).
        addAdminBox(-0.84f, 0.60f, 5.50f, -0.54f, 2.96f, 7.12f);
        addAdminBox(6.66f, 0.60f, -5.24f, 7.04f, 3.05f, -3.77f);
        // Portico columns + interior divider wall (archway z in [-1.30, +1.30] open).
        addAdminBox(-2.22f, 0.60f, 6.64f, -1.88f, 4.10f, 6.96f);
        addAdminBox(1.88f, 0.60f, 6.64f, 2.22f, 4.10f, 6.96f);
        addAdminBox(1.30f, 0.60f, -5.20f, 1.50f, 4.10f, -1.30f);
        addAdminBox(1.30f, 0.60f, 1.30f, 1.50f, 4.10f, 5.20f);
        // Interior furniture + wall-to-wall, floor-to-ceiling sealed Visitation barrier.
        addAdminBox(-2.60f, 0.60f, -2.05f, -0.20f, 1.50f, -1.15f);
        addAdminBox(4.05f, 0.60f, -5.24f, 5.15f, 4.10f, 5.24f);
        addAdminBox(3.70f, 4.38f, -2.90f, 5.90f, 5.40f, -2.10f);
        addAdminBox(-1.80f, 4.38f, -0.45f, 0.80f, 5.40f, 0.85f);
        // Interior 13-step walkable staircase + 2nd floor slabs leaving stairwell opening clear.
        for (int i = 0; i < 13; ++i) {
            const float stepTopY = 0.60f + static_cast<float>(i + 1) * ((4.38f - 0.60f) / 13.0f);
            const float z0 = 1.80f - static_cast<float>(i + 1) * (5.60f / 13.0f);
            const float z1 = 1.80f - static_cast<float>(i) * (5.60f / 13.0f);
            addAdminBox(-6.70f, 0.60f, z0, -4.90f, stepTopY, z1);
        }
        addAdminBox(-8.00f, 4.10f, -5.50f, -6.80f, 4.38f, 5.50f);
        addAdminBox(-4.80f, 4.10f, -5.50f, 8.00f, 4.38f, 5.50f);
        addAdminBox(-6.80f, 4.10f, -5.50f, -4.80f, 4.38f, -3.80f);
        addAdminBox(-6.80f, 4.10f, 1.80f, -4.80f, 4.38f, 5.50f);
        // Stairwell 2nd-floor safety guardrails.
        addAdminBox(-4.80f, 4.38f, -3.80f, -4.70f, 5.40f, 1.84f);
        addAdminBox(-6.80f, 4.38f, 1.78f, -4.70f, 5.40f, 1.90f);

        // Main 3-story enterable Cellblock colliders (with open entrance, 18 cells, balconies, and stairs).
        const CellblockSpec& c = layout_.cellblock;
        auto addCellBox = [&](float x0, float y0, float z0, float x1, float y1, float z1) {
            const float rad = c.yawDeg * (kPi / 180.0f);
            const float co = std::cos(rad), si = std::sin(rad);
            auto xf = [&](float lx, float lz) {
                return glm::vec2{c.x + lx * co + lz * si, c.z - lx * si + lz * co};
            };
            const glm::vec2 p0 = xf(x0, z0), p1 = xf(x1, z1), p2 = xf(x0, z1), p3 = xf(x1, z0);
            ctx.addCollider({std::min({p0.x, p1.x, p2.x, p3.x}), y0, std::min({p0.y, p1.y, p2.y, p3.y})},
                            {std::max({p0.x, p1.x, p2.x, p3.x}), y1, std::max({p0.y, p1.y, p2.y, p3.y})});
        };

        const float chw = c.width * 0.5f;   // 19.0
        const float chd = c.depth * 0.5f;   // 6.5
        const float roofY = 0.50f + static_cast<float>(c.floors) * c.floorHeight;  // 18.00 m
        const float topParapetY = roofY + 1.35f;

        // Steppable entrance pad (y = 0.28) + split ground plinth around basement stairwell [7.20, 9.20] x [1.55, 4.85].
        addCellBox(-3.40f, 0.0f, chd, 3.40f, 0.28f, chd + 2.30f);
        addCellBox(-chw - 0.3f, 0.0f, -chd - 0.3f, 7.20f, 0.50f, chd + 0.3f);
        addCellBox(9.20f, 0.0f, -chd - 0.3f, chw + 0.3f, 0.50f, chd + 0.3f);
        addCellBox(7.20f, 0.0f, -chd - 0.3f, 9.20f, 0.50f, 1.55f);
        addCellBox(7.20f, 0.0f, 4.85f, 9.20f, 0.50f, chd + 0.3f);
        // Basement stairwell safety guardrails on ground floor (south entrance z = 4.85 stays open).
        addCellBox(7.14f, 0.50f, 1.52f, 7.24f, 1.48f, 4.85f);
        addCellBox(9.16f, 0.50f, 1.52f, 9.26f, 1.48f, 4.85f);
        addCellBox(7.14f, 0.50f, 1.48f, 9.26f, 1.48f, 1.60f);

        // Full 5-story exterior walls + rooftop parapet + vestibule doors.
        addCellBox(-chw, 0.50f, -chd, chw, topParapetY, -chd + 0.28f);
        addCellBox(-chw, 0.50f, -chd, -chw + 0.28f, topParapetY, chd);
        addCellBox(chw - 0.28f, 0.50f, -chd, chw, topParapetY, chd);
        addCellBox(-chw, 0.50f, chd - 0.28f, -13.80f, 4.00f, chd);
        addCellBox(-11.60f, 0.50f, chd - 0.28f, -1.42f, 4.00f, chd);
        addCellBox(1.42f, 0.50f, chd - 0.28f, 11.60f, 4.00f, chd);
        addCellBox(13.80f, 0.50f, chd - 0.28f, chw, 4.00f, chd);
        addCellBox(-chw, 3.10f, chd - 0.28f, chw, topParapetY, chd);
        addCellBox(-2.90f, 0.28f, chd, -1.42f, 4.00f, chd + 1.70f);
        addCellBox(1.42f, 0.28f, chd, 2.90f, 4.00f, chd + 1.70f);
        addCellBox(-1.44f, 0.28f, 8.10f, -1.16f, 2.82f, 9.42f);
        addCellBox(1.16f, 0.28f, 8.10f, 1.44f, 2.82f, 9.42f);
        // Ground-floor dayroom table.
        addCellBox(-7.70f, 0.50f, 3.10f, -5.30f, 1.35f, 4.10f);

        // Full-height interior cell dividers merged vertically (y = 0.50..roofY -> saves 20 colliders).
        for (const float divX : {-12.48f, -6.24f, 0.0f, 6.24f, 12.48f}) {
            addCellBox(divX - 0.09f, 0.50f, -chd + 0.28f, divX + 0.09f, roofY, -0.45f);
        }

        // Per-floor cell walls, open cell doors, bunks, scissor landings & balcony guardrails across all 5 floors.
        constexpr float kCellCenters[6] = {-15.60f, -9.36f, -3.12f, 3.12f, 9.36f, 15.60f};
        for (int f = 0; f < c.floors; ++f) {
            const float fy = 0.50f + static_cast<float>(f) * c.floorHeight;
            const float fTop = fy + c.floorHeight - 0.28f;
            if (f > 0) {
                addCellBox(-chw + 0.1f, fy - 0.28f, -chd + 0.1f, chw - 0.1f, fy, 1.75f);
                const bool isOddFloor = (f % 2) == 1;
                if (isOddFloor) {
                    const float landZ1 = (f == 1) ? 3.75f : 5.75f;
                    addCellBox(10.80f, fy - 0.28f, 1.75f, 12.50f, fy, landZ1);
                    addCellBox(10.75f, fy, 1.75f, 10.90f, fy + 1.05f, landZ1);
                    addCellBox(10.80f, fy, landZ1 - 0.10f, 12.50f, fy + 1.05f, landZ1 + 0.03f);
                    if (f == 1) {
                        addCellBox(-18.60f, fy, 1.68f, -16.60f, fy + 1.05f, 1.78f);
                        addCellBox(-14.60f, fy, 1.68f, 10.80f, fy + 1.05f, 1.78f);
                    } else {
                        addCellBox(-18.60f, fy, 1.68f, 10.80f, fy + 1.05f, 1.78f);
                    }
                    addCellBox(12.50f, fy, 1.68f, 18.60f, fy + 1.05f, 1.78f);
                } else {
                    addCellBox(16.90f, fy - 0.28f, 1.75f, 18.70f, fy, 5.75f);
                    addCellBox(16.90f, fy, 5.65f, 18.70f, fy + 1.05f, 5.78f);
                    addCellBox(-18.60f, fy, 1.68f, 16.90f, fy + 1.05f, 1.78f);
                }
            }
            for (const float cx : kCellCenters) {
                addCellBox(cx - 3.12f, fy, -0.53f, cx - 0.725f, fTop, -0.37f);
                addCellBox(cx + 0.725f, fy, -0.53f, cx + 3.12f, fTop, -0.37f);
                addCellBox(cx - 0.72f, fy, -1.91f, cx - 0.40f, fy + 2.25f, -0.53f);
            }
        }

        // Walkable Rooftop Slabs (y = 18.00..18.28), Stair Penthouse walls, Helipad, and Radar Tower Base!
        addCellBox(-chw - 0.30f, roofY, -chd - 0.30f, 12.50f, roofY + 0.28f, chd + 0.30f);
        addCellBox(16.90f, roofY, -chd - 0.30f, chw + 0.30f, roofY + 0.28f, chd + 0.30f);
        addCellBox(12.50f, roofY, -chd - 0.30f, 16.90f, roofY + 0.28f, 3.75f);
        addCellBox(12.50f, roofY, 5.75f, 16.90f, roofY + 0.28f, chd + 0.30f);
        // Penthouse walls + Radar Spire & Rooftop Water Tower #1 footprints.
        addCellBox(17.10f, roofY + 0.28f, 3.60f, 17.40f, roofY + 2.80f, 6.00f);
        addCellBox(12.40f, roofY + 0.28f, 3.55f, 17.30f, roofY + 2.80f, 3.80f);
        addCellBox(12.40f, roofY + 0.28f, 5.80f, 17.30f, roofY + 2.80f, 6.05f);
        addCellBox(-11.80f, roofY + 0.28f, -2.10f, -9.20f, roofY + 14.50f, 0.50f);
        addCellBox(-17.20f, roofY + 0.28f, -2.50f, -13.80f, roofY + 12.20f, 0.90f);

        // Walkable 5-story staircase steps + side-rail colliders:
        // Flight 1 (0->1) at West (x = -15.60, z: 4.85->1.75) + East Scissor Flights 2..5.
        for (int i = 0; i < 11; ++i) {
            const float stepTopY = 0.50f + static_cast<float>(i + 1) * (c.floorHeight / 11.0f);
            const float z1 = 4.85f - static_cast<float>(i) * (3.10f / 11.0f);
            const float z0 = 4.85f - static_cast<float>(i + 1) * (3.10f / 11.0f);
            addCellBox(-16.60f, 0.50f, z0, -14.60f, stepTopY, z1);
        }
        addCellBox(-16.62f, 0.50f, 1.75f, -16.48f, 0.50f + c.floorHeight + 0.90f, 4.85f);
        addCellBox(-14.72f, 0.50f, 1.75f, -14.58f, 0.50f + c.floorHeight + 0.90f, 4.85f);

        for (int f = 1; f < c.floors; ++f) {
            const float yLo = 0.50f + static_cast<float>(f) * c.floorHeight;
            const float yHi = 0.50f + static_cast<float>(f + 1) * c.floorHeight;
            const bool forwardEast = (f % 2) == 1;
            const float zMinS = forwardEast ? 1.80f : 3.85f;
            const float zMaxS = forwardEast ? 3.70f : 5.75f;
            for (int i = 0; i < 11; ++i) {
                const float stepTop = yLo + static_cast<float>(i + 1) * (c.floorHeight / 11.0f);
                const float x0 = forwardEast ? (12.50f + static_cast<float>(i) * (4.40f / 11.0f))
                                             : (16.90f - static_cast<float>(i + 1) * (4.40f / 11.0f));
                const float x1 = forwardEast ? (12.50f + static_cast<float>(i + 1) * (4.40f / 11.0f))
                                             : (16.90f - static_cast<float>(i) * (4.40f / 11.0f));
                addCellBox(x0, yLo, zMinS, x1, stepTop, zMaxS);
            }
            addCellBox(12.50f, yLo, zMinS - 0.05f, 16.90f, yHi + 0.90f, zMinS + 0.05f);
            addCellBox(12.50f, yLo, zMaxS - 0.05f, 16.90f, yHi + 0.90f, zMaxS + 0.05f);
        }

        // Dynamic Exercise Yard, Protected Corridors, Water Towers, Checkpoint, and Patrol Bay colliders.
        const float yx0 = layout_.yardMinX, yx1 = layout_.yardMaxX;
        const float yz0 = layout_.yardMinZ, yz1 = layout_.yardMaxZ;
        const float cellFrontZ = layout_.cellblock.z + chd;
        const float chuteX0 = yx0 + 1.10f, chuteX1 = yx0 + 3.30f;

        ctx.addCollider({yx0 - 0.15f, 0.0f, yz0 - 0.15f}, {chuteX0, 3.4f, yz0 + 0.15f});
        ctx.addCollider({chuteX1, 0.0f, yz0 - 0.15f}, {yx1 + 0.15f, 3.4f, yz0 + 0.15f});
        ctx.addCollider({yx1 - 0.15f, 0.0f, yz0}, {yx1 + 0.15f, 3.4f, yz1 + 0.15f});
        ctx.addCollider({yx0 - 0.15f, 0.0f, yz1 - 0.15f}, {yx1 + 0.15f, 3.4f, yz1 + 0.15f});
        ctx.addCollider({yx0 - 0.15f, 0.0f, yz0}, {yx0 + 0.15f, 3.4f, yz1});
        ctx.addCollider({chuteX0 - 0.15f, 0.0f, cellFrontZ}, {chuteX0 + 0.15f, 3.4f, yz0});
        ctx.addCollider({chuteX1 - 0.15f, 0.0f, cellFrontZ}, {chuteX1 + 0.15f, 3.4f, yz0});
        ctx.addCollider({chuteX0 + 0.15f, 0.0f, cellFrontZ + 0.10f}, {chuteX1 - 0.15f, 0.26f, cellFrontZ + 1.45f});

        // Prisoner Visitation Caged Corridor colliders (plot-adaptive).
        const float nTop = cellFrontZ + 0.50f, nBot = cellFrontZ + 2.40f;
        const float wOut = -(layout_.halfW - 2.00f), wIn = wOut + 1.80f;
        const float aN = layout_.adminBuilding.z - 7.05f, aS = layout_.adminBuilding.z - 5.25f;
        const float aW = layout_.adminBuilding.x - 5.50f;
        ctx.addCollider({-13.95f, 0.0f, cellFrontZ}, {-13.65f, 3.4f, nTop + 0.15f});
        ctx.addCollider({wOut - 0.15f, 0.0f, nTop - 0.15f}, {-13.65f, 3.4f, nTop + 0.15f});
        ctx.addCollider({wOut - 0.15f, 0.0f, nTop - 0.15f}, {wOut + 0.15f, 3.4f, aS + 0.15f});
        ctx.addCollider({wOut - 0.15f, 0.0f, aS - 0.15f}, {aW, 3.4f, aS + 0.15f});
        ctx.addCollider({-11.75f, 0.0f, cellFrontZ}, {-11.45f, 3.4f, nBot + 0.15f});
        ctx.addCollider({wIn - 0.15f, 0.0f, nBot - 0.15f}, {-11.45f, 3.4f, nBot + 0.15f});
        ctx.addCollider({wIn - 0.15f, 0.0f, nBot - 0.15f}, {wIn + 0.15f, 3.4f, aN + 0.15f});
        ctx.addCollider({wIn - 0.15f, 0.0f, aN - 0.15f}, {aW, 3.4f, aN + 0.15f});
        ctx.addCollider({-13.65f, 0.0f, cellFrontZ + 0.10f}, {-11.75f, 0.26f, cellFrontZ + 1.45f});
        ctx.addCollider({aW - 1.30f, 0.0f, aN + 0.10f}, {aW, 0.30f, aS - 0.10f});

        // Exercise Yard Basketball, Bleachers, Gym & Payphone colliders (plot-adaptive).
        const float courtX = 0.5f * (yx0 + yx1) + 4.30f, courtZ = yz0 + 14.0f;
        ctx.addCollider({courtX - 0.5f, 0.0f, courtZ - 12.3f}, {courtX + 0.5f, 4.0f, courtZ - 11.3f});
        ctx.addCollider({courtX - 0.5f, 0.0f, courtZ + 11.3f}, {courtX + 0.5f, 4.0f, courtZ + 12.3f});
        ctx.addCollider({yx0 + 4.9f, 0.0f, courtZ - 8.3f}, {yx0 + 6.5f, 1.5f, courtZ - 2.7f});
        ctx.addCollider({yx0 + 4.9f, 0.0f, courtZ + 2.2f}, {yx0 + 6.5f, 1.5f, courtZ + 7.8f});
        ctx.addCollider({yx0 + 2.8f, 0.0f, yz1 - 4.8f}, {yx0 + 9.2f, 1.5f, yz1 - 3.2f});
        const float gymX = courtX + 2.0f, gymZ = yz1 - 9.5f;
        ctx.addCollider({gymX - 3.6f, 0.0f, gymZ + 2.5f}, {gymX - 0.4f, 2.6f, gymZ + 4.6f});
        ctx.addCollider({gymX - 2.9f, 0.0f, gymZ - 3.4f}, {gymX - 1.5f, 1.5f, gymZ - 1.8f});
        ctx.addCollider({gymX + 1.1f, 0.0f, gymZ - 3.4f}, {gymX + 2.5f, 1.5f, gymZ - 1.8f});
        ctx.addCollider({gymX + 1.7f, 0.0f, gymZ + 1.5f}, {gymX + 2.7f, 1.2f, gymZ + 3.4f});
        ctx.addCollider({yx0 + 0.5f, 0.0f, yz1 - 18.1f}, {yx0 + 1.3f, 2.05f, yz1 - 11.5f});

        // Sheared Waiting Shelter + Central Security Checkpoint Pillars/Side Rails + Armored Transport Van!
        ctx.addCollider({layout_.shelterX - 1.1f, 0.0f, layout_.shelterZ - 1.8f},
                        {layout_.shelterX + 1.1f, 2.8f, layout_.shelterZ + 1.8f});
        ctx.addCollider({-4.4f, 0.0f, layout_.checkpointZ - 0.35f}, {-1.65f, 3.0f, layout_.checkpointZ + 0.35f});
        ctx.addCollider({1.65f, 0.0f, layout_.checkpointZ - 0.35f}, {4.4f, 3.0f, layout_.checkpointZ + 0.35f});
        ctx.addCollider({layout_.patrolBayX - 2.9f, 0.0f, layout_.patrolBayZ - 1.2f},
                        {layout_.patrolBayX + 2.8f, 2.7f, layout_.patrolBayZ + 1.2f});

        // Tree trunk colliders + security lamp pole colliders.
        for (const TreeSpec& t : layout_.trees) {
            ctx.addCollider({t.x - 0.30f * t.scale, 0.0f, t.z - 0.30f * t.scale},
                            {t.x + 0.30f * t.scale, 3.0f * t.scale, t.z + 0.30f * t.scale});
        }
        for (const SecurityLampSpec& l : layout_.securityLamps) {
            ctx.addCollider({l.x - 0.25f, 0.0f, l.z - 0.25f}, {l.x + 0.25f, 7.0f, l.z + 0.25f});
        }
    }

    PrisonLayout layout_;
    GLuint staticDisplayList_ = 0;
};

}  // namespace team24

CITYLAB_REGISTER_ZONE(team24::PrisonZone);
