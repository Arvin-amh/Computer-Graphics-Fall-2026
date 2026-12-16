#pragma once

#include <citylab/CityLab.h>

namespace team09 {

struct Color { float r, g, b; };

namespace palette {  
constexpr Color kWall{0.93f, 0.91f, 0.87f};
constexpr Color kWallShade{0.78f, 0.74f, 0.68f};
constexpr Color kCharcoal{0.17f, 0.18f, 0.21f};
constexpr Color kSlate{0.33f, 0.35f, 0.39f};
constexpr Color kStone{0.62f, 0.59f, 0.54f};
constexpr Color kMarble{0.72f, 0.70f, 0.67f};
constexpr Color kFloorStone{0.50f, 0.47f, 0.43f};  
constexpr Color kGold{0.83f, 0.66f, 0.34f};
constexpr Color kWalnut{0.36f, 0.22f, 0.13f};
constexpr Color kOak{0.62f, 0.44f, 0.26f};
constexpr Color kTeal{0.06f, 0.40f, 0.43f};
constexpr Color kCoral{0.82f, 0.38f, 0.29f};
constexpr Color kSand{0.80f, 0.70f, 0.54f};
constexpr Color kGlass{0.14f, 0.33f, 0.44f};
constexpr Color kGlassLight{0.48f, 0.72f, 0.78f};
constexpr Color kWarmLight{1.00f, 0.80f, 0.45f};
constexpr Color kAqua{0.30f, 0.85f, 0.90f};
constexpr Color kWhite{0.94f, 0.94f, 0.92f};
constexpr Color kLeaf{0.20f, 0.45f, 0.22f};
constexpr Color kSolar{0.07f, 0.11f, 0.28f};
constexpr Color kDeck{0.58f, 0.43f, 0.29f};
constexpr Color kSkin{0.86f, 0.65f, 0.50f};
constexpr Color kSteel{0.68f, 0.70f, 0.74f};
} 

inline void setColor(const Color& c) { glColor3f(c.r, c.g, c.b); }

inline void unitBlock() {
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);  glVertex3f(-.5f, -.5f, .5f);  glVertex3f(.5f, -.5f, .5f);  glVertex3f(.5f, .5f, .5f);  glVertex3f(-.5f, .5f, .5f);
    glNormal3f(0, 0, -1); glVertex3f(.5f, -.5f, -.5f);  glVertex3f(-.5f, -.5f, -.5f); glVertex3f(-.5f, .5f, -.5f); glVertex3f(.5f, .5f, -.5f);
    glNormal3f(1, 0, 0);  glVertex3f(.5f, -.5f, .5f);   glVertex3f(.5f, -.5f, -.5f);  glVertex3f(.5f, .5f, -.5f);  glVertex3f(.5f, .5f, .5f);
    glNormal3f(-1, 0, 0); glVertex3f(-.5f, -.5f, -.5f); glVertex3f(-.5f, -.5f, .5f);  glVertex3f(-.5f, .5f, .5f);  glVertex3f(-.5f, .5f, -.5f);
    glNormal3f(0, 1, 0);  glVertex3f(-.5f, .5f, .5f);   glVertex3f(.5f, .5f, .5f);    glVertex3f(.5f, .5f, -.5f);  glVertex3f(-.5f, .5f, -.5f);
    glEnd();
}

// The unit box translated to (x, y, z) and scaled to w x h x d: M = T * S.
inline void block(const Color& c, float x, float y, float z, float w, float h, float d) {
    setColor(c);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(w, h, d);
    unitBlock();
    glPopMatrix();
}

// The same box with all six faces, for things also seen from below 
inline void solid(const Color& c, float x, float y, float z, float w, float h, float d) {
    setColor(c);
    glPushMatrix();
    glTranslatef(x, y, z);
    citylab::shapes::box(w, h, d);
    glPopMatrix();
}

// A ceiling: one quad at height y facing down, so it is lit from the room below.
inline void ceiling(const Color& c, float x0, float x1, float z0, float z1, float y) {
    setColor(c);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(x0, y, z0);
    glVertex3f(x1, y, z0);
    glVertex3f(x1, y, z1);
    glVertex3f(x0, y, z1);
    glEnd();
}

// Surfaces that shine by themselves (lamps, LED lines), also at night.
inline void setGlow(const Color& c, float amount) {
    const GLfloat emission[4] = {c.r * amount, c.g * amount, c.b * amount, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
}

inline void lamp(const Color& c, float x, float y, float z, float w, float h, float d, float amount = 0.7f) {
    setGlow(c, amount);
    block(c, x, y, z, w, h, d);
    setGlow(c, 0.0f);
}

// An upright cylinder whose base is at (x, y, z).
inline void post(const Color& c, float x, float y, float z, float radius, float height, int slices = 8) {
    setColor(c);
    glPushMatrix();
    glTranslatef(x, y, z);
    citylab::shapes::cylinder(radius, height, slices);
    glPopMatrix();
}

// Transparent glass is drawn after everything solid, between these two calls.
inline void beginGlass() {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
}
inline void endGlass() {
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}
inline void pane(float x, float y, float z, float w, float h, float d) {
    glColor4f(0.45f, 0.75f, 0.85f, 0.26f);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(w, h, d);
    citylab::shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

} 
