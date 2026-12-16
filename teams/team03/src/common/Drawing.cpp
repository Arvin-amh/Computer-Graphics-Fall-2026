#include "Drawing.h"
#include <citylab/CityLab.h>

namespace team03::drawing {

void setColor(const Color& color) {
    glColor3f(color.r, color.g, color.b);
}

void applyTransform(const Transform& transform) {
    glTranslatef(transform.position.x, transform.position.y, transform.position.z);

    glRotatef(transform.rotationAngle, transform.rotationAxis.x, transform.rotationAxis.y, transform.rotationAxis.z);

    glScalef(transform.scale.x, transform.scale.y, transform.scale.z);
}

void drawBox(const Transform& transform, const Color& color) {
    glPushMatrix();

    setColor(color);
    applyTransform(transform);

    citylab::shapes::box(1.0f, 1.0f, 1.0f);

    glPopMatrix();
}

}  // namespace team03::drawing
