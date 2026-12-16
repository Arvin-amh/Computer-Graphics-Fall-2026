#include "Layout.h"

#include <cmath>

namespace team14 {

using namespace dims;

void applyPlacement(const Placement& p) {
    glTranslatef(p.position.x, p.position.y, p.position.z);
    glRotatef(p.yawDeg, 0.0f, 1.0f, 0.0f);
    glScalef(p.scale.x, p.scale.y, p.scale.z);
}

namespace {

constexpr float kPi = 3.14159265358979323846f;
constexpr float kDegToRad = kPi / 180.0f;
constexpr float kPathHalfWidth = 2.5f;

// Chains the slide pieces: each one starts where the previous one ends.
std::vector<SlideSegment> chainSlide(glm::vec3 start) {
    struct Piece {
        float yawDeg, pitchDeg, length;
    };
    const Piece pieces[] = {{0.0f, 35.0f, 6.5f}, {-70.0f, 30.0f, 5.0f}, {0.0f, 25.0f, 4.0f}};
    std::vector<SlideSegment> out;
    for (const Piece& p : pieces) {
        const float yaw = p.yawDeg * kDegToRad, pitch = p.pitchDeg * kDegToRad;
        const glm::vec3 dir{std::sin(yaw) * std::cos(pitch), -std::sin(pitch), std::cos(yaw) * std::cos(pitch)};
        out.push_back({start, start + dir * (p.length * 0.5f), p.yawDeg, p.pitchDeg, p.length});
        start += dir * p.length;
    }
    return out;
}

}  // namespace

SiteLayout buildLayout(const citylab::PlotInfo& plot) {
    SiteLayout L;
    const float W = plot.width * 0.5f, D = plot.depth * 0.5f;
    L.halfWidth = W;
    L.halfDepth = D;
    L.gateHalfWidth = plot.gateWidth * 0.5f;

    // Main structures, measured from the plot edges.
    L.hall.position = {0.0f, 0.0f, -D + kHallDepth * 0.5f + 4.0f};
    L.locker.position = {-W + 14.0f, 0.0f, 1.0f};
    L.kiosk.position = {14.0f, 0.0f, -1.0f};
    L.kiosk.yawDeg = -20.0f;  // the serving hatch turns towards the main axis
    L.slideTower.position = {W - 9.0f, 0.0f, -4.0f};
    L.divingTower.position = {W - 16.0f, 0.0f, 16.0f};
    L.pumpHouse.position = {-W + 7.0f, 0.0f, -D + 6.0f};
    L.fountain.position = {0.0f, 0.0f, D - 14.0f};
    L.waveSign.position = {-9.0f, 0.0f, D - 6.0f};
    L.waveSign.yawDeg = 15.0f;

    // Sunken pools.
    L.leisurePool = {{-W + 16.0f, 0.0f, 22.0f}, 18.0f, 10.0f, 1.4f, 0};
    L.divingPool = {{W - 16.0f, 0.0f, 25.0f}, 14.0f, 12.0f, 4.5f, 0};
    L.splashPool = {{W - 10.0f, 0.0f, 9.0f}, 10.0f, 6.0f, 1.0f, 0};

    // The slide leaves the top deck of the tower on its +z side.
    L.slide = chainSlide(L.slideTower.position + glm::vec3{0.0f, kSlideTopDeck, kSlideTowerSize * 0.5f + 0.2f});

    // Ground: the entrance plaza and the paths that join every structure.
    L.plaza = {-14.0f, D - 14.5f, 14.0f, D};
    const float hallFront = L.hall.position.z + kHallDepth * 0.5f + kEntranceSteps * kEntranceStepDepth;
    L.paths = {
        {-kPathHalfWidth, hallFront, kPathHalfWidth, D},                 // main axis, gate to hall
        {-W + 1.0f, -11.0f, W - 1.0f, -8.0f},                             // cross promenade
        {-W + 13.0f, 8.0f, -kPathHalfWidth, 10.0f},                       // to the locker pavilion
        {L.locker.position.x - 1.0f, 6.0f, L.locker.position.x + 1.0f, 8.0f},
        {kPathHalfWidth, 3.0f, W - 8.0f, 5.0f},                           // to the kiosk and the slide
        {W - 10.0f, -2.0f, W - 8.0f, 3.0f},
        {-W + 25.0f, 34.0f, -kPathHalfWidth, 35.5f},                      // to the leisure pool
        {kPathHalfWidth, 34.0f, W - 22.0f, 35.5f},                        // to the diving pool
        {-W + 5.0f, -D + 9.0f, -W + 7.0f, -11.0f},                        // service path to the pump house
    };

    // Two rows of sun loungers along the leisure pool, the backrests at
    // different angles: a rule, x = first + i * spacing.
    constexpr float kLoungerSpacing = 3.0f;
    for (int i = 0; i < 7; ++i) {
        const float x = L.leisurePool.center.x - 9.0f + kLoungerSpacing * static_cast<float>(i);
        L.loungers.push_back({{{x, 0.0f, 12.2f}, 0.0f, {1.0f, 1.0f, 1.0f}}, 20.0f + 8.0f * static_cast<float>(i % 3)});
    }
    for (int i = 0; i < 6; ++i) {
        const float x = L.leisurePool.center.x - 7.5f + kLoungerSpacing * static_cast<float>(i);
        L.loungers.push_back({{{x, 0.0f, 31.8f}, 180.0f, {1.0f, 1.0f, 1.0f}}, 45.0f - 10.0f * static_cast<float>(i % 2)});
    }

    // Umbrellas: listed one by one, each with its own heading and size.
    L.umbrellas = {
        {{-30.0f, 0.0f, 13.5f}, 0.0f, {1.0f, 1.0f, 1.0f}},   {{-24.0f, 0.0f, 13.5f}, 30.0f, {1.15f, 1.1f, 1.15f}},
        {{-18.0f, 0.0f, 13.5f}, 60.0f, {0.9f, 1.0f, 0.9f}},  {{-28.5f, 0.0f, 30.5f}, 15.0f, {1.1f, 1.05f, 1.1f}},
        {{-22.5f, 0.0f, 30.5f}, 45.0f, {1.0f, 1.0f, 1.0f}},  {{-16.5f, 0.0f, 30.5f}, 75.0f, {0.85f, 0.95f, 0.85f}},
        {{8.0f, 0.0f, 7.5f}, 10.0f, {0.8f, 0.9f, 0.8f}},     {{13.5f, 0.0f, 8.5f}, 40.0f, {0.8f, 0.9f, 0.8f}},
        {{19.0f, 0.0f, 7.5f}, 70.0f, {0.8f, 0.9f, 0.8f}},
    };
    for (const Placement& u : L.umbrellas)
        if (u.position.x > 0.0f) L.tables.push_back({u.position, u.yawDeg, {1.0f, 1.0f, 1.0f}});

    // Palms along both side edges beside the outdoor pools: a loop, every
    // 7 m, with size and heading varied by a simple rule.
    constexpr float kPalmSpacing = 7.0f;
    for (int side = -1; side <= 1; side += 2) {
        for (int i = 0; i < 4; ++i) {
            const float z = 14.0f + kPalmSpacing * static_cast<float>(i);
            const float s = 0.85f + 0.12f * static_cast<float>((i + side + 2) % 3);
            L.palms.push_back({{static_cast<float>(side) * (W - 4.5f), 0.0f, z}, 47.0f * static_cast<float>(i), {s, s, s}});
        }
    }
    // Two more on the promenade and two framing the entrance plaza.
    L.palms.push_back({{-7.0f, 0.0f, -6.0f}, 20.0f, {1.1f, 1.1f, 1.1f}});
    L.palms.push_back({{7.0f, 0.0f, -6.0f}, 200.0f, {1.05f, 1.05f, 1.05f}});
    L.palms.push_back({{-18.0f, 0.0f, D - 6.0f}, 130.0f, {0.95f, 0.95f, 0.95f}});
    L.palms.push_back({{18.0f, 0.0f, D - 6.0f}, 290.0f, {1.0f, 1.0f, 1.0f}});

    // Branching trees fill the back corners beside the hall.
    L.branchingTrees = {
        {{W - 6.0f, 0.0f, -D + 6.0f}, 0.0f, {1.0f, 1.0f, 1.0f}},    {{W - 13.0f, 0.0f, -D + 9.0f}, 40.0f, {0.85f, 0.85f, 0.85f}},
        {{W - 6.0f, 0.0f, -D + 18.0f}, 80.0f, {1.1f, 1.1f, 1.1f}},  {{W - 13.0f, 0.0f, -D + 26.0f}, 15.0f, {0.9f, 0.9f, 0.9f}},
        {{-W + 6.0f, 0.0f, -D + 20.0f}, 60.0f, {1.0f, 1.0f, 1.0f}}, {{-W + 13.0f, 0.0f, -D + 28.0f}, 100.0f, {0.9f, 0.9f, 0.9f}},
    };

    // City props for the human-scale details.
    for (int i = 0; i < 4; ++i) {
        const float z = D - 18.0f - 12.0f * static_cast<float>(i);
        L.lamps.push_back({-kPathHalfWidth - 0.8f, 0.0f, z});
        L.lamps.push_back({kPathHalfWidth + 0.8f, 0.0f, z});
    }
    L.benches = {
        {{-8.0f, 0.0f, D - 11.0f}, 90.0f},  {{8.0f, 0.0f, D - 11.0f}, -90.0f},
        {{-12.0f, 0.0f, -6.5f}, 0.0f},      {{12.0f, 0.0f, -12.5f}, 180.0f},
        {{-20.0f, 0.0f, -12.5f}, 180.0f},
    };
    L.flowerBeds = {
        {{-6.0f, 0.0f, D - 3.0f}, 0.0f},   {{6.0f, 0.0f, D - 3.0f}, 0.0f},  {{-11.0f, 0.0f, D - 13.0f}, 90.0f},
        {{11.0f, 0.0f, D - 13.0f}, 90.0f}, {{-8.0f, 0.0f, 0.0f}, 90.0f},    {{8.0f, 0.0f, -3.0f}, 90.0f},
        {{-8.0f, 0.0f, 20.0f}, 90.0f},     {{8.0f, 0.0f, 20.0f}, 90.0f},
    };
    return L;
}

}  // namespace team14
