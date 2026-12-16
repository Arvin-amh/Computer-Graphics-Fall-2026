#pragma once

#include <vector>

#include "HotelPlan.h"

namespace team09 {

enum class Building { Tower, Restaurant, Spa };

struct DoorSpec {
    Building building;
    float x, y, z;  // bottom centre, in the building's frame
    float yaw;      // 0: the door lies along x
    float width, height;
    int floor;      // guest floor of a room door; -1 for the glass entrance doors
};

class Doors {
public:
    void init();  // the entrance doors, then one door per guest room from the floor plans
    void update(const HotelLayout& layout, const glm::vec3& visitorEye, float dt);
    void draw(const HotelLayout& layout, int firstFloor, int lastFloor) const;
    void reset();

private:
    std::vector<DoorSpec> specs_;
    std::vector<float> open_;  // 0 closed  1 open
};

}  
