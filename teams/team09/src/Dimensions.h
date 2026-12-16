#pragma once

namespace team09::dim {

//  tower
constexpr float kTowerHalfW = 18.0f;
constexpr float kTowerHalfD = 8.0f;
constexpr float kFloorHeight = 3.2f;                 // one storey
constexpr float kLobbyHeight = 2.0f * kFloorHeight;  // double-height lobby (two storeys)
constexpr float kSlab = 0.2f;                        // floor slab thickness
constexpr float kFacade = 0.24f;                     // front and back wall thickness
constexpr float kInnerD = kTowerHalfD - kFacade;     // inner face of the front/back wall
constexpr float kEndWall = 0.3f;                     // side wall thickness
constexpr float kBay = 3.6f;                         // one facade module (one window)
constexpr int kFloors = 6;
constexpr int kBays[kFloors] = {10, 10, 8, 8, 6, 4};  // each floor is narrower: the tower steps in
constexpr float kRoofY = kLobbyHeight + kFloors * kFloorHeight;

constexpr float floorY(int floor) { return kLobbyHeight + floor * kFloorHeight; }
constexpr float floorHalfW(int floor) { return kBays[floor] * kBay * 0.5f; }

//  guest floors
constexpr float kCorridorHalf = 1.5f;
constexpr float kPartition = 0.16f;  // inner wall thickness
constexpr float kRoomDoorW = 1.4f;
constexpr float kRoomDoorH = 2.4f;
constexpr float kDoorFromWall = 1.6f;  // door centre from the room's left wall

//  stair core
constexpr float kCoreX0 = 3.6f, kCoreX1 = 7.2f;       // outer faces of the two side walls
constexpr float kCoreWall = 0.16f;
constexpr float kLaneGap = 0.16f;                       // between the flights (the rail stands here)
constexpr float kLaneW = (kCoreX1 - kCoreX0 - 2.0f * kCoreWall - kLaneGap) * 0.5f;
constexpr float kLaneA0 = kCoreX0 + kCoreWall, kLaneA1 = kLaneA0 + kLaneW;
constexpr float kLaneB0 = kLaneA1 + kLaneGap, kLaneB1 = kLaneB0 + kLaneW;
constexpr int kTreads = 7;                              // 8 risers of 0.2 m per flight
constexpr float kRise = kFloorHeight / (2.0f * (kTreads + 1));
constexpr float kRun = 0.3f;
constexpr float kFlightZ0 = -kCorridorHalf - 1.4f;      // front landing ends here
constexpr float kFlightZ1 = kFlightZ0 - kTreads * kRun;  // back landing starts here
constexpr int kStairStoreys = 2 + kFloors - 1;          // lobby counts twice; none above the top floor

//  restaurant, spa 
constexpr float kRestHalfW = 9.5f;
constexpr float kRestHalfD = 8.0f;
constexpr float kRestHeight = 4.6f;
constexpr float kKitchenZ = -4.0f;  // partition between kitchen and dining
constexpr float kSpaHalfW = 9.0f;
constexpr float kSpaHalfD = 5.0f;
constexpr float kSpaHeight = 4.0f;

}
