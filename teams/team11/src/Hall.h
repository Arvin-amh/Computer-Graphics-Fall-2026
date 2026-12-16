#pragma once

// team11 - the showroom hall: the main structure, built as a tree of
// coordinate systems (phase 1, section 6):
//
//   plot frame
//    +-- hall            T_b = pose: its place in the plot
//         +-- floor f    T_f = T(0, f * floor height, 0)
//         |    +-- storey (walls, slab, railing)
//         |    +-- window / door leaf w     T_w = its place on the floor
//         +-- entrance ramp, roof, sign, columns, interior (turntables, cars...)
//
// Change only the pose and every part moves with it.

#include "Common.h"

namespace team11::hall {

constexpr float kWidth = 64.0f;
constexpr float kDepth = 28.0f;
constexpr float kFloorHeight = 4.75f;
constexpr int kFloors = 2;
constexpr float kHeight = kFloorHeight * kFloors;
constexpr float kCanopyDepth = 3.0f;  // the roof overhangs the front by this much
constexpr float kRampDepth = 3.0f;    // the entrance ramp in front of the door

void draw(const Pose& pose, Pass pass);
void addColliders(citylab::Context& ctx, const Pose& pose);

}  // namespace team11::hall
