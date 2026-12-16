#include "Doors.h"

#include <algorithm>
#include <cmath>
#include <iterator>

#include "Dimensions.h"
#include "Draw.h"
#include "TowerPlan.h"

namespace team09 {
namespace {

using namespace dim;
using namespace palette;

constexpr float kSenseDistance = 3.2f;  // metres from the door
constexpr float kOpenSpeed = 1.6f;      // fraction of the full travel per second
constexpr float kEyeHeight = 1.7f;

// The glass doors of the three buildings.
const DoorSpec kEntrances[] = {
    {Building::Tower, 0.0f, 0.0f, kTowerHalfD, 0.0f, 4.0f, 3.2f, -1},       // hotel entrance
    {Building::Restaurant, 0.0f, 0.0f, kRestHalfD, 0.0f, 3.0f, 3.0f, -1},   // restaurant
    {Building::Restaurant, -6.0f, 0.0f, kKitchenZ, 0.0f, 1.6f, 2.5f, -1},   // kitchen
    {Building::Spa, 0.0f, 0.0f, kSpaHalfD, 0.0f, 3.0f, 3.0f, -1},           // spa and gym
};

Spot originOf(const HotelLayout& L, Building b) {
    if (b == Building::Tower) return L.tower;
    if (b == Building::Restaurant) return L.restaurant;
    return L.spa;
}

void enter(const HotelLayout& L, Building b) {
    if (b == Building::Tower) enterTower(L);
    else if (b == Building::Restaurant) enterRestaurant(L);
    else enterSpa(L);
}

}  

void Doors::init() {
    specs_.assign(std::begin(kEntrances), std::end(kEntrances));
    for (int f = 0; f < kFloors; ++f) {  // one wooden door in the corridor wall of every room
        const FloorPlan plan = floorPlan(f);
        for (int i = 0; i < plan.count; ++i) {
            const Room& r = plan.rooms[i];
            specs_.push_back({Building::Tower, r.doorX(), floorY(f), r.front ? kCorridorHalf : -kCorridorHalf, 0.0f,
                              kRoomDoorW, kRoomDoorH, f});
        }
    }
    open_.assign(specs_.size(), 0.0f);
}

void Doors::reset() { std::fill(open_.begin(), open_.end(), 0.0f); }

void Doors::update(const HotelLayout& layout, const glm::vec3& eye, float dt) {
    for (size_t i = 0; i < specs_.size(); ++i) {
        const DoorSpec& d = specs_[i];
        const Spot o = originOf(layout, d.building);
        const float dx = eye.x - (o.x + d.x), dz = eye.z - (o.z + d.z);
        const bool sameFloor = std::fabs(eye.y - (d.y + kEyeHeight)) < 1.5f;
        const bool near = sameFloor && std::sqrt(dx * dx + dz * dz) < kSenseDistance;
        const float step = (near ? kOpenSpeed : -kOpenSpeed) * dt;
        open_[i] = std::clamp(open_[i] + step, 0.0f, 1.0f);
    }
}

void Doors::draw(const HotelLayout& layout, int firstFloor, int lastFloor) const {
    for (size_t i = 0; i < specs_.size(); ++i) {
        const DoorSpec& d = specs_[i];
        const bool roomDoor = d.floor >= 0;
        if (roomDoor && (d.floor < firstFloor || d.floor > lastFloor)) continue;
        const float leaf = d.width * 0.5f;
        glPushMatrix();
        enter(layout, d.building);
        glTranslatef(d.x, d.y, d.z);
        glRotatef(d.yaw, 0.0f, 1.0f, 0.0f);
        block(kGold, 0.0f, d.height + 0.07f, 0.0f, d.width + 0.3f, 0.14f, 0.3f);       // track
        lamp(kAqua, 0.0f, d.height + 0.07f, 0.16f, 0.2f, 0.05f, 0.02f, 0.9f);          // sensor
        for (float side : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(side * (leaf * 0.5f + open_[i] * leaf * 0.92f), 0.0f, side * 0.03f);
            if (roomDoor) {  // solid wooden leaf
                block(kWalnut, 0.0f, d.height * 0.5f, 0.0f, leaf, d.height, 0.06f);
                block(kGold, -side * leaf * 0.3f, 1.1f, 0.05f, 0.05f, 0.4f, 0.03f);
            } else {         // glass leaf with a thin metal frame
                block(kSteel, 0.0f, d.height - 0.04f, 0.0f, leaf, 0.08f, 0.08f);
                block(kSteel, 0.0f, 0.05f, 0.0f, leaf, 0.1f, 0.08f);
                for (float edge : {-1.0f, 1.0f})
                    block(kSteel, edge * (leaf * 0.5f - 0.03f), d.height * 0.5f, 0.0f, 0.06f, d.height, 0.08f);
                block(kGold, 0.0f, 1.15f, 0.0f, leaf, 0.05f, 0.09f);
                beginGlass();
                pane(0.0f, d.height * 0.5f, 0.0f, leaf, d.height, 0.03f);
                endGlass();
            }
            glPopMatrix();
        }
        glPopMatrix();
    }
}

}  
