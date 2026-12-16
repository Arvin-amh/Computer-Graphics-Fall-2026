#pragma once

#include <citylab/CityLab.h>

namespace team07 {

class ModelMatrix {
public:
    ModelMatrix() { glPushMatrix(); }
    ~ModelMatrix() { glPopMatrix(); }
    ModelMatrix(const ModelMatrix&) = delete;
    ModelMatrix& operator=(const ModelMatrix&) = delete;
};

struct Block {
    glm::vec3 center;
    glm::vec3 size;
};

inline void addBlockCollider(citylab::Context& ctx, const glm::vec3& origin, const Block& block,
                             const glm::vec3& scale = glm::vec3(1.0f)) {
    const glm::vec3 center = origin + scale * block.center;
    const glm::vec3 half = scale * block.size / 2.0f;
    ctx.addCollider(center - half, center + half);
}

inline void drawBlock(const Block& block, const glm::vec3& color) {
    const ModelMatrix part;
    glTranslatef(block.center.x, block.center.y, block.center.z);
    glScalef(block.size.x, block.size.y, block.size.z);
    glColor3fv(&color.x);
    citylab::shapes::box(1.0f, 1.0f, 1.0f);
}

inline void drawPaving(const glm::vec3& position, const glm::vec2& size, const glm::vec3& color) {
    const ModelMatrix part;
    glTranslatef(position.x, position.y, position.z);
    glColor3fv(&color.x);
    citylab::shapes::plane(size.x, size.y);
}

}  // namespace team07
