#pragma once

#include "StadiumLayout.h"

namespace team12 {

struct StadiumFacilities {
    GLuint ticketOfficeSign;
    GLuint entranceBillboardImage;
    GLuint fanShopSign;
};

StadiumFacilities makeFacilities(const StadiumLayout& layout, citylab::Context& ctx);
void drawFacilities(const StadiumLayout& layout, const StadiumFacilities& facilities);

}  // namespace team12
