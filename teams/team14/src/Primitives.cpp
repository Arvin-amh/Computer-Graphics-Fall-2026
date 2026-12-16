#include "Primitives.h"

namespace team14 {

using namespace citylab;

void block(float w, float h, float d) {
    glPushMatrix();
    glTranslatef(0.0f, h * 0.5f, 0.0f);
    glScalef(w, h, d);  // non-uniform scale of a unit cube
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void blockAt(const glm::vec3& base, float w, float h, float d) {
    glPushMatrix();
    glTranslatef(base.x, base.y, base.z);
    block(w, h, d);
    glPopMatrix();
}

void patch(float x0, float z0, float x1, float z1, float y) {
    glPushMatrix();
    glTranslatef((x0 + x1) * 0.5f, y, (z0 + z1) * 0.5f);
    shapes::plane(x1 - x0, z1 - z0);
    glPopMatrix();
}

void railing(float length, float height, float spacing) {
    constexpr float kPost = 0.06f;
    const int posts = static_cast<int>(length / spacing) + 1;
    const float step = length / static_cast<float>(posts - 1);
    for (int i = 0; i < posts; ++i) blockAt({-length * 0.5f + step * static_cast<float>(i), 0.0f, 0.0f}, kPost, height, kPost);
    blockAt({0.0f, height - kPost, 0.0f}, length, kPost, kPost * 1.5f);
    blockAt({0.0f, height * 0.5f, 0.0f}, length, kPost * 0.6f, kPost * 0.6f);
}

void ladder(float height, float width) {
    constexpr float kRail = 0.06f, kRungSpacing = 0.3f;
    blockAt({-width * 0.5f, 0.0f, 0.0f}, kRail, height, kRail);
    blockAt({width * 0.5f, 0.0f, 0.0f}, kRail, height, kRail);
    for (float y = kRungSpacing; y < height; y += kRungSpacing) blockAt({0.0f, y, 0.0f}, width, 0.04f, 0.04f);
}

void beginTransparent(const Color& c) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    setColor(c);
}

void endTransparent() {
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

}  // namespace team14
