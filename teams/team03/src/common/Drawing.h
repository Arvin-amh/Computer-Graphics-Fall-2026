#pragma once

#include "Types.h"

namespace team03::drawing {

void setColor(const Color& color);

void applyTransform(const Transform& transform);

void drawBox(const Transform& transform, const Color& color);

}  // namespace team03::drawing
