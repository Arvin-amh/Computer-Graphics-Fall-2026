#pragma once

#include "common/Types.h"

#include <citylab/Context.h>

namespace team03 {

struct BookshelfPalette {
    Color bodyColor;
    Color shelfColor;
    Color bookColorA;
    Color bookColorB;
    Color bookColorC;
    Color bookColorD;
};

void drawTallBookshelf(const Transform& transform, const BookshelfPalette& palette);

void drawLowBookshelf(const Transform& transform, const BookshelfPalette& palette);

void registerBookshelfCollider(citylab::Context& ctx, const Transform& transform, const Vec3& origin);

}  // namespace team03
