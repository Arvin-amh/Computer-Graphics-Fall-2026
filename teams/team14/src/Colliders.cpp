// Solid parts for the walking visitor, from the same layout data as the
// drawing: moving a structure in the layout moves its colliders too.

#include "Structures.h"

namespace team14 {

using namespace citylab;
using namespace dims;

namespace {

// A box given in a structure's frame becomes the plot-space box that holds
// its eight turned corners.
void addPlaced(Context& ctx, const Placement& place, const glm::vec3& lo, const glm::vec3& hi) {
    const glm::mat4 m = glm::scale(
        glm::rotate(glm::translate(glm::mat4(1.0f), place.position), glm::radians(place.yawDeg), {0.0f, 1.0f, 0.0f}),
        place.scale);
    glm::vec3 mn(1e9f), mx(-1e9f);
    for (int i = 0; i < 8; ++i) {
        const glm::vec3 c{i & 1 ? hi.x : lo.x, i & 2 ? hi.y : lo.y, i & 4 ? hi.z : lo.z};
        const glm::vec3 w = glm::vec3(m * glm::vec4(c, 1.0f));
        mn = glm::min(mn, w);
        mx = glm::max(mx, w);
    }
    ctx.addCollider(mn, mx);
}

void addHallColliders(Context& ctx, const Placement& hall) {
    const float hw = kHallWidth * 0.5f, hd = kHallDepth * 0.5f, top = kPodiumHeight + kWallHeight;
    const float poolBack = kIndoorPoolZ - kIndoorPoolWidth * 0.5f, poolFront = kIndoorPoolZ + kIndoorPoolWidth * 0.5f;
    const float poolSide = kIndoorPoolLength * 0.5f;
    // The entrance steps, each a box the visitor can step onto.
    const float stairFront = hd + kEntranceSteps * kEntranceStepDepth;
    for (int i = 0; i < kEntranceSteps; ++i) {
        const float z1 = stairFront - kEntranceStepDepth * static_cast<float>(i);
        addPlaced(ctx, hall, {-kEntranceWidth * 0.5f, 0.0f, z1 - kEntranceStepDepth},
                  {kEntranceWidth * 0.5f, kEntranceStepHeight * static_cast<float>(i + 1), z1});
    }
    // The podium around the pool: the floor the visitor walks on inside.
    addPlaced(ctx, hall, {-hw, 0.0f, poolFront}, {hw, kPodiumHeight, hd});
    addPlaced(ctx, hall, {-hw, 0.0f, -hd}, {hw, kPodiumHeight, poolBack});
    addPlaced(ctx, hall, {-hw, 0.0f, poolBack}, {-poolSide, kPodiumHeight, poolFront});
    addPlaced(ctx, hall, {poolSide, 0.0f, poolBack}, {hw, kPodiumHeight, poolFront});
    // Walls; the front one leaves the doorway (two façade bays) open.
    const float t = kWallThickness, door = kHallWidth / 10.0f;
    addPlaced(ctx, hall, {-hw, 0.0f, -hd}, {-hw + t, top, hd});
    addPlaced(ctx, hall, {hw - t, 0.0f, -hd}, {hw, top, hd});
    addPlaced(ctx, hall, {-hw, 0.0f, -hd}, {hw, top, -hd + t});
    addPlaced(ctx, hall, {-hw, 0.0f, hd - t}, {-door, top, hd});
    addPlaced(ctx, hall, {door, 0.0f, hd - t}, {hw, top, hd});
}

}  // namespace

void addSiteColliders(Context& ctx, const SiteLayout& site) {
    addHallColliders(ctx, site.hall);

    const float lw = kLockerWidth * 0.5f, ld = kLockerDepth * 0.5f;
    addPlaced(ctx, site.locker, {-lw, 0.0f, -ld}, {lw, 2.0f * kStorey + 0.6f, ld});

    const float kw = kKioskWidth * 0.5f, kd = kKioskDepth * 0.5f;
    addPlaced(ctx, site.kiosk, {-kw, 0.0f, -kd}, {kw, kKioskHeight, kd});

    // Slide tower: the four columns, the stair base and the first flight.
    const float s = kSlideTowerSize * 0.5f - 0.2f;
    for (int i = 0; i < 4; ++i) {
        const glm::vec3 c{i % 2 ? s : -s, 0.0f, i / 2 ? s : -s};
        addPlaced(ctx, site.slideTower, c - glm::vec3{0.2f, 0.0f, 0.2f}, c + glm::vec3{0.2f, kSlideTopDeck, 0.2f});
    }
    const float stairX = kSlideTowerSize * 0.5f + 0.7f;
    addPlaced(ctx, site.slideTower, {-stairX - 0.6f, 0.0f, -kSlideTowerSize * 0.5f},
              {-stairX + 0.6f, kSlideTopDeck * 0.5f, kSlideTowerSize * 0.5f});

    // Diving tower pylons.
    const float px = kDivingTowerWidth * 0.5f, pd = kDivingTowerDepth * 0.5f;
    addPlaced(ctx, site.divingTower, {-px, 0.0f, -pd}, {-px + 0.8f, kDivingTopHeight, pd});
    addPlaced(ctx, site.divingTower, {px - 0.8f, 0.0f, -pd}, {px, kDivingTopHeight, pd});

    addPlaced(ctx, site.pumpHouse, {-4.0f, 0.0f, -3.0f}, {4.0f, 3.5f, 3.0f});
    addPlaced(ctx, site.fountain, {-2.8f, 0.0f, -2.8f}, {2.8f, 0.6f, 2.8f});
    addPlaced(ctx, site.waveSign, {-1.1f, 0.0f, -0.5f}, {1.1f, 2.0f, 0.5f});
}

}  // namespace team14
