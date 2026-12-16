#include "Layout.h"

#include "Fixtures.h"
#include "Palette.h"

namespace team23 {

namespace {

// Sizes that do not depend on the plot.
constexpr float kEdgeMargin = 2.0f;      // free strip inside the fence
constexpr float kRoadHalfWidth = 5.0f;   // the main road is as wide as the gate
constexpr float kYardFrontZ = 8.0f;      // where the main road opens into the truck yard
constexpr float kStallWidth = 2.6f;      // car parking stall
constexpr float kTruckStallPitch = 5.0f;

void addStallLines(Layout& l, float x0, int stalls, float pitch, float z0, float z1, bool yellow) {
    auto& lines = yellow ? l.yellowLines : l.whiteLines;
    for (int i = 0; i <= stalls; ++i) {
        const float x = x0 + pitch * static_cast<float>(i);
        lines.push_back({x - 0.06f, z0, x + 0.06f, z1});
    }
}

}  // namespace

float bayCenterX(const Warehouse& w, int i) {
    const float first = -0.5f * w.bayPitch * static_cast<float>(w.bays.size() - 1);
    return first + w.bayPitch * static_cast<float>(i);
}

Layout makeLayout(const citylab::PlotInfo& plot) {
    Layout l;
    const float hw = plot.width * 0.5f, hd = plot.depth * 0.5f;
    l.halfWidth = hw;
    l.halfDepth = hd;
    const float left = -hw + kEdgeMargin, right = hw - kEdgeMargin;
    const float back = -hd + kEdgeMargin, front = hd;

    // ---- the warehouse at the back, docks facing the street (+z) ----
    Warehouse& w = l.warehouse;
    const float warehouseRight = 14.0f;
    const float warehouseFront = -20.0f;
    w.width = warehouseRight - left;
    w.depth = warehouseFront - back;
    w.position = {0.5f * (left + warehouseRight), 0.0f, 0.5f * (back + warehouseFront)};
    w.wallHeight = 10.0f;
    w.platformDepth = 2.5f;
    w.platformHeight = 1.2f;
    w.bayPitch = 8.5f;
    // Bays 2 and 5 are free: their lips hang down in front of the dock.
    w.bays = {{true, -5.0f}, {true, -5.0f}, {false, 70.0f}, {true, -5.0f}, {true, -5.0f}, {false, 70.0f}};
    const float dockEdgeZ = warehouseFront + w.platformDepth;

    // ---- ground areas ----
    l.mainRoad = {-kRoadHalfWidth, kYardFrontZ, kRoadHalfWidth, front};
    l.truckYard = {left, dockEdgeZ, 17.0f, kYardFrontZ};
    l.containerYard = {17.0f, back, right, 4.0f};
    l.truckParking = {kRoadHalfWidth, kYardFrontZ, right, 28.0f};
    l.officePlaza = {left - 1.0f, 29.0f, -kRoadHalfWidth, 32.0f};
    l.visitorParking = {left - 1.0f, 32.0f, -7.5f, 48.5f};
    l.sidewalk = {-7.5f, 32.0f, -kRoadHalfWidth, front - 0.5f};
    l.gateIsland = {6.0f, 38.0f, 12.0f, 47.0f};
    l.lawnPath = {12.0f, 33.5f, right, 35.5f};
    l.towerPlaza = {right - 15.0f, 37.0f, right - 5.0f, 45.0f};

    // ---- the office block between the yard and the visitor car park ----
    Office& o = l.office;
    o.width = -12.0f - (left + 1.0f);
    o.depth = 16.0f;
    o.position = {0.5f * (left + 1.0f - 12.0f), 0.0f, 21.0f};
    o.floors = 3;
    o.floorHeight = 3.6f;
    o.doorX = 0.5f * o.width - 6.0f;  // near the road side of the façade
    o.doorOpenDegrees = 55.0f;

    // ---- the gatehouse on the island right of the inbound lane ----
    l.gatehouse.position = {l.gateIsland.centerX(), 0.0f, l.gateIsland.centerZ()};
    l.gatehouse.barrierOpenDegrees = 80.0f;

    // ---- the container yard and its gantry crane (the landmark) ----
    GantryCrane& c = l.crane;
    c.position = {l.containerYard.centerX(), 0.0f, -26.5f};
    c.span = 17.0f;
    c.legSpacing = 7.0f;
    c.height = 15.0f;
    c.trolleyX = 0.0f;
    c.spreaderY = 9.0f;
    c.containerColour = 3;

    // Three lanes under the crane, three rows of 40 ft stacks.
    const float laneX[] = {-5.5f, 0.0f, 5.5f};
    const float rowZ[] = {-41.0f, -26.5f, -12.0f};
    const int stackHeight[3][3] = {{3, 2, 3}, {2, 1, 2}, {1, 3, 2}};
    int colour = 0;
    for (int row = 0; row < 3; ++row) {
        for (int lane = 0; lane < 3; ++lane) {
            for (int tier = 0; tier < stackHeight[row][lane]; ++tier) {
                l.containers.push_back({c.position.x + laneX[lane], rowZ[row], tier, 0.0f, kContainer40ft,
                                        colour++ % palette::kContainerColours});
            }
        }
    }
    // Loose 20 ft boxes at the front of the yard, turned across it.
    l.containers.push_back({c.position.x - 4.0f, -1.0f, 0, 90.0f, kContainer20ft, 1});
    l.containers.push_back({c.position.x + 4.0f, -1.0f, 0, 90.0f, kContainer20ft, 0});
    l.containers.push_back({c.position.x + 4.0f, -1.0f, 1, 84.0f, kContainer20ft, 5});

    // ---- trucks: four at the docks, one turning in the yard, three parked ----
    for (int i = 0; i < static_cast<int>(w.bays.size()); ++i) {
        if (w.bays[i].truckDocked) {
            l.trucks.push_back({w.position.x + bayCenterX(w, i), dockEdgeZ + 0.05f, 0.0f, i % 3});
        }
    }
    l.trucks.push_back({-14.0f, 3.5f, 90.0f, 1});
    const float firstTruckStall = kRoadHalfWidth + 5.5f;
    addStallLines(l, firstTruckStall, 5, kTruckStallPitch, kYardFrontZ + 1.0f, 27.0f, true);
    for (int stall : {0, 2, 3}) {
        const float x = firstTruckStall + kTruckStallPitch * (static_cast<float>(stall) + 0.5f);
        l.trucks.push_back({x, kYardFrontZ + 1.5f, 0.0f, stall});
    }

    // ---- visitor car park: two rows facing the aisle ----
    const float stallsX0 = left - 0.5f;
    addStallLines(l, stallsX0, 9, kStallWidth, 32.5f, 37.5f, false);
    addStallLines(l, stallsX0, 9, kStallWidth, 43.5f, 48.5f, false);
    auto stallX = [&](int i) { return stallsX0 + kStallWidth * (static_cast<float>(i) + 0.5f); };
    const int rowA[] = {0, 1, 4, 6, 7};
    const int rowB[] = {1, 2, 5, 8};
    int carColour = 0;
    for (int i : rowA) l.cars.push_back({stallX(i), 35.0f, 180.0f, carColour++ % palette::kCarColours});
    for (int i : rowB) l.cars.push_back({stallX(i), 46.0f, 0.0f, carColour++ % palette::kCarColours});

    // ---- painted guide lines ----
    for (int i = 0; i < static_cast<int>(w.bays.size()); ++i) {  // truck guides in front of each dock
        const float x = w.position.x + bayCenterX(w, i);
        for (int side = -1; side <= 1; side += 2) {
            const float lx = x + side * 2.0f;
            l.yellowLines.push_back({lx - 0.07f, dockEdgeZ + 0.3f, lx + 0.07f, dockEdgeZ + 12.0f});
        }
    }
    for (float z = kYardFrontZ + 1.0f; z < front - 3.0f; z += 6.0f) {  // dashed centre line
        l.whiteLines.push_back({-0.08f, z, 0.08f, z + 3.0f});
    }
    l.whiteLines.push_back({0.1f, 45.2f, kRoadHalfWidth - 0.1f, 45.6f});  // stop line before the barrier
    for (int i = 0; i < 6; ++i) {                                         // zebra crossing on the sidewalk
        const float z = 38.0f + i * 0.95f;
        l.whiteLines.push_back({l.sidewalk.x0 + 0.1f, z, l.sidewalk.x1 - 0.1f, z + 0.5f});
    }

    // ---- reused objects placed by rules ----
    for (int i = 0; i < 5; ++i) {  // a row of trees between the yard and the office
        const float s = 0.85f + 0.08f * static_cast<float>(i % 3);
        l.trees.push_back({left + 3.0f + 6.2f * i, 0.0f, 10.8f, 37.0f * i, s});
    }
    for (int i = 0; i < 5; ++i) {  // a row of trees along the front lawn
        const float s = 1.1f - 0.07f * static_cast<float>(i % 2);
        l.trees.push_back({15.0f + 5.5f * i, 0.0f, 47.3f, 61.0f * i, s});
    }
    l.trees.push_back({right - 2.0f, 0.0f, 39.0f, 15.0f, 0.9f});
    l.trees.push_back({-9.5f, 0.0f, 15.0f, 200.0f, 1.0f});

    l.floodlights = {
        {left + 0.5f, 0.0f, 6.0f, 180.0f, 1.0f},  // yard, west
        {-20.0f, 0.0f, 6.6f, 180.0f, 1.0f},       // yard, middle
        {6.5f, 0.0f, 4.0f, 200.0f, 1.0f},         // yard, east of the road
        {16.0f, 0.0f, -6.0f, 120.0f, 1.0f},       // between the yards
        {right - 1.5f, 0.0f, 2.0f, 210.0f, 1.0f}, // container yard
        {6.5f, 0.0f, 31.0f, 160.0f, 1.0f},        // truck park
        {-9.0f, 0.0f, 22.0f, 150.0f, 1.0f},       // beside the office
    };

    // Pallets waiting on the free docks and beside the ramp.
    const float platformTop = w.platformHeight;
    for (int i = 0; i < static_cast<int>(w.bays.size()); ++i) {
        if (w.bays[i].truckDocked) continue;
        const float x = w.position.x + bayCenterX(w, i);
        l.pallets.push_back({x - 2.8f, platformTop, warehouseFront + 1.3f, 0.0f, 1.0f});
        l.pallets.push_back({x + 2.8f, platformTop, warehouseFront + 1.3f, 8.0f, 1.0f});
    }
    for (int i = 0; i < 3; ++i) {
        l.pallets.push_back({15.6f, 0.0f, -14.0f + 1.6f * i, 90.0f + 6.0f * i, 1.0f});
    }

    l.benches = {
        {-30.0f, 0.12f, 30.6f, 180.0f, 1.0f}, {-24.0f, 0.12f, 30.6f, 180.0f, 1.0f},
        {20.0f, 0.0f, 36.6f, 180.0f, 1.0f},   {right - 4.0f, 0.0f, 36.6f, 180.0f, 1.0f},
    };
    l.flowerBeds = {
        {o.position.x + o.doorX - 4.0f, 0.12f, 30.4f, 0.0f, 1.0f},
        {o.position.x + o.doorX + 4.0f, 0.12f, 30.4f, 0.0f, 1.0f},
        {l.gateIsland.centerX(), 0.15f, l.gateIsland.z1 - 1.2f, 0.0f, 1.0f},
    };

    l.waterTower.position = {l.towerPlaza.centerX(), 0.0f, l.towerPlaza.centerZ()};
    l.waterTower.legHeight = 10.0f;
    return l;
}

}  // namespace team23
