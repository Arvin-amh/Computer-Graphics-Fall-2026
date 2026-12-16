#pragma once

#include <citylab/CityLab.h>

#include "HotelLayout.h" 

namespace team09 {

struct Spot { float x, z; };          // a point on the ground
struct Area { float x, z, w, d; };    // centre (x, z), width and depth

struct HotelLayout {
    Spot tower;       // centre of the main tower (36 x 16 m)
    Spot restaurant;  // centre of the restaurant (dining room and kitchen)
    Spot spa;         // centre of the spa and gym pavilion (18 x 10 m)
    Area pool;        // the water opening, taken from env::kPoolBasin
    Spot towelBooth;  // stands behind the pool, facing it
    Spot iceCream;
};

inline HotelLayout makeLayout(const citylab::PlotInfo& plot) {
    const float halfD = plot.depth * 0.5f;
    const env::Rect& basin = env::kPoolBasin;
    HotelLayout L;
    L.tower = {0.0f, -halfD + 20.0f};
    L.restaurant = {env::kRestaurantFootprint.centerX(), 1.0f};
    L.spa = {29.0f, -7.0f};
    L.pool = {basin.centerX(), basin.centerZ(), basin.width(), basin.depth()};
    const float standZ = basin.z0 - 2.0f;
    L.towelBooth = {basin.x0 + 3.5f, standZ};
    L.iceCream = {basin.x1 - 3.0f, standZ};
    return L;
}

inline void enterTower(const HotelLayout& L) { glTranslatef(L.tower.x, 0.0f, L.tower.z); }
inline void enterRestaurant(const HotelLayout& L) { glTranslatef(L.restaurant.x, 0.0f, L.restaurant.z); }
inline void enterSpa(const HotelLayout& L) { glTranslatef(L.spa.x, 0.0f, L.spa.z); }

}  
