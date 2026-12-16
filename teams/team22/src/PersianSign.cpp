#include "PersianSign.h"
#include "Drawing.h"

#include <iterator>

namespace team22 {
namespace {
struct Rect { int left, right, top, bottom; };
struct Label {
    const Rect* rectangles;
    std::size_t count;
    float width, height;
};

#include "PersianSignData.h"

constexpr Label labels[] = {
    noCardLabel, noRequestLabel, premiumLabel, tankerLabel, noParkingLabel,
    officeLabel, staffLabel
};
}

void persianSign(Notice text, float x, float y, float z, float maxWidth,
                 float height, glm::vec3 shade) {
    const auto& label = labels[static_cast<std::size_t>(text)];
    const float scale = glm::min(maxWidth / label.width, height / label.height);
    const float originX = x - label.width * scale / 2;
    const float originY = y + label.height * scale / 2;

    glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT);
    glDisable(GL_LIGHTING);
    drawing::color(shade);
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    for (std::size_t i = 0; i < label.count; ++i) {
        const auto& r = label.rectangles[i];
        const float left = originX + r.left * scale, right = originX + r.right * scale;
        const float top = originY - r.top * scale, bottom = originY - r.bottom * scale;
        glVertex3f(left, bottom, z);
        glVertex3f(right, bottom, z);
        glVertex3f(right, top, z);
        glVertex3f(left, top, z);
    }
    glEnd();
    glPopAttrib();
}
}
