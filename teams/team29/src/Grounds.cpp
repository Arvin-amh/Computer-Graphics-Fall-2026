// The ground of the plot: lawns, yards, roads, paths and their markings, the
// perimeter fence, and the compost garden. Surfaces are layered a few
// centimetres apart so they never fight for the same depth.

#include <cmath>

#include "Structures.h"

namespace team29 {

using namespace citylab;

namespace {

// Heights of the ground layers.
constexpr float kLawnY = 0.01f, kYardY = 0.02f, kPavingY = 0.025f, kRoadY = 0.03f;
constexpr float kPlazaY = 0.035f, kMarkingY = 0.045f;

// ---- markings ----
constexpr float kDashLength = 2.0f, kDashGap = 2.0f, kLineWidth = 0.15f;
constexpr float kZebraBar = 0.5f;

// ---- fence ----
constexpr float kFenceInset = 0.4f, kFenceHeight = 2.0f, kPostSpacing = 3.0f;
constexpr Rgb kFenceGreen{0.20f, 0.36f, 0.26f};

void patch(const Rect& r, float y) {
    glPushMatrix();
    glTranslatef(r.center().x, y, r.center().z);
    shapes::plane(r.width(), r.depth());
    glPopMatrix();
}

// A painted line from (x, z), w wide (along x) and d deep (along z).
void line(float x, float z, float w, float d) {
    glPushMatrix();
    glTranslatef(x, kMarkingY, z);
    shapes::plane(w, d);
    glPopMatrix();
}

// One straight run of fence from a to b on the ground.
void fenceRun(const glm::vec2& a, const glm::vec2& b) {
    const glm::vec2 d = b - a;
    const float length = glm::length(d);
    const float yaw = glm::degrees(std::atan2(d.x, d.y));  // turns +z onto the run
    const int posts = static_cast<int>(std::ceil(length / kPostSpacing));

    glPushMatrix();
    glTranslatef(a.x, 0.0f, a.y);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    paint(kFenceGreen);
    for (int i = 0; i <= posts; ++i) {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, length * static_cast<float>(i) / static_cast<float>(posts));
        prim::blockOnGround(0.08f, kFenceHeight, 0.08f);
        glPopMatrix();
    }
    for (const float y : {0.15f, 0.7f, 1.25f, kFenceHeight - 0.05f}) {  // rails and wires
        glPushMatrix();
        glTranslatef(0.0f, y, 0.5f * length);
        const float size = (y > kFenceHeight - 0.1f) ? 0.06f : 0.025f;
        prim::block(size, size, length);
        glPopMatrix();
    }
    glPopMatrix();
}

void compostBay() {  // three timber walls round a heap, open towards +z
    paint(palette::kTimber);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -1.1f);
    prim::blockOnGround(2.5f, 1.0f, 0.1f);
    glPopMatrix();
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(s * 1.2f, 0.0f, 0.0f);
        prim::blockOnGround(0.1f, 1.0f, 2.2f);
        glPopMatrix();
    }
    paint(palette::kCompost);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.3f);
    shapes::cone(1.0f, 0.75f, 10);
    glPopMatrix();
}

}  // namespace

void drawGrounds(const SiteLayout& site) {
    const float hw = site.halfWidth, hd = site.halfDepth;

    paint(palette::kLawn);
    patch({-hw, hw, -hd, hd}, kLawnY);
    paint(palette::kConcreteYard);
    patch(site.backYard, kYardY);
    paint(palette::kGravel);
    patch(site.garden.gravel, kYardY);

    paint(palette::kPavers);
    for (const Rect* r : {&site.forecourt, &site.promenade, &site.visitorPath, &site.entranceApron, &site.binPad})
        patch(*r, kPavingY);
    paint(palette::kAsphalt);
    for (const Rect* r : {&site.serviceRoad, &site.truckLane, &site.laneEntry, &site.lowerYard, &site.dropOffForecourt})
        patch(*r, kRoadY);

    glPushMatrix();  // the round plaza of the landmark
    glTranslatef(site.plazaCenter.x, kPlazaY, site.plazaCenter.y);
    paint(palette::kPaverBorder);
    shapes::disk(site.plazaRadius + 0.5f, 40);
    glTranslatef(0.0f, 0.005f, 0.0f);
    paint(palette::kPavers);
    shapes::disk(site.plazaRadius, 40);
    glPopMatrix();

    // ---- markings ----
    paint(palette::kPaverBorder);  // border stones along the promenade
    for (const float s : {-1.0f, 1.0f})
        line(s * (site.promenade.x1 + 0.15f), site.promenade.center().z, 0.3f, site.promenade.depth());

    paint(palette::kLineWhite);
    const Rect& road = site.serviceRoad;  // dashed centre line, broken at the crossing
    for (float x = road.x0 + 1.0f; x + kDashLength < road.x1; x += kDashLength + kDashGap) {
        const float mid = x + 0.5f * kDashLength;
        if (std::fabs(mid) < site.promenade.x1 + 1.5f) continue;
        line(mid, road.center().z, kDashLength, kLineWidth);
    }
    for (float z = road.z0 + 0.5f; z < road.z1 - 0.2f; z += 2.0f * kZebraBar)  // zebra crossing of the promenade
        line(0.0f, z + 0.5f * kZebraBar, site.promenade.width(), kZebraBar);

    const Rect& lane = site.truckLane;  // west edge of the lane and the stop line at the barrier
    line(lane.x0 + 0.25f, 0.5f * (road.z1 + lane.z1), kLineWidth, lane.z1 - road.z1);
    line(lane.center().x, site.gatehouse.barrierHinge.z + 1.2f, lane.width(), 0.35f);

    const Rect& fore = site.dropOffForecourt;  // parking bays in front of the ramp
    for (int i = 0; i < 5; ++i) line(fore.x0 + 1.5f + 2.6f * i, fore.z1 - 2.5f, kLineWidth, 5.0f);

    paint(palette::kLineYellow);  // hatched box round the weighbridge
    const Rect& bridge = site.gatehouse.weighbridge;
    line(bridge.center().x, bridge.z0 - 1.6f, bridge.width() + 1.0f, kLineWidth);
    line(bridge.center().x, bridge.z1 + 1.6f, bridge.width() + 1.0f, kLineWidth);
}

void drawFence(const SiteLayout& site) {
    const float x = site.halfWidth - kFenceInset;
    const float zBack = -site.halfDepth + kFenceInset, zFront = site.halfDepth - kFenceInset;
    fenceRun({-x, zFront}, {-x, zBack});  // west
    fenceRun({-x, zBack}, {x, zBack});    // back
    fenceRun({x, zBack}, {x, zFront});    // east
}

void drawGarden(const GardenSpec& garden) {
    for (const Placement& bay : garden.compostBays) {
        glPushMatrix();
        glTranslatef(bay.position.x, bay.position.y, bay.position.z);
        glRotatef(bay.yaw, 0.0f, 1.0f, 0.0f);
        compostBay();
        glPopMatrix();
    }
    for (const Placement& bed : garden.flowerBeds) {
        glPushMatrix();
        glTranslatef(bed.position.x, bed.position.y, bed.position.z);
        glRotatef(bed.yaw, 0.0f, 1.0f, 0.0f);
        props::flowerBed();
        glPopMatrix();
    }

    const Placement& board = garden.infoBoard;  // what goes in which bin
    glPushMatrix();
    glTranslatef(board.position.x, board.position.y, board.position.z);
    glRotatef(board.yaw, 0.0f, 1.0f, 0.0f);
    paint(palette::kSteelDark);
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(s * 0.9f, 0.0f, 0.0f);
        prim::blockOnGround(0.08f, 2.2f, 0.08f);
        glPopMatrix();
    }
    paint(palette::kRecycleGreen);
    glTranslatef(0.0f, 1.55f, 0.05f);
    prim::block(2.2f, 1.1f, 0.06f);
    const Stream streams[] = {Stream::Paper, Stream::Plastic, Stream::Glass, Stream::Metal, Stream::Organic};
    for (int i = 0; i < 5; ++i) {
        glPushMatrix();
        glTranslatef(-0.8f + 0.4f * static_cast<float>(i), -0.15f, 0.04f);
        paint(streamColor(streams[i]));
        prim::block(0.3f, 0.5f, 0.02f);
        glPopMatrix();
    }
    glPopMatrix();
}

}  // namespace team29
