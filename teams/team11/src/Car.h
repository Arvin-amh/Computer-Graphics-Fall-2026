#pragma once

// team11 - the car: our own geometry, built from many parts and drawn many
// times (phase 1, section 4). A car is modelled in its own frame, in metres:
// the nose points to +x, the roof to +y, the ground is y = 0 and the middle of
// the car is the origin. Place it with the matrix stack:
//
//     glPushMatrix();
//     glTranslatef(x, 0, z);
//     glRotatef(heading, 0, 1, 0);   // 0 = nose towards +x
//     drawCar(spec);
//     glPopMatrix();

#include "Common.h"

namespace team11 {

enum class CarStyle { Sport, Sedan, Suv, Hatch };

// Everything that tells one car from another: this is the data of an instance.
struct CarSpec {
    CarStyle style = CarStyle::Sedan;
    Rgb paint{0.80f, 0.10f, 0.10f};
    float doorAjarDegrees = 0.0f;  // the driver's door, hinged at its front edge (0 = closed)
};

void drawCar(const CarSpec& spec);

// Measurements for colliders and for placing cars on pads.
float carLength(CarStyle style);
float carWidth(CarStyle style);

}  // namespace team11
