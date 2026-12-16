#include "Concourse.h"
#include "Surfaces.h"

namespace team07 {
namespace {
using namespace surface;
constexpr float aisle = 2.65f;
constexpr V bronze{.72f, .59f, .34f}, pale{1, .98f, .8f}, stone{.49f, .65f, .56f}, ink{.023f, .047f, .038f};
constexpr V light{.68f, 1, .75f};
constexpr Block terminal{{aisle, .52f, -5.7f}, {3.24f, 1.04f, .97f}};
constexpr Block booth{{-5.3f, .62f, -6.96f}, {2.54f, 1.24f, .89f}};

template <class Visit>
void columns(Visit visit) {
    for (float side : {-1.f, 1.f})
        for (float z : {-3.85f, -.5f, 2.85f}) visit(aisle + side * 2.35f, z);
}

void pillar(const Finishes& f, float x, float z) {
    block({x, 1.57f, z}, {.78f, 3.14f, .78f}, stone, f.marble, 1.72f);
    for (float y : {.16f, 2.98f}) {
        block({x, y, z}, {.97f, .29f, .97f}, stone, f.marble);
        block({x, y < 1 ? .318f : 2.813f, z}, {.9f, .038f, .9f}, bronze);
    }
    for (float i : {-.35f, .35f})
        for (float j : {-.35f, .35f}) block({x + i, 1.57f, z + j}, {.094f, 2.45f, .094f}, bronze * .77f);
}

// Independently scrolling ribbons share one tiled sheet of glyphs.
void stream(const Finishes& f, float time, float x, float z, float width, int count) {
    for (int i = 0; i < count; i++) {
        const float u = width / count;
        const float scroll = time * (.047f + .018f * ((i * 7) % 6)) + i * .231f;
        const float left = x - width * .5f + i * u;
        quad(f.code, {left, .16f, z}, {u, 0, 0}, {0, 2.74f, 0}, light, white, u * .24f, .65f, i * .17f, scroll);
        glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_ONE, GL_ONE);
        quad(f.code, {left, .022f, z}, {u, 0, 0}, {0, 0, 1.91f}, light * .62f, ink, u * .24f, .49f, i * .17f, scroll);
        glPopAttrib();
    }
}

void lift(const Finishes& f, float z) {
    const ModelMatrix doors;
    glTranslatef(7.78f, 0, z);
    glRotatef(-90, 0, 1, 0);
    for (float s : {-1.f, 1.f}) {
        block({s * 1.04f, 1.34f, .065f}, {.16f, 2.68f, .18f}, bronze);
        block({s * .48f, 1.26f, 0}, {.939f, 2.5f, .07f}, {.31f, .39f, .34f});
        for (float x : {.08f, .85f}) block({s * x, 1.27f, .044f}, {.016f, 2.27f, .014f}, bronze);
        for (float y : {.14f, 2.40f}) block({s * .46f, y, .045f}, {.78f, .015f, .018f}, bronze);
    }
    block({0, 2.61f, .06f}, {2.28f, .22f, .17f}, bronze);
    drawSign(f.signs, 31, {0, 2.64f, .153f}, .6f);
    block({1.34f, 1.18f, .05f}, {.14f, .39f, .09f}, bronze);
    for (float y : {1.25f, 1.11f}) block({1.34f, y, .111f}, {.075f, .061f, .037f}, y > 1.2f ? light : ink);
}

void operatorDesk(const Finishes& f, float time) {
    block(terminal.center, terminal.size, stone, f.marble);
    block({aisle, .24f, -5.2f}, {3.05f, .04f, .04f}, bronze);
    block({aisle, 1.05f, -5.7f}, {3.41f, .064f, 1.08f}, bronze);
    for (int i = -1; i <= 1; i++) {
        const ModelMatrix screen;
        glTranslatef(aisle + i * .98f, 1.10f, -5.67f + .21f * i * i);
        glRotatef(-i * 27.f, 0, 1, 0);
        block({0, .32f, 0}, {.87f, .62f, .53f}, {.25f, .31f, .26f});
        block({0, .34f, .26f}, {.81f, .46f, .047f}, ink);
        if (i == 0)
            drawSign(f.signs, 30, {0, .34f, .29f}, .73f);
        else
            quad(f.code, {-.36f, .15f, .29f}, {.72f, 0, 0}, {0, .38f, 0}, light, white, .49f, .31f, i * .19f,
                 time * .14f);
        block({.31f, .061f, .27f}, {.04f, .02f, .011f}, light);
    }
    block({aisle, 1.105f, -5.255f}, {.7f, .043f, .19f}, ink);
    for (int i = 0; i < 4; i++) horizontal(f.panels, aisle, 1.13f, -5.318f + .04f * i, .61f, .029f, steel, .086f);
    block(booth.center, booth.size, stone, f.marble);
    block({-5.3f, 1.25f, -6.96f}, {2.65f, .061f, 1}, bronze);
    // Desk telephone with a coiled cord.
    block({-5.3f, 1.36f, -6.85f}, {.48f, .16f, .45f}, ink);
    block({-5.3f, 1.535f, -7.f}, {.64f, .082f, .11f}, dark);
    for (float x : {-5.56f, -5.04f}) block({x, 1.49f, -7}, {.14f, .15f, .15f}, ink);
    for (int i = 0; i < 12; i++)
        block({-5.38f + .08f * (i % 3), 1.45f, -6.89f + .064f * (i / 3)}, {.064f, .021f, .046f}, steel);
    for (int i = 0; i < 16; i++) block({-5.62f - (i % 2) * .025f, 1.31f, -7.f + i * .022f}, {.067f, .044f, .022f}, ink);
    drawSign(f.signs, 30, {-5.3f, 2.1f, -7.76f}, 1.6f);
}
}  // namespace

void addConcourseColliders(citylab::Context& ctx, const V& origin) {
    columns([&](float x, float z) { addBlockCollider(ctx, origin, {{x, 1.57f, z}, {.91f, 3.14f, .91f}}); });
    addBlockCollider(ctx, origin, terminal);
    addBlockCollider(ctx, origin, booth);
}

void drawConcourse(const Finishes& f, float time) {
    for (float x : {-7.71f, 7.71f})
        for (float z : {-7.71f, 7.71f}) block({x, 1.57f, z}, {.25f, 3.14f, .25f}, stone, f.marble);
    columns([&](float x, float z) { pillar(f, x, z); });
    for (float x : {aisle - 1.6f, aisle + 1.6f}) {
        for (float dx : {-.042f, .042f}) horizontal(0, x + dx, .025f, 0, .022f, 15.54f, bronze, .5f);
        block({x, 3.09f, 0}, {.11f, .065f, 15.6f}, bronze);
    }
    for (int i = 0; i < 8; i++) {
        const float z = -6.66f + i * 1.9f;
        block({aisle, 3.087f, z}, {2.78f, .09f, 1.47f}, bronze * .71f);
        horizontal(f.lights, aisle, 3.037f, z, 2.63f, 1.34f, pale, 1.32f);
        glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_ONE, GL_ONE);
        horizontal(f.lights, aisle, .019f, z, 2.61f, 1.32f, {.069f, .095f, .069f}, 1.32f);
        glPopAttrib();
    }
    for (float z : {-3.85f, -.5f, 2.85f}) lift(f, z);
    stream(f, time, aisle, -7.75f, 9.92f, 19);
    {
        const ModelMatrix rear;
        glRotatef(180, 0, 1, 0);
        stream(f, time, -aisle, -7.75f, 8.35f, 16);
    }
    for (float x : {aisle - 2, aisle + 2}) block({x, 1.57f, -7.68f}, {.06f, 2.84f, .07f}, bronze);
    block({aisle, 2.18f, -7.67f}, {3.01f, 1.52f, .06f}, bronze);
    drawSign(f.signs, 29, {aisle, 2.18f, -7.63f}, 2.93f);
    operatorDesk(f, time);
}
}  // namespace team07
