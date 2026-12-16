#pragma once

#include <citylab/CityLab.h>

namespace team21 {

struct Color {
    float red, green, blue;
};

inline constexpr Color stone{0.72f, 0.66f, 0.56f};
inline constexpr Color trim{0.86f, 0.80f, 0.69f};
inline constexpr Color baseStone{0.52f, 0.49f, 0.43f};
inline constexpr Color roof{0.28f, 0.28f, 0.25f};
inline constexpr Color metal{0.16f, 0.20f, 0.19f};
inline constexpr Color glass{0.15f, 0.23f, 0.25f};

constexpr Color warmWhite(float intensity) {
    return {intensity, 0.91f * intensity, 0.77f * intensity};
}

inline void color(Color value) {
    glColor3f(value.red, value.green, value.blue);
}

inline void emission(Color value) {
    const GLfloat rgba[] = {value.red, value.green, value.blue, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, rgba);
}

enum class Accent : GLubyte {
    off, stone, clockBrow, dial, lens, entranceLens, pavilionWall, pavilionTrim, water
};

struct Appearance {
    bool night;
};

constexpr float accentStrength(Accent accent) {
    constexpr float strengths[] = {0, 0.23f, 0.39f, 0.60f, 0.69f, 0.57f, 0.10f, 0.20f, 0.09f};
    return strengths[static_cast<GLubyte>(accent)];
}

inline void glow(const Appearance& appearance, Accent accent) {
    if (appearance.night) emission(warmWhite(accentStrength(accent)));
}

inline void boxFaces(float x, float y, float z, float w, float h, float d) {
    // All coordinates are in the parent's frame. These untextured details
    // can submit their six faces without a stack operation for every box.
    const float left = x - w / 2, right = x + w / 2;
    const float low = y - h / 2, high = y + h / 2;
    const float back = z - d / 2, front = z + d / 2;
    const GLfloat corners[8][3] = {
        {left, low, front}, {right, low, front}, {right, high, front}, {left, high, front},
        {left, low, back}, {right, low, back}, {right, high, back}, {left, high, back},
    };
    constexpr GLfloat normals[6][3] = {
        {0, 0, 1}, {0, 0, -1}, {1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0},
    };
    constexpr int faces[6][4] = {
        {0, 1, 2, 3}, {5, 4, 7, 6}, {1, 5, 6, 2}, {4, 0, 3, 7}, {3, 2, 6, 7}, {4, 5, 1, 0},
    };
    for (int face = 0; face < 6; ++face) {
        glNormal3fv(normals[face]);
        for (int point : faces[face]) glVertex3fv(corners[point]);
    }
}

inline void box(float x, float y, float z, float w, float h, float d, Color finish) {
    color(finish);
    glBegin(GL_QUADS);
    boxFaces(x, y, z, w, h, d);
    glEnd();
}

inline void scaledBox(float x, float y, float z, float w, float h, float d, Color finish) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(w, h, d);
    color(finish);
    citylab::shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

inline void rectangle(float x, float y, float z, float width, float depth, Color finish) {
    glPushMatrix();
    glTranslatef(x, y, z);
    color(finish);
    citylab::shapes::plane(width, depth);
    glPopMatrix();
}

}  // namespace team21
