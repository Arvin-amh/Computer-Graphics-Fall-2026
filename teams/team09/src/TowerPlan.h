#pragma once

#include <cmath>
#include <utility>

#include "Dimensions.h"

namespace team09 {

struct Room {
    float x0, x1;   // along x, between partition centres (or wall faces)
    bool front;     // true: window on the front (+z), false: on the back
    bool service;   // a one-bay linen room instead of a guest room
    float width() const { return x1 - x0; }
    float centre() const { return 0.5f * (x0 + x1); }
    float doorX() const { return front ? x0 + dim::kDoorFromWall : x1 - dim::kDoorFromWall; }
};

struct Span { float x0, x1; };

struct FloorPlan {
    static constexpr int kMax = 12;
    float halfW = 0.0f;
    int coreBay = 0;   // which back bay holds the stair core
    int count = 0;
    Room rooms[kMax];
};


inline void addRooms(FloorPlan& p, int firstBay, int bays, bool front) {
    const float x0 = -p.halfW + firstBay * dim::kBay;
    if (bays == 1) {
        p.rooms[p.count++] = {x0, x0 + dim::kBay, front, true};
        return;
    }
    for (int b = 0; b < bays;) {
        const int size = (bays - b == 3) ? 3 : 2;
        const float a = x0 + b * dim::kBay;
        p.rooms[p.count++] = {a, a + size * dim::kBay, front, false};
        b += size;
    }
}

inline FloorPlan floorPlan(int floor) {
    FloorPlan p;
    p.halfW = dim::floorHalfW(floor);
    const int bays = dim::kBays[floor];
    p.coreBay = static_cast<int>(std::lround((dim::kCoreX0 + p.halfW) / dim::kBay));
    addRooms(p, 0, bays, true);                                  // front row
    addRooms(p, 0, p.coreBay, false);                            // back row, left of the stair
    if (bays - p.coreBay - 1 > 0) addRooms(p, p.coreBay + 1, bays - p.coreBay - 1, false);
    return p;
}


inline int corridorWall(const FloorPlan& p, bool front, Span* out) {
    float gaps[FloorPlan::kMax + 1][2];
    int n = 0;
    for (int i = 0; i < p.count; ++i) {
        const Room& r = p.rooms[i];
        if (r.front != front) continue;
        gaps[n][0] = r.doorX() - dim::kRoomDoorW * 0.5f;
        gaps[n][1] = r.doorX() + dim::kRoomDoorW * 0.5f;
        ++n;
    }
    if (!front) {
        gaps[n][0] = dim::kLaneA0;
        gaps[n][1] = dim::kLaneB1;
        ++n;
    }
    for (int i = 1; i < n; ++i)  // sort the openings along x (a handful: insertion sort)
        for (int j = i; j > 0 && gaps[j][0] < gaps[j - 1][0]; --j) std::swap(gaps[j], gaps[j - 1]);
    int pieces = 0;
    float x = -p.halfW + dim::kEndWall;
    for (int i = 0; i < n; ++i) {
        if (gaps[i][0] > x) out[pieces++] = {x, gaps[i][0]};
        x = gaps[i][1];
    }
    const float end = p.halfW - dim::kEndWall;
    if (end > x) out[pieces++] = {x, end};
    return pieces;
}

}  
