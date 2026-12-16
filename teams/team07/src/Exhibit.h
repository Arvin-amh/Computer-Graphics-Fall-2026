#pragma once

#include "Geometry.h"

namespace team07 {

class Exhibit {
public:
    static constexpr float halfWidth = 9.0f;
    static constexpr float halfDepth = 7.2f;
    static constexpr float planScale = 0.82f;

    void init(citylab::Context& ctx, const glm::vec3& position, GLuint concrete);
    void draw(bool detailed) const;
    const glm::vec3& position() const { return position_; }

private:
    glm::vec3 position_{0.0f};
    GLuint numberAtlas_ = 0;
    GLuint concrete_ = 0;
};

}  // namespace team07
