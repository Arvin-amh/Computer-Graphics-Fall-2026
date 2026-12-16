// The three outdoor pools, dug into the ground: the leisure pool, the
// diving pool (4.5 m deep) and the splash pool at the foot of the slide.
// The city lays no ground here, so each pool draws its own floor and walls.

#include "Primitives.h"
#include "Structures.h"

namespace team14 {

using namespace citylab;

namespace {

constexpr float kWallThickness = 0.2f;
constexpr float kWaterBelowEdge = 0.25f;
constexpr float kCopingWidth = 0.35f, kCopingHeight = 0.06f;

// A pool ladder hanging over the edge: two rails bent over the coping, and rungs into the water.
void poolLadder(float depthIntoWater) {
    glPushMatrix();
    glTranslatef(0.0f, -depthIntoWater, 0.0f);
    setColor(palette::kSteel);
    ladder(depthIntoWater + 0.9f, 0.5f);
    glPopMatrix();
    for (int side = -1; side <= 1; side += 2) {  // the handrails curve back onto the deck
        blockAt({0.25f * static_cast<float>(side), 0.85f, -0.3f}, 0.05f, 0.05f, 0.6f);
        blockAt({0.25f * static_cast<float>(side), 0.0f, -0.6f}, 0.05f, 0.9f, 0.05f);
    }
}

void drawSunkenPool(const PoolSpec& pool) {
    const float hl = pool.length * 0.5f, hw = pool.width * 0.5f, depth = pool.depth;
    glPushMatrix();
    glTranslatef(pool.center.x, 0.0f, pool.center.z);

    setColor(palette::kPoolTile);
    patch(-hl, -hw, hl, hw, -depth);  // floor
    // Four walls just outside the opening, from the floor up to the ground.
    blockAt({0.0f, -depth, hw + kWallThickness * 0.5f}, pool.length + 2.0f * kWallThickness, depth, kWallThickness);
    blockAt({0.0f, -depth, -hw - kWallThickness * 0.5f}, pool.length + 2.0f * kWallThickness, depth, kWallThickness);
    blockAt({hl + kWallThickness * 0.5f, -depth, 0.0f}, kWallThickness, depth, pool.width);
    blockAt({-hl - kWallThickness * 0.5f, -depth, 0.0f}, kWallThickness, depth, pool.width);

    // A dark stripe band along the floor, the length of the pool.
    setColor(palette::kLaneLine);
    patch(-hl + 1.0f, -0.15f, hl - 1.0f, 0.15f, -depth + 0.01f);

    // White stone coping around the edge.
    setColor(palette::kCoping);
    blockAt({0.0f, 0.0f, hw + kCopingWidth * 0.5f}, pool.length + 2.0f * kCopingWidth, kCopingHeight, kCopingWidth);
    blockAt({0.0f, 0.0f, -hw - kCopingWidth * 0.5f}, pool.length + 2.0f * kCopingWidth, kCopingHeight, kCopingWidth);
    blockAt({hl + kCopingWidth * 0.5f, 0.0f, 0.0f}, kCopingWidth, kCopingHeight, pool.width);
    blockAt({-hl - kCopingWidth * 0.5f, 0.0f, 0.0f}, kCopingWidth, kCopingHeight, pool.width);

    // Ladders on the two long sides, turned to face the water.
    const float ladderX[] = {-hl + 1.5f, hl - 1.5f};
    for (int i = 0; i < 2; ++i) {
        glPushMatrix();
        glTranslatef(ladderX[i], 0.0f, i == 0 ? hw - 0.05f : -hw + 0.05f);
        glRotatef(i == 0 ? 180.0f : 0.0f, 0.0f, 1.0f, 0.0f);
        poolLadder(depth - 0.2f);
        glPopMatrix();
    }

    beginTransparent(palette::kWater);
    patch(-hl, -hw, hl, hw, -kWaterBelowEdge);
    endTransparent();
    glPopMatrix();
}

}  // namespace

void drawOutdoorPools(const SiteLayout& site) {
    drawSunkenPool(site.leisurePool);
    drawSunkenPool(site.divingPool);
    drawSunkenPool(site.splashPool);
}

}  // namespace team14
