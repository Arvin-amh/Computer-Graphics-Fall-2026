#include "Interiors.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "CellConcrete.h"
#include "Concourse.h"
#include "Penthouse.h"
#include "Surfaces.h"

namespace team07 {
namespace {
using namespace surface;

enum class Pattern { Paper, Panel, Ceiling };
GLuint pattern(citylab::Context& ctx, Pattern kind) {
    constexpr int side = 512;
    std::vector<unsigned char> data(side * side * 4, 255);
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            const int grain = ((x * 37 + y * 17) ^ (x * y) ^ (x * 3 + y * 5)) % 16;
            int value = 221 + grain;
            if (kind == Pattern::Paper) {
                const int fold = std::abs(x % 64 - 32);
                if ((y + fold) % 48 < 9 || (y + fold) % 48 == 13) value -= 23;
                if (x % 64 < 2) value -= 12;
                value += static_cast<int>(9 * std::sin(x * .08 + y * .041));
            } else if (kind == Pattern::Panel) {
                const int i = x % 256, j = y % 256;
                if (i < 4 || j < 4)
                    value = 82;
                else if (i < 7 || j < 7)
                    value = 174;
                else if (i > 252 || j > 252)
                    value = 254;
                else if (std::abs(i - 129) > 111 && std::abs(j - 129) > 111)
                    value -= 26;
            } else {
                const float dx = (x - 256) / 256.f, dy = (y - 256) / 256.f;
                value = 126 + grain + static_cast<int>(82 * std::exp(-3 * (dx * dx + dy * dy)));
                if (x % 64 < 2 || y % 128 < 2) value -= 64;
                if (x > 193 && x < 319 && y > 190 && y < 322)
                    value = (x < 198 || x > 314 || y < 195 || y > 317) ? 88 : (x % 13 < 2 ? 226 : 255);
            }
            const int i = (y * side + x) * 4;
            data[i] = data[i + 1] = data[i + 2] = static_cast<unsigned char>(value);
        }
    }
    return ctx.createTexture(side, side, data.data());
}

constexpr V sand{.88f, .82f, .64f}, oak{.72f, .58f, .45f}, teal{.18f, .36f, .37f};
constexpr V blue{.16f, .80f, 1}, orange{1, .48f, .10f}, red{1, .095f, .058f};
constexpr V gold{1, .54f, .23f};
constexpr V ink{.09f, .08f, .17f};
constexpr float height = 3.14f;

// Physical footprints are shared by registration and rendering. The stairwell
// stays clear on the west side, opening towards the directory at the landing.
template <class Visit>
void layout(int level, Visit visit) {
    const auto wall = [&](float x, float z, float w, float d) {
        visit(Block{{x, height / 2, z}, {w, height, d}}, true);
    };
    const auto prop = [&](float x, float z, float w, float d, float h) {
        visit(Block{{x, h / 2, z}, {w, h, d}}, false);
    };
    if (level == 2) {
        wall(-1.95f, -1.5f, .16f, 12.6f);
        wall(-.47f, 1.1f, 2.96f, .16f);
        wall(2.925f, 1.1f, 1.47f, .16f);
        wall(6.32f, 1.1f, 2.96f, .16f);
        wall(1.45f, -3.48f, .15f, 5.1f);
        wall(4.5f, -3.48f, .15f, 5.1f);
        wall(3, -1, 3.1f, .16f);
        prop(-.65f, 3.8f, .92f, 3, .88f);
        prop(6.6f, 4.3f, .92f, 4, .88f);
        prop(3, -5.51f, 2.6f, .88f, .91f);
    } else if (level == 3) {
        wall(-1.95f, -3.8f, .32f, 8);
        wall(3, -4.78f, 9.62f, .42f);
        wall(7.28f, 1, .58f, 7);
        prop(1.3f, .18f, 1.63f, 1.63f, 1.34f);
        prop(5.5f, 3.68f, 1.54f, .9f, 1.1f);
    } else if (level == 4) {
        for (float x : {-1.1f, 6.7f}) {
            for (float z : {-3.f, 2.f}) wall(x, z, 1.16f, 1.16f);
        }
        wall(2.8f, -6.55f, 10, .6f);
        prop(2.8f, -1.8f, 3.1f, 2.68f, .65f);
        prop(7.42f, 4.58f, .82f, 3.3f, 2.6f);
    }
}

void frame(float x, float z, float width, float h, V color) {
    for (float side : {-1.f, 1.f}) block({x + side * width / 2, h / 2, z}, {.085f, h, .10f}, color);
    block({x, h, z}, {width + .085f, .10f, .10f}, color);
}

void workstation(const Finishes& f, float x, float z, float yaw) {
    const ModelMatrix desk;
    glTranslatef(x, 0, z);
    glRotatef(yaw, 0, 1, 0);
    block({0, .775f, 0}, {1.41f, .07f, .82f}, oak, f.wood);
    for (float side : {-1.f, 1.f}) {
        block({side * .565f, .39f, 0}, {.23f, .71f, .7f}, steel);
        for (float y : {.22f, .52f}) block({side * .565f, y, .36f}, {.1f, .035f, .03f}, dark);
    }
    block({0, .87f, -.09f}, {.44f, .11f, .44f}, sand);
    block({0, 1.16f, -.09f}, {.59f, .48f, .44f}, sand);
    drawSign(f.signs, 8, {0, 1.165f, .134f}, .51f);
    block({0, .826f, .27f}, {.48f, .03f, .15f}, sand);
    for (int i = 0; i < 4; i++) block({0, .845f, .215f + i * .034f}, {.44f, .008f, .022f}, steel);
    block({.49f, .855f, .045f}, {.27f, .09f, .38f}, white);
    block({.07f, .47f, .79f}, {.49f, .10f, .51f}, teal);
    block({.07f, .72f, 1.01f}, {.49f, .52f, .085f}, teal);
    block({.07f, .24f, .79f}, {.085f, .45f, .085f}, dark);
    for (int i = 0; i < 2; i++) block({.07f, .058f, .79f}, {i ? .52f : .08f, .07f, i ? .08f : .52f}, dark);
}

void decisions(const Finishes& f) {
    for (int i = 0; i < 2; i++) workstation(f, -.65f, 3.11f + i * 1.46f, 90);
    for (int i = 0; i < 3; i++) workstation(f, 6.6f, 2.94f + i * 1.46f, -90);
    workstation(f, 3, -5.5f, 180);
    for (int i = 0; i < 4; i++) {
        const float x = i == 0 ? -1.10f : 6.07f;
        if (i == 1 || i == 2) continue;
        frame(x, 1.22f, 1.05f, 2.32f, dark);
        block({x, 1.15f, 1.207f}, {1, 2.30f, .06f}, oak, f.wood);
        drawSign(f.signs, i + 4, {x, 1.67f, 1.244f}, .43f);
        block({x + .36f, 1, 1.27f}, {.14f, .046f, .075f}, steel);
    }
    for (float x : {1.60f, 4.25f}) {
        frame(x, 1.16f, 1.18f, 2.36f, dark);
        frame(x, 1.04f, 1.18f, 2.36f, dark);
        block({x, 2.77f, 1.1f}, {1.18f, .75f, .16f}, sand);
        drawSign(f.signs, x < 3 ? 5 : 6, {x, 2.68f, 1.194f}, .7f);
        const float hinge = x < 3 ? x - .52f : x + .52f;
        block({hinge, 1.16f, .55f}, {.055f, 2.3f, 1.04f}, oak, f.wood);
        block({hinge, 1.f, .13f}, {.18f, .065f, .063f}, steel);
    }
    drawSign(f.signs, 10, {2.92f, 1.61f, 1.195f}, 1.15f);
    for (float x : {-.47f, 2.925f, 6.32f}) {
        const float w = x > 2 && x < 4 ? 1.47f : 2.96f;
        block({x, .082f, 1.199f}, {w, .14f, .025f}, dark);
    }
    drawSign(f.signs, 10, {3, 1.55f, -.91f}, 1.37f);
    for (float x : {-.7f, 6.1f}) {
        block({x, 1.55f, -7.72f}, {1.64f, .94f, .08f}, teal);
        drawSign(f.signs, 9, {x, 1.55f, -7.67f}, 1.52f);
    }
    for (float z : {-5.5f, -3.5f, -1.5f, 1.f, 3.7f}) block({-1.85f, 1.16f, z}, {.07f, .09f, 1.96f}, oak, f.wood);
}

void glowPool(V p, V light, float radius) {
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(light.x, light.y, light.z, .54f);
    glVertex3fv(&p.x);
    glColor4f(light.x, light.y, light.z, 0);
    for (int i = 0; i <= 40; ++i) {
        const float a = i * .15707963f;
        glVertex3f(p.x + std::cos(a) * radius, p.y, p.z + std::sin(a) * radius);
    }
    glEnd();
    glPopAttrib();
}

void aperture(float x, float y, float z, V hue, float time) {
    const ModelMatrix portal;
    glTranslatef(x, y, z);
    glScalef(.94f, 1.27f, 1);
    for (int ring = 0; ring < 10; ++ring) {
        const float r = 1.15f - .12f * ring;
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 64; i++) {
            const float a = i * .09817477f;
            const float shimmer = .7f + .27f * std::cos(5 * a + time * 2 + ring * .6f);
            const V c = hue * (ring == 0 ? .31f : ring == 1 ? 1.1f : .14f + shimmer * .36f);
            const V d = ring == 1 ? white : hue * (ring == 0 ? .8f : .27f + shimmer * .1f);
            glColor3fv(&c.x);
            glVertex3f(r * std::cos(a), r * std::sin(a), ring * .001f);
            glColor3fv(&d.x);
            glVertex3f((r - .12f) * std::cos(a), (r - .12f) * std::sin(a), ring * .001f);
        }
        glEnd();
    }
    for (int arc = 0; arc < 9; arc++) {
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= 34; j++) {
            const float a = arc * 2.4f + time * .97f + j * .058f;
            const float r = .94f - .009f * j * (1 + .21f * std::sin(arc + time));
            const float k = 1 - j / 34.f;
            const V c = white * k * .64f + hue * .6f;
            glColor3fv(&c.x);
            glVertex3f(r * std::cos(a), r * std::sin(a), .015f);
            glVertex3f((r + .021f * k) * std::cos(a), (r + .021f * k) * std::sin(a), .015f);
        }
        glEnd();
    }
    for (int i = 0; i < 32; i++) {
        const float a = i * 2.4f + time * .6f;
        const float r = .5f + .49f * std::sin(i * 6.4f + time);
        block({r * std::cos(a), r * std::sin(a), .026f}, {.025f, .023f, .021f}, hue);
    }
}

void laboratory(const Finishes& f, float time) {
    aperture(.36f, 1.56f, -4.54f, blue, time);
    aperture(5.74f, 1.56f, -4.54f, orange, -time);
    glowPool({.36f, .023f, -4.47f}, blue, 2.63f);
    glowPool({5.74f, .023f, -4.47f}, orange, 2.63f);
    drawSign(f.signs, 11, {3, 1.8f, -4.546f}, 1.95f);
    drawSign(f.signs, 12, {3, .85f, -4.539f}, 1.18f);
    for (int i = 0; i < 21; i++) {
        horizontal(0, 1.3f + i * .21f, .031f, 1.45f, .115f, .115f, i < 11 ? blue : orange, 1);
        if (i < 11) horizontal(0, 5.5f, .031f, 1.45f + i * .21f, .115f, .115f, orange, 1);
    }
    block({1.3f, .105f, .18f}, {1.66f, .18f, 1.66f}, dark);
    block({1.3f, .212f, .18f}, {1.49f, .09f, 1.49f}, orange);
    block({1.3f, .76f, .18f}, {1.08f, 1.06f, 1.08f}, steel, f.panels);
    for (float i : {-1.f, 1.f})
        for (float j : {-1.f, 1.f})
            for (float k : {-1.f, 1.f})
                block({1.3f + i * .45f, .76f + j * .45f, .18f + k * .45f}, {.3f, .3f, .3f}, white);
    block({1.3f, .76f, .737f}, {.53f, .53f, .03f}, blue);
    block({5.5f, .45f, 3.68f}, {1.23f, .87f, .57f}, steel);
    block({5.5f, .94f, 3.68f}, {1.54f, .15f, .86f}, white);
    block({5.5f, 1.08f, 3.68f}, {.54f, .15f, .54f}, red);
    for (float z : {-1.68f, 1.69f, 5.f}) {
        block({3, 3.05f, z}, {9.6f, .13f, .44f}, dark);
        block({3, 2.97f, z}, {9.28f, .028f, .32f}, white);
    }
    for (int i = 0; i < 7; ++i) {
        block({6.966f, 1.53f, -1.86f + i * .93f}, {.06f, 2.12f, .89f}, V{.22f, .38f, .48f});
        block({6.926f, 2.51f, -1.86f + i * .93f}, {.04f, .05f, .86f}, blue);
    }
}

void bureau(const Finishes& f, float time) {
    horizontal(f.carpet, 2.8f, .035f, .8f, 3.8f, 13.6f, {.59f, .07f, .05f}, 2);
    for (float x : {1.f, 4.6f}) {
        horizontal(0, x, .042f, .8f, .023f, 13.6f, {.79f, .52f, .27f}, 1);
        glowPool({x, .046f, -1.8f}, red, 2.22f);
    }
    for (float x : {-.95f, 6.55f}) {
        for (int i = 0; i < 4; i++) {
            block({x, 3.01f, 5.f - 3.2f * i}, {.42f, .24f, 2.6f}, dark);
            block({x, 2.88f, 5.f - 3.2f * i}, {.34f, .03f, 2.54f}, red);
        }
    }
    for (int i = 0; i < 23; i++) {
        const float x = -1.6f + i * .4f;
        block({x, 1.55f, -6.14f}, {.24f, 3.1f, .21f}, V{.31f, .20f, .21f}, f.concrete);
        block({x + .17f, 1.55f, -6.19f}, {.052f, 3.1f, .05f}, red);
    }
    for (float x : {-1.1f, 6.7f})
        for (float z : {-3.f, 2.f}) {
            block({x, 2.75f, z}, {1.2f, .09f, 1.2f}, red);
            drawSign(f.signs, 13, {x, 1.64f, z + .59f}, .94f);
        }
    block({2.8f, .29f, -1.8f}, {3.1f, .58f, 2.68f}, steel, f.concrete);
    block({2.8f, .63f, -1.8f}, {2.65f, .10f, 2.22f}, red);
    {
        const ModelMatrix stone;
        glTranslatef(2.8f, 1.9f + .095f * std::sin(time), -1.8f);
        glRotatef(26 + time * 14, 0, 1, 0);
        glBegin(GL_TRIANGLES);
        for (int i = 0; i < 4; i++) {
            glColor3f(i % 2 ? .18f : .038f, .03f, .052f);
            glVertex3f(0, -.96f, 0);
            glVertex3f(i < 2 ? 1.f : -1.f, .8f, (i == 0 || i == 3) ? 1.f : -1.f);
            glVertex3f((i == 0 || i == 3) ? 1.f : -1.f, .8f, i < 2 ? -1.f : 1.f);
        }
        glEnd();
        block({0, .81f, 0}, {2, .025f, 2}, dark);
    }
    for (int i = 0; i < 37; i++) {
        const ModelMatrix page;
        const float a = 2.4f * i + time * .24f;
        glTranslatef(2.8f + 2.33f * std::cos(a), .38f + std::fmod(i * .73f + time * .18f, 2.46f),
                     -1.8f + 2.21f * std::sin(a));
        glRotatef(a * 57.3f, 0, 1, 0);
        glRotatef(23 + 40 * std::sin(time + i), 1, 0, 0);
        drawSign(f.signs, 14, {}, .33f);
    }
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 5; i++) {
            const float y = .29f + i * .51f, z = 3.36f + j * .81f;
            block({7.43f, y, z}, {.8f, .49f, .78f}, steel);
            block({7.01f, y, z}, {.055f, .075f, .23f}, dark);
            block({7.01f, y + .125f, z}, {.016f, .081f, .29f}, sand);
        }
}

}  // namespace

void Finishes::init(citylab::Context& ctx, const ScrantonOffice& office) {
    marble = ctx.loadTexture("assets/onyx.png");
    code = ctx.loadTexture("assets/stream.png");
    signs = ctx.loadTexture("assets/levels.png");
    moon = ctx.loadTexture("assets/moonrise.png");
    district = ctx.loadTexture("assets/neon-district.png");
    wallpaper = pattern(ctx, Pattern::Paper);
    panels = pattern(ctx, Pattern::Panel);
    lights = pattern(ctx, Pattern::Ceiling);
    concrete = createCellConcrete(ctx);
    carpet = office.carpet;
    wood = office.wood;
    ceiling = office.ceiling;
}

void drawSign(GLuint atlas, int index, V center, float width, float angle) {
    const ModelMatrix sign;
    glTranslatef(center.x, center.y, center.z);
    glRotatef(angle, 0, 1, 0);
    quad(atlas, {-width * .5f, -width * .25f, 0}, {width, 0, 0}, {0, width * .5f, 0}, white, white, .246f, .121f,
         (index % 4) * .25f + .002f, 1 - (index / 4 + 1) * .125f + .002f);
}

void addLevelColliders(citylab::Context& ctx, int level, const V& origin) {
    if (level == 5) return addConcourseColliders(ctx, origin);
    if (level == 6) return addPenthouseColliders(ctx, origin);
    layout(level, [&](const Block& b, bool) { addBlockCollider(ctx, origin, b); });
}

void drawLevel(const Finishes& f, int level, double time, const V& eye) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    const bool matrix = level == 5;
    const bool office = level == 2, lab = level == 3, archive = level == 4;
    const V wall = matrix    ? V(.35f, .48f, .42f)
                   : office  ? sand
                   : lab     ? V(.96f, .99f, 1)
                   : archive ? V(.67f, .58f, .55f)
                             : ink;
    const V floor = matrix    ? V(.54f, .67f, .60f)
                    : office  ? V(.48f, .64f, .62f)
                    : lab     ? V(.57f, .63f, .65f)
                    : archive ? V(.48f, .43f, .42f)
                              : V(.26f, .26f, .40f);
    const GLuint material = matrix ? f.marble : office ? f.wallpaper : archive ? f.concrete : f.panels;
    const GLuint ground = matrix ? f.marble : office ? f.carpet : archive ? f.concrete : f.panels;
    const V glow = matrix ? V(.94f, .87f, .62f) : office ? sand : lab ? blue : archive ? red : gold;
    const int id = matrix ? 28 : office ? 0 : lab ? 1 : archive ? 2 : 3;
    const auto deck = [&](float x, float z, float w, float d) {
        horizontal(ground, x, .014f, z, w, d, floor, 2.4f);
        horizontal(office ? f.ceiling : material, x, height, z, w, d, office ? white : wall * .74f, 2.4f);
    };
    deck(0, 5.04f, 15.7f, 5.60f);
    deck(0, -5.26f, 15.7f, 5.16f);
    deck(2.56f, -.22f, 10.54f, 4.92f);
    deck(-7.23f, -.22f, 1.24f, 4.92f);
    for (int i = 0; i < 4; i++) {
        const ModelMatrix facing;
        glRotatef(90.f * i, 0, 1, 0);
        block({0, height / 2, -7.88f}, {15.9f, height, .12f}, wall, material, 2.4f);
        block({0, .088f, -7.8f}, {15.64f, .15f, .06f}, dark);
        block({0, 2.97f, -7.79f}, {15.6f, .065f, .07f}, glow);
        if (i == 2) drawSign(f.signs, id, {4.1f, 1.74f, -7.78f}, 2.48f);
    }
    layout(level, [&](const Block& b, bool partition) {
        if (partition) block(b.center, b.size, wall, material, 2.4f);
    });
    if (office)
        decisions(f);
    else if (lab)
        laboratory(f, static_cast<float>(time));
    else if (archive)
        bureau(f, static_cast<float>(time));
    else if (matrix)
        drawConcourse(f, static_cast<float>(time));
    else
        drawPenthouse(f, eye, static_cast<float>(time));
    glPopAttrib();
}

}  // namespace team07
