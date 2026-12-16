#include <cmath>

#include "Buildings.h"
#include "Dimensions.h"
#include "TowerPlan.h"

namespace team09 {
namespace {

using namespace dim;

// Boxes given in a building's own frame: x and z ranges, then the heights.
struct Builder {
    citylab::Context& ctx;
    Spot origin;
    void box(float x0, float x1, float z0, float z1, float y0, float y1) const {
        ctx.addCollider({origin.x + x0, y0, origin.z + z0}, {origin.x + x1, y1, origin.z + z1});
    }
    // A thin wall along x (or along z) between two ends.
    void alongX(float x0, float x1, float z, float y0, float y1) const { box(x0, x1, z - 0.1f, z + 0.1f, y0, y1); }
    void alongZ(float z0, float z1, float x, float y0, float y1) const { box(x - 0.1f, x + 0.1f, z0, z1, y0, y1); }
};

void tower(const Builder& b) {
    const float w = kTowerHalfW, d = kTowerHalfD, top = kRoofY;
    // Outer walls. Front and back are one box each over all storeys .
    b.box(-w, w, -d, -kInnerD, 0.0f, top);                                      // back
    b.alongX(-w, -2.1f, d, 0.0f, kLobbyHeight);                                 // lobby glass front
    b.alongX(2.1f, w, d, 0.0f, kLobbyHeight);
    b.box(-w, w, kInnerD, d, kLobbyHeight, top);                                // guest floor fronts
    for (float side : {-1.0f, 1.0f}) {
        b.alongZ(-d, d, side * (w - 0.2f), 0.0f, kLobbyHeight);                 // lobby ends
        for (float x : {3.6f, 7.8f})                                            // canopy columns
            b.box(side * x - 0.3f, side * x + 0.3f, d + 6.9f, d + 7.5f, 0.0f, 4.2f);
    }
    for (int f = 0; f < kFloors; ++f) {                                         // end walls, per width
        if (f > 0 && kBays[f] == kBays[f - 1]) continue;
        int last = f;
        while (last + 1 < kFloors && kBays[last + 1] == kBays[f]) ++last;
        const float hw = floorHalfW(f);
        for (float side : {-1.0f, 1.0f})
            b.box(side > 0 ? hw - kEndWall : -hw, side > 0 ? hw : -hw + kEndWall, -d, d, floorY(f), floorY(last + 1));
    }

    // Lobby furniture: reception desk, two lounges (two sofas each), four columns.
    b.box(-5.5f, 1.5f, -5.1f, -4.1f, 0.0f, 1.2f);
    for (float x : {-11.0f, 11.0f}) {
        b.box(x - 2.2f, x + 2.2f, -0.9f, 0.5f, 0.0f, 1.2f);
        b.box(x - 2.2f, x + 2.2f, 3.9f, 5.3f, 0.0f, 1.2f);
    }
    for (const Spot c : {Spot{-6.0f, 5.0f}, Spot{6.0f, 5.0f}, Spot{-9.5f, -3.5f}, Spot{9.5f, -3.5f}})
        b.box(c.x - 0.4f, c.x + 0.4f, c.z - 0.4f, c.z + 0.4f, 0.0f, kLobbyHeight);

    // Stair core: walls, a rail between the flights, then each step and landing.
    b.box(kCoreX0, kCoreX0 + kCoreWall, -kInnerD, -kCorridorHalf, 0.0f, top);
    b.box(kCoreX1 - kCoreWall, kCoreX1, -kInnerD, -kCorridorHalf, 0.0f, floorY(kFloors - 1));
    b.box(kLaneA1, kLaneB0, kFlightZ1, kFlightZ0, 0.0f, top);
    for (int k = 0; k < kStairStoreys; ++k) {
        const float y0 = k * kFloorHeight, half = y0 + kFloorHeight * 0.5f;
        for (int i = 0; i < kTreads; ++i) {
            const float a = y0 + (i + 1) * kRise, c = half + (i + 1) * kRise;
            b.box(kLaneA0, kLaneA1, kFlightZ0 - (i + 1) * kRun, kFlightZ0 - i * kRun, a - 0.6f, a);  // flight 1
            b.box(kLaneB0, kLaneB1, kFlightZ1 + i * kRun, kFlightZ1 + (i + 1) * kRun, c - 0.6f, c);  // flight 2
        }
        b.box(kLaneA0, kLaneB1, -kInnerD, kFlightZ1, half - kSlab, half);       // back landing
    }
    b.box(kLaneA0, kLaneB1, kFlightZ0, -kCorridorHalf, kFloorHeight - kSlab, kFloorHeight);  // lobby mid landing
    b.alongX(kLaneA0, kLaneB1, -kCorridorHalf - 0.05f, kFloorHeight, kFloorHeight + 1.1f);   // its guard
    const float topFloor = floorY(kFloors - 1);
    b.alongX(kLaneA0, kLaneA1, kFlightZ0 - 0.03f, topFloor, topFloor + 1.1f);   // guard on the top floor

    // Guest floors: the slab (open over the flights), corridor walls and partitions.
    for (int f = 0; f < kFloors; ++f) {
        const FloorPlan plan = floorPlan(f);
        const float y = floorY(f), up = y + kFloorHeight - kSlab, hw = plan.halfW;
        b.box(-hw, hw, kFlightZ0, d, y - kSlab, y);
        b.box(-hw, kCoreX0, -d, kFlightZ0, y - kSlab, y);
        if (kCoreX1 < hw) b.box(kCoreX1, hw, -d, kFlightZ0, y - kSlab, y);
        for (bool front : {true, false}) {
            Span pieces[FloorPlan::kMax + 2];
            const int n = corridorWall(plan, front, pieces);
            for (int i = 0; i < n; ++i)
                b.alongX(pieces[i].x0, pieces[i].x1, front ? kCorridorHalf : -kCorridorHalf, y, up);
        }
        for (int i = 0; i < plan.count; ++i) {
            const Room& r = plan.rooms[i];
            const float z0 = r.front ? kCorridorHalf : -kInnerD, z1 = r.front ? kInnerD : -kCorridorHalf;
            if (r.x0 > -hw + 0.1f && !(!r.front && std::fabs(r.x0 - kCoreX1) < 0.01f))
                b.alongZ(z0, z1, r.x0, y, up);                                  // partition
            if (r.service) continue;
            // The bed, against the room's right wall (seen from its window).
            const float hb = r.width() * 0.5f - 0.15f, bx0 = hb - 2.25f, bx1 = hb, bz0 = -0.6f, bz1 = 1.4f;
            const float zc = r.front ? kInnerD - (kInnerD - kCorridorHalf) * 0.5f : -(kInnerD - (kInnerD - kCorridorHalf) * 0.5f);
            if (r.front) b.box(r.centre() + bx0, r.centre() + bx1, zc + bz0, zc + bz1, y, y + 0.7f);
            else b.box(r.centre() - bx1, r.centre() - bx0, zc - bz1, zc - bz0, y, y + 0.7f);
        }
    }
}

void restaurant(const Builder& b) {
    const float w = kRestHalfW, d = kRestHalfD, h = kRestHeight;
    b.alongX(-w, w, -d + 0.15f, 0.0f, h);
    b.alongZ(-d, d, -w + 0.15f, 0.0f, h);
    b.alongZ(-d, d, w, 0.0f, h);
    b.alongX(-w, -1.55f, d, 0.0f, h);
    b.alongX(1.55f, w, d, 0.0f, h);
    b.alongX(-w, -6.8f, kKitchenZ, 0.0f, h);   // kitchen partition, door at x = -6
    b.alongX(-5.2f, w, kKitchenZ, 0.0f, h);
    b.box(-2.0f, 5.0f, kKitchenZ + 0.4f, kKitchenZ + 1.2f, 0.0f, 1.1f);  // bar
    b.box(-2.5f, 4.5f, -d + 0.3f, -d + 1.2f, 0.0f, 1.1f);                // stove counter
    const Spot tables[] = {{-6.4f, 4.8f}, {-6.4f, 0.8f}, {-3.0f, 2.8f}, {3.0f, 2.8f}, {6.4f, 4.8f}, {6.4f, 0.8f}};
    for (const Spot& t : tables) b.box(t.x - 0.6f, t.x + 0.6f, t.z - 0.6f, t.z + 0.6f, 0.0f, 0.8f);
    b.box(-9.4f, -8.8f, d + 0.5f, d + 8.5f, 0.0f, 1.1f);                 // terrace planter

}

void spa(const Builder& b) {
    const float w = kSpaHalfW, d = kSpaHalfD, h = kSpaHeight;
    b.alongX(-w, w, -d + 0.15f, 0.0f, h);
    b.alongZ(-d, d, -w + 0.15f, 0.0f, h);
    b.alongZ(-d, d, w - 0.15f, 0.0f, h);
    b.alongX(-w, -1.55f, d, 0.0f, h);
    b.alongX(1.55f, w, d, 0.0f, h);
    b.alongZ(-d, 1.85f, 0.0f, 0.0f, h);                 // divider
    b.box(-8.6f, -4.8f, -4.6f, -2.2f, 0.0f, 2.7f);      // sauna
    b.box(-3.9f, -0.9f, -4.3f, -1.3f, 0.0f, 0.65f);     // hot tub
    for (int i = 0; i < 3; ++i) b.box(-7.7f + i * 2.4f, -6.7f + i * 2.4f, -0.25f, 1.85f, 0.0f, 0.8f);
    b.box(1.5f, 4.5f, -4.3f, -3.7f, 0.0f, 0.7f);        // dumbbell rack
    b.box(1.8f, 4.1f, 0.7f, 2.5f, 0.0f, 1.2f);          // treadmills
    b.box(5.5f, 7.4f, 1.0f, 2.2f, 0.0f, 1.2f);          // bikes
}

void poolArea(citylab::Context& ctx, const HotelLayout& L) {
    const Area& pool = L.pool;
    const Builder b{ctx, {pool.x, pool.z}};
    const float hw = pool.w * 0.5f, hd = pool.d * 0.5f;
    b.box(-hw - 0.4f, hw + 0.4f, -hd - 0.4f, hd + 0.4f, 0.0f, 1.0f);   // no walking on water
    b.box(-0.8f, 0.8f, -hd - 2.8f, -hd, 0.0f, 1.1f);                   // diving platform
    for (const Spot& stand : {L.towelBooth, L.iceCream})
        ctx.addCollider({stand.x - 1.7f, 0.0f, stand.z - 1.2f}, {stand.x + 1.7f, 2.9f, stand.z + 1.2f});
}

} 

void addBuildingColliders(citylab::Context& ctx, const HotelLayout& L) {
    tower({ctx, L.tower});
    restaurant({ctx, L.restaurant});
    spa({ctx, L.spa});
    poolArea(ctx, L);
}

} 
