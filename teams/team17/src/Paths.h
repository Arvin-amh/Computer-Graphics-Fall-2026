#pragma once
// The two Phase 2 paths in plot coordinates (metres, x east, z toward the gate).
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

// Patrol drone: a closed Catmull-Rom loop through six waypoints over the
// airside, high above the hangar (roof 11 m) and clear of the tower mast.
inline std::vector<glm::vec3> droneWaypoints() {
    return {{-64, 16, -42}, {-4, 18, -45}, {50, 17, -42}, {46, 22, -16}, {0, 24, -10}, {-50, 21, -6}};
}
inline curves::BezierPath dronePath() { return curves::BezierPath::catmullRom(droneWaypoints(), true); }

}  // namespace team17::paths
