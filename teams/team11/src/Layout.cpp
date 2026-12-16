#include "Layout.h"

#include <algorithm>
#include <cmath>

#include "Displays.h"
#include "Hall.h"
#include "Landmark.h"
#include "PitTower.h"
#include "ServiceCenter.h"

namespace team11 {

using namespace citylab;

// ---------------------------------------------------------------------------
// Circuit
// ---------------------------------------------------------------------------
namespace {
glm::vec2 bezier(const glm::vec2& a, const glm::vec2& b, const glm::vec2& c, const glm::vec2& d, float t) {
    const float u = 1.0f - t;
    return u * u * u * a + 3.0f * u * u * t * b + 3.0f * u * t * t * c + t * t * t * d;
}
}  // namespace

void Circuit::build(const glm::vec2& middle, float rx, float rz) {
    center = middle;
    radiusX = rx;
    radiusZ = rz;
    const float k = 0.66f;  // handle length: makes a rounded rectangle
    // four cubic curves, east -> south -> west -> north (seen from above)
    const glm::vec2 curve[4][4] = {
        {{rx, 0}, {rx, k * rz}, {k * rx, rz}, {0, rz}},
        {{0, rz}, {-k * rx, rz}, {-rx, k * rz}, {-rx, 0}},
        {{-rx, 0}, {-rx, -k * rz}, {-k * rx, -rz}, {0, -rz}},
        {{0, -rz}, {k * rx, -rz}, {rx, -k * rz}, {rx, 0}},
    };
    constexpr int kSteps = 32;
    points.clear();
    for (const auto& c : curve)
        for (int i = 0; i < kSteps; ++i) points.push_back(center + bezier(c[0], c[1], c[2], c[3], static_cast<float>(i) / kSteps));
    const size_t n = points.size();
    tangents.resize(n);
    distance.resize(n);
    float run = 0.0f;
    for (size_t i = 0; i < n; ++i) {
        distance[i] = run;
        run += glm::length(points[(i + 1) % n] - points[i]);
        tangents[i] = glm::normalize(points[(i + 1) % n] - points[(i + n - 1) % n]);
    }
    length = run;
}

void Circuit::at(float s, glm::vec2& position, glm::vec2& direction) const {
    const size_t n = points.size();
    s = std::fmod(std::fmod(s, length) + length, length);
    size_t i = static_cast<size_t>(std::upper_bound(distance.begin(), distance.end(), s) - distance.begin());
    i = i == 0 ? 0 : i - 1;
    const size_t j = (i + 1) % n;
    const float end = i + 1 < n ? distance[i + 1] : length;
    const float t = end > distance[i] ? (s - distance[i]) / (end - distance[i]) : 0.0f;
    position = glm::mix(points[i], points[j], t);
    direction = glm::normalize(glm::mix(tangents[i], tangents[j], t));
}

float Circuit::distanceTo(float x, float z) const {
    float best = 1.0e9f;
    for (const glm::vec2& p : points) best = std::min(best, glm::length(p - glm::vec2(x, z)));
    return best;
}

bool Rect::contains(float x, float z, float margin) const {
    return std::fabs(x - cx) <= 0.5f * w + margin && std::fabs(z - cz) <= 0.5f * d + margin;
}

// ---------------------------------------------------------------------------
// The plan
// ---------------------------------------------------------------------------
namespace {

constexpr float kHallBackMargin = 2.0f;
constexpr float kCircuitCentreZ = 22.5f;
constexpr float kBayLength = 6.4f, kBayWidth = 3.2f;

float headingOf(const glm::vec2& direction) {  // Ry(heading) turns +x into `direction`
    return toDegrees(std::atan2(-direction.y, direction.x));
}

}  // namespace

SitePlan makeSitePlan(const PlotInfo& plot) {
    SitePlan plan;
    const float halfW = 0.5f * plot.width, halfD = 0.5f * plot.depth;
    plan.halfWidth = halfW;
    plan.halfDepth = halfD;

    // --- structures: one pose each ------------------------------------------
    plan.hall = {{0.0f, 0.0f, -halfD + kHallBackMargin + 0.5f * hall::kDepth}, 0.0f};
    const float hallFront = plan.hall.position.z + 0.5f * hall::kDepth;  // z of the glass front
    plan.serviceCenter = {{halfW - 8.5f, 0.0f, halfD - 6.5f - 0.5f * service::kDepth}, 0.0f};
    plan.landmark = {{-17.0f, 0.0f, halfD - 6.5f}, 0.0f};
    plan.hillClimb = {{-22.0f, 0.0f, -9.0f}, 0.0f};
    plan.outdoorTurntable = {{22.0f, 0.0f, -9.0f}, 0.0f};
    plan.pitTower = {{-14.0f, 0.0f, kCircuitCentreZ}, 0.0f};

    plan.circuit.build({0.0f, kCircuitCentreZ}, 27.0f, 13.5f);
    const Circuit& circuit = plan.circuit;
    const float roadNorth = circuit.center.y - circuit.radiusZ;  // where the carpet crosses the road
    const float roadSouth = circuit.center.y + circuit.radiusZ;

    // --- ground ---------------------------------------------------------------
    plan.plaza = {0.0f, hallFront + 0.5f * (-hallFront), 2.0f * (halfW - 1.0f), -hallFront};  // from the hall to z = 0
    plan.gatePlaza = {0.0f, halfD - 2.5f, 14.0f, 5.0f};
    const float pathZ = halfD - 4.0f;
    plan.paths = {
        {-7.65f, pathZ, 10.3f, 3.0f},   // gate square -> landmark
        {13.5f, pathZ, 22.0f, 3.0f},    // gate square -> service centre (and its apron)
        {31.5f, pathZ, 14.0f, 3.0f},    // apron in front of the service centre
        {-10.5f, 27.0f, 16.0f, 3.0f},   // carpet -> pit tower and its apron
        {5.35f, kCircuitCentreZ, 5.7f, 2.0f},  {-5.35f, kCircuitCentreZ, 5.7f, 2.0f},  // carpet -> bays
        {8.2f, kCircuitCentreZ, 2.0f, 20.0f},  {-8.2f, kCircuitCentreZ, 2.0f, 20.0f},  // walk along the bays
    };

    // --- the carpet and its rope posts ------------------------------------------
    plan.carpet = {{hallFront + hall::kRampDepth, roadNorth - circuit.roadHalfWidth},
                   {roadNorth + circuit.roadHalfWidth, roadSouth - circuit.roadHalfWidth},
                   {roadSouth + circuit.roadHalfWidth, halfD}};
    const float postX = plan.carpetHalfWidth + 0.6f;
    for (const CarpetPiece& piece : plan.carpet) {
        const float from = piece.zFrom + 0.6f, to = piece.zTo - 0.6f;
        const int count = std::max(2, static_cast<int>((to - from) / 5.5f) + 2);
        for (float side : {-1.0f, 1.0f}) {
            for (int i = 0; i < count; ++i) {
                const float z = from + (to - from) * static_cast<float>(i) / static_cast<float>(count - 1);
                plan.posts.push_back({side * postX, z});
                if (i > 0) {
                    const float previous = from + (to - from) * static_cast<float>(i - 1) / static_cast<float>(count - 1);
                    plan.ropes.push_back({side * postX, previous, z});
                }
            }
        }
    }

    // --- bays (parked cars) -------------------------------------------------------
    struct BayData {
        float x, z, yaw;
        CarStyle style;
        Rgb paint;
    };
    const BayData bays[] = {
        {-14.0f, 13.5f, 0.0f, CarStyle::Sedan, {0.92f, 0.92f, 0.90f}},  {-14.0f, 31.5f, 0.0f, CarStyle::Hatch, {0.10f, 0.50f, 0.55f}},
        {14.0f, 13.5f, 180.0f, CarStyle::Suv, {0.72f, 0.74f, 0.78f}},   {14.0f, 22.5f, 180.0f, CarStyle::Sport, {0.10f, 0.22f, 0.65f}},
        {14.0f, 31.5f, 180.0f, CarStyle::Hatch, {0.78f, 0.10f, 0.12f}},
    };
    for (const BayData& b : bays) {
        const float side = b.x < 0.0f ? -1.0f : 1.0f;
        CarSpec spec;
        spec.style = b.style;
        spec.paint = b.paint;
        plan.bays.push_back({{b.x, b.z, kBayLength, kBayWidth}, {{b.x, 0.06f, b.z}, b.yaw, spec}});
        plan.boards.push_back({b.x + side * 4.6f, b.z, side < 0.0f ? 90.0f : -90.0f, {0.10f, 0.40f, 0.60f}});
    }

    // --- cars on the circuit: placed by a rule (distance along the curve) -----------
    const Rgb driverPaint[2] = {{0.92f, 0.92f, 0.94f}, {0.12f, 0.13f, 0.16f}};
    const CarStyle driverStyle[2] = {CarStyle::Sport, CarStyle::Sedan};
    for (int i = 0; i < 2; ++i) {
        glm::vec2 position, direction;
        circuit.at(circuit.length * (i == 0 ? 0.20f : 0.70f), position, direction);
        CarSpec spec;
        spec.style = driverStyle[i];
        spec.paint = driverPaint[i];
        plan.circuitCars.push_back({{position.x, 0.09f, position.y}, headingOf(direction), spec});
    }

    // --- things that must stay clear of trees ---------------------------------------
    std::vector<Rect> keepClear = {
        {plan.hall.position.x, plan.hall.position.z, hall::kWidth + 4.0f, hall::kDepth + 8.0f},
        {plan.serviceCenter.position.x, plan.serviceCenter.position.z + 2.0f, service::kWidth + 4.0f, service::kDepth + 8.0f},
        {plan.landmark.position.x, plan.landmark.position.z, 2.0f * landmark::kPlinthRadius + 2.0f, 2.0f * landmark::kPlinthRadius + 2.0f},
        {plan.pitTower.position.x, plan.pitTower.position.z, pit::kWidth + 3.0f, pit::kDepth + 3.0f},
        {plan.hillClimb.position.x, plan.hillClimb.position.z, displays::kRampBaseWidth + 2.0f, displays::kRampBaseDepth + 2.0f},
        {plan.outdoorTurntable.position.x, plan.outdoorTurntable.position.z, 2.0f * displays::kTurntableBaseRadius, 2.0f * displays::kTurntableBaseRadius},
    };
    for (const Bay& b : plan.bays) keepClear.push_back({b.pad.cx, b.pad.cz, b.pad.w + 2.0f, b.pad.d + 3.0f});
    for (const Rect& p : plan.paths) keepClear.push_back(p);
    keepClear.push_back({0.0f, 0.0f, 2.0f * (plan.carpetHalfWidth + 2.0f), 2.0f * halfD});
    keepClear.push_back(plan.gatePlaza);
    auto free = [&](float x, float z) {
        if (std::fabs(x) > halfW - 1.5f || std::fabs(z) > halfD - 3.0f) return false;
        if (circuit.distanceTo(x, z) < circuit.roadHalfWidth + 2.2f) return false;
        for (const Rect& r : keepClear)
            if (r.contains(x, z, 1.5f)) return false;
        return true;
    };

    // --- trees: three rules (rows along the sides, a ring in the infield) -----------
    int counter = 0;
    auto addTree = [&](float x, float z) {
        if (!free(x, z)) return;
        const int i = counter++;
        plan.trees.push_back({x, z, 0.9f + 0.1f * static_cast<float>(i % 3), 47.0f * static_cast<float>(i),
                              i % 2 == 0 ? TreeKind::Broadleaf : TreeKind::Conifer});
    };
    for (float side : {-1.0f, 1.0f}) {
        for (float z = halfD - 6.0f; z > -halfD + 4.0f; z -= 8.0f) addTree(side * (halfW - 3.5f), z);  // along both sides
        for (float x = 12.0f; x < halfW - 3.0f; x += 10.0f) addTree(side * x, 4.0f);                  // along the plaza edge
    }
    for (int i = 0; i < 10; ++i) {  // a ring inside the circuit
        const float a = 2.0f * kPi * static_cast<float>(i) / 10.0f + 0.3f;
        addTree(circuit.center.x + (circuit.radiusX - 7.5f) * std::cos(a), circuit.center.y + (circuit.radiusZ - 5.5f) * std::sin(a));
    }
    for (int i = 0; i < 8; ++i) {  // outside the circuit corners
        const float a = 2.0f * kPi * static_cast<float>(i) / 8.0f + 0.4f;
        addTree(circuit.center.x + (circuit.radiusX + 6.5f) * std::cos(a), circuit.center.y + (circuit.radiusZ + 7.0f) * std::sin(a));
    }

    const Rgb blossoms[2] = {palette::kBlossom, {0.95f, 0.75f, 0.25f}};
    for (int i = 0; i < 4; ++i) {  // show trees beside the gate square
        const float side = i % 2 == 0 ? -1.0f : 1.0f;
        const float x = side * (i < 2 ? 7.5f : 12.5f), z = halfD - (i < 2 ? 9.0f : 6.0f);
        if (std::fabs(x) < 11.0f || z > halfD - 7.0f) plan.showTrees.push_back({x, z, 1.0f, 70.0f * static_cast<float>(i), blossoms[i % 2]});
    }

    // --- lamps along the carpet, by a rule (every 11 m, but not on the road) --------
    for (float z = halfD - 4.0f; z > hallFront + 2.0f; z -= 11.0f) {
        if (std::fabs(z - roadNorth) < 4.5f || std::fabs(z - roadSouth) < 4.5f) continue;
        for (float side : {-1.0f, 1.0f}) plan.lamps.push_back({side * 5.4f, z, side < 0.0f ? 0.0f : 180.0f});
    }

    // --- flags ---------------------------------------------------------------------
    const Rgb red = palette::kRed, white = palette::kWhite, blue{0.10f, 0.25f, 0.60f}, black{0.1f, 0.1f, 0.12f};
    plan.flags = {{-8.5f, halfD - 8.0f, 0.0f, white, red},  {8.5f, halfD - 8.0f, 0.0f, white, red},
                  {-36.0f, -12.0f, 0.0f, white, blue},      {36.0f, -12.0f, 0.0f, white, blue}};
    for (float x : {-26.0f, -14.5f, 14.5f, 26.0f}) plan.flags.push_back({x, hallFront + 3.0f, 0.0f, black, white});

    // --- plaza furniture -------------------------------------------------------------
    plan.benches = {{-34.0f, -5.5f, 90.0f}, {34.0f, -5.5f, -90.0f}, {-14.0f, -1.6f, 0.0f}, {14.0f, -1.6f, 0.0f}};
    plan.flowerBeds = {{-9.0f, -3.5f, 0.0f}, {9.0f, -3.5f, 0.0f}};
    plan.boards.push_back({-22.0f, -3.2f, 0.0f, {0.75f, 0.45f, 0.05f}});
    plan.boards.push_back({22.0f, -3.2f, 0.0f, {0.75f, 0.45f, 0.05f}});

    // hedges along the street, except in front of the gate
    plan.hedgeEdges = {-halfW + 1.0f, -6.0f, 6.0f, halfW - 1.0f};
    return plan;
}

}  // namespace team11
