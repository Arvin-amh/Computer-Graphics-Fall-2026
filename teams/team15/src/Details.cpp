#include "Details.h"
#include "Layout.h"

namespace team15 {
void drawLandscapeTree() {
    cylinder(0,0,0,.17f,2.75f,wood,8);
    place(0,2.57f,0);
    glScalef(1.12f,1.38f,1.12f);
    color(grass);
    citylab::shapes::sphere(1,10,6);
    endPlace();
    }
}