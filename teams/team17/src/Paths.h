#pragma once
// The Phase 2 paths in plot coordinates (metres, x east, z toward the gate).
#include "Curves.h"

namespace team17::paths {

// Taxi circuit: westbound on the runway centre line (z = -40), a U-turn
// around (-30, -33), eastbound on the taxiway line (z = -26) and a U-turn
// around (40, -33). Each U-turn is two quarter circles of radius 7 m.
// Straight segments use handles of the same length h = k r along the line,
// so at every joint P3 - P2 of one segment equals P1 - P0 of the next (C1).
constexpr float kTaxiRunwayZ = -40.0f;  // m, runway centre line
constexpr float kTaxiLineZ = -26.0f;    // m, taxiway centre line used by the circuit
constexpr float kTaxiWestX = -30.0f;    // m, centre x of the western U-turn
constexpr float kTaxiEastX = 40.0f;     // m, centre x of the eastern U-turn
constexpr float kTurnRadius = 7.0f;     // m, = (kTaxiLineZ - kTaxiRunwayZ) / 2

inline std::vector<curves::CubicBezier> taxiSegments() {
    const float h = curves::kQuarterCircle * kTurnRadius;  // 3.866 m
    const float zc = (kTaxiRunwayZ + kTaxiLineZ) / 2;      // -33, turn centres
    const float w = kTaxiWestX, e = kTaxiEastX, r = kTurnRadius;
    const float zr = kTaxiRunwayZ, zt = kTaxiLineZ;
    auto v = [](float x, float z) { return glm::vec3(x, 0.0f, z); };
    return {
        {{v(e, zr), v(e - h, zr), v(w + h, zr), v(w, zr)}},                 // 0 runway, westbound
        {{v(w, zr), v(w - h, zr), v(w - r, zc - h), v(w - r, zc)}},         // 1 west turn, first quarter
        {{v(w - r, zc), v(w - r, zc + h), v(w - h, zt), v(w, zt)}},         // 2 west turn, second quarter
        {{v(w, zt), v(w + h, zt), v(e - h, zt), v(e, zt)}},                 // 3 taxiway, eastbound
        {{v(e, zt), v(e + h, zt), v(e + r, zc + h), v(e + r, zc)}},         // 4 east turn, first quarter
        {{v(e + r, zc), v(e + r, zc - h), v(e + h, zr), v(e, zr)}},         // 5 east turn, second quarter
    };
}
inline curves::BezierPath taxiPath() { return curves::BezierPath(taxiSegments(), true); }

// Stand lead-in: a quarter circle of radius 7 m off the taxiway line, then
// straight to the stand. Flown forwards to park and backwards to push back.
constexpr float kStandTurn = 7.0f;      // m
inline std::vector<curves::CubicBezier> standEntry(float x, float zStand) {
    const float r = kStandTurn, h = curves::kQuarterCircle * r, z = kTaxiLineZ;
    return {
        {{glm::vec3(x - r, 0, z), glm::vec3(x - r + h, 0, z), glm::vec3(x, 0, z + r - h), glm::vec3(x, 0, z + r)}},
        {{glm::vec3(x, 0, z + r), glm::vec3(x, 0, z + r + h), glm::vec3(x, 0, zStand - h), glm::vec3(x, 0, zStand)}},
    };
}
// The push-back tug, from the nose wheel of the pushed aircraft (heading east on
// the taxiway line) away to the side and back to its place at the stand.
inline std::vector<curves::CubicBezier> tugReturn(glm::vec3 home) {
    const float x = home.x, x0 = x - kStandTurn + 7.4f, z = kTaxiLineZ;
    return {
        {{glm::vec3(x0, 0, z), glm::vec3(x0 + 4, 0, z), glm::vec3(x + 6, 0, z + 3), glm::vec3(x + 6, 0, z + 7)}},
        {{glm::vec3(x + 6, 0, z + 7), glm::vec3(x + 6, 0, z + 13), glm::vec3(x, 0, z + 14), glm::vec3(x, 0, z + 21)}},
        {{glm::vec3(x, 0, z + 21), glm::vec3(x, 0, z + 23), glm::vec3(x, 0, home.z - 2), home}},
    };
}

// Flight: from lift-off to touchdown on the runway line, two left-hand loops.
// Heights are those of the wheels. The first loop climbs past the hangar and
// over the terminal to 31 m, the second one descends to the final approach
// between the terminal and the control tower. Interior points use the
// Catmull-Rom rule; both ends are tangent to the runway.
constexpr float kLiftOffX = 1.0f, kTouchdownX = 2.0f;   // m
inline std::vector<glm::vec3> flightWaypoints() {
    const float z = kTaxiRunwayZ;
    return {{kLiftOffX, 0, z}, {-15, 2, z}, {-29, 5.5f, -36.5f}, {-38.5f, 9.5f, -25}, {-40, 14, -9},
            {-32, 18.5f, 8}, {-15, 22.5f, 20}, {7, 26, 24}, {29, 29, 18}, {44, 31, 2}, {48, 31.5f, -16}, {38, 31.5f, -31},
            {19, 31.5f, -37}, {-3, 31, -36}, {-25, 30, -30}, {-41, 28.5f, -15}, {-43, 26.5f, 5}, {-31, 24.5f, 20},
            {-11, 22.5f, 25}, {10, 20.5f, 20}, {28, 17.5f, 8}, {40, 13, -7}, {42.5f, 8, -23}, {34, 4, -35.5f}, {19, 1.4f, z}, {kTouchdownX, 0, z}};
}
inline curves::BezierPath flightPath() {
    const auto q = flightWaypoints();
    const int n = int(q.size());
    std::vector<curves::CubicBezier> segs;
    auto tangent = [&](int i) {
        if (i == 0) return glm::vec3(q[1].x - q[0].x, 0, 0);
        if (i == n - 1) return glm::vec3(q[n - 1].x - q[n - 2].x, 0, 0);
        return (q[i + 1] - q[i - 1]) * .5f;
    };
    for (int i = 0; i + 1 < n; ++i) segs.push_back({{q[i], q[i] + tangent(i) / 3.0f, q[i + 1] - tangent(i + 1) / 3.0f, q[i + 1]}});
    return curves::BezierPath(segs, false);
}

// Patrol drone: a closed Catmull-Rom loop through six waypoints over the
// airside, high above the hangar (roof 11 m) and clear of the tower mast.
inline std::vector<glm::vec3> droneWaypoints() {
    return {{-64, 16, -42}, {-4, 18, -45}, {50, 17, -42}, {46, 22, -16}, {0, 24, -10}, {-50, 21, -6}};
}
inline curves::BezierPath dronePath() { return curves::BezierPath::catmullRom(droneWaypoints(), true); }

}  // namespace team17::paths
