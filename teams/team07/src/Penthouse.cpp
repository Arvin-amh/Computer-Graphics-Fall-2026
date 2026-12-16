#include "Penthouse.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "Surfaces.h"

namespace team07 {
namespace {
using namespace surface;
constexpr float tau = 6.2831853f;
constexpr V graphite{.085f, .10f, .16f}, slate{.19f, .24f, .37f}, walnut{.68f, .44f, .42f};
constexpr V ice{.49f, .86f, 1}, amber{1, .58f, .26f}, linen{.76f, .81f, .94f}, lilac{.39f, .39f, .61f};
constexpr V blueLight{.15f, .52f, .99f};
constexpr float bedX = 2.36f;
constexpr std::array<Block, 8> furniture{{{{bedX, .36f, -2.36f}, {3.5f, .72f, 3.12f}},
                                          {{bedX, .56f, -.89f}, {5.4f, 1.12f, .2f}},
                                          {{-2.30f, 1.57f, -.24f}, {.16f, 3.14f, 5.25f}},
                                          {{6.73f, .48f, 2.77f}, {1.31f, .96f, 4.22f}},
                                          {{4.35f, .25f, 2.67f}, {1.55f, .5f, 1.55f}},
                                          {{2.06f, .54f, 7.23f}, {6.8f, 1.08f, 1.05f}},
                                          {{-2.98f, 1.42f, -5.66f}, {1.14f, 2.84f, 4.14f}},
                                          {{5.55f, .32f, -1.05f}, {.65f, .64f, .65f}}}};

void pool(V p, float rx, float rz, V color, float alpha) {
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(color.x, color.y, color.z, alpha);
    glVertex3fv(&p.x);
    glColor4f(color.x, color.y, color.z, 0);
    for (int i = 0; i <= 48; i++) {
        const float a = i * tau / 48;
        glVertex3f(p.x + rx * std::cos(a), p.y, p.z + rz * std::sin(a));
    }
    glEnd();
    glPopAttrib();
}

void roundPart(V p, float r, float h, V c, float base = 1) {
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 32; i++) {
        const float a = i * tau / 32, x = std::cos(a) * r, z = std::sin(a) * r;
        const V tint = c * (.71f + .22f * std::cos(a + 1.35f));
        glColor3fv(&tint.x);
        glVertex3f(p.x + x * base, p.y, p.z + z * base);
        glVertex3f(p.x + x, p.y + h, p.z + z);
    }
    glEnd();
    glColor3fv(&c.x);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(p.x, p.y + h, p.z);
    for (int i = 0; i <= 32; i++)
        glVertex3f(p.x + r * std::cos(tau * i / 32), p.y + h, p.z + r * std::sin(tau * i / 32));
    glEnd();
}

void vista(const Finishes& f, V eye, float time, bool side) {
    const ModelMatrix window;
    if (side) glRotatef(-90, 0, 1, 0);
    const float left = side ? -7.74f : -3.05f, right = side ? 5.71f : 7.74f;
    const float center = (left + right) * .5f, w = right - left;
    const V origin{left, .12f, -7.77f}, u{w, 0, 0}, v{0, 2.9f, 0};
    // The distant moon follows the viewer more slowly on screen than the
    // foreground towers. Both layers stay within the window opening.
    const float offset = std::clamp(((side ? eye.z : eye.x) - center) / w, -.62f, .62f);
    if (!side) {
        quad(f.moon, origin, u, v, white, white, .90f, .775f, .05f - .06f * offset, .104f - (eye.y - 1.6f) * .017f);
    } else {
        quad(0, origin, u, {0, 1.16f, 0}, V{.59f, .24f, .62f}, V{.19f, .39f, .58f});
        quad(0, origin + V{0, 1.16f, 0}, u, {0, 1.74f, 0}, V{.19f, .39f, .58f}, V{.045f, .055f, .19f});
    }
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    quad(f.district, origin + V{0, 0, .026f}, u, v, white, white, side ? 1.18f : 1.f, 1,
         (side ? .47f : 0) - offset * .29f, .008f);
    glPopAttrib();
    for (int i = 0; i < 6; i++) {
        const float k = std::fmod(.235f * i + time * (.023f + i * .006f), 1.f);
        const float x = left + .3f + (w - .6f) * (i % 2 ? k : 1 - k);
        block({x, .57f + i * .151f, -7.71f}, {.132f, .013f, .009f}, i % 2 ? ice : V{1, .14f, .37f});
    }
    for (float y : {.12f, 3.025f}) {
        block({center, y, -7.63f}, {w, .23f, .27f}, graphite);
        block({center, y + (y < 1 ? .103f : -.103f), -7.48f}, {w, .014f, .02f}, ice * .71f);
    }
    for (float t : {0.f, .148f, .325f, .675f, .852f, 1.f}) {
        float x = left + t * w;
        block({x, 1.57f, -7.62f}, {.069f, 2.8f, .17f}, graphite);
        block({x - .031f, 1.57f, -7.53f}, {.012f, 2.8f, .014f}, slate);
    }
}

// Rounded soft furnishings with varying seam height. The bedspread drops
// over both sides of the mattress and rolls up towards the pillows.
void cushion(V p, V size, V c, bool duvet = false) {
    const int steps = duvet ? 32 : 12;
    const auto vertex = [&](int i, int j) {
        const float x = 2.f * i / steps - 1, z = 2.f * j / steps - 1;
        const float edge = std::max(std::abs(x), std::abs(z));
        float y = .5f - .39f * std::pow(edge, 8.f);
        float light = .98f - .24f * std::pow(edge, 5.f);
        if (duvet) {
            const float fold = std::sin(17 * x + 2 * z + std::sin(8 * z + 3 * x)) + .42f * std::sin(32 * x - 4 * z);
            y += .118f * fold + .24f * std::exp(-80 * (z - .73f) * (z - .73f));
            y -= 1.12f * std::pow(std::abs(x), 16.f);
            light += fold * .084f;
            if (z > .69f) light *= .77f;
        }
        const V color = c * light;
        glColor3fv(&color.x);
        glVertex3f(p.x + size.x * .5f * x * (1 - .067f * std::pow(z, 8.f)), p.y + y * size.y,
                   p.z + size.z * .5f * z * (1 - .067f * std::pow(x, 8.f)));
    };
    for (int j = 0; j < steps; j++) {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= steps; i++) {
            vertex(i, j);
            vertex(i, j + 1);
        }
        glEnd();
    }
    for (int side = 0; side < 4; side++) {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= steps; i++) {
            const int a = side < 2 ? i : (side - 2) * steps, b = side < 2 ? side * steps : i;
            vertex(a, b);
            const float x = 2.f * a / steps - 1, z = 2.f * b / steps - 1;
            const V shaded = c * .49f;
            glColor3fv(&shaded.x);
            glVertex3f(p.x + size.x * .46f * x, p.y - size.y * (duvet ? 1.1f : .46f), p.z + size.z * .46f * z);
        }
        glEnd();
    }
}

void sleepingArea(const Finishes& f) {
    horizontal(f.carpet, bedX, .027f, -2.68f, 6.6f, 4.9f, V{.29f, .34f, .52f}, 3.5f);
    pool({bedX, .03f, -2.42f}, 3.06f, 2.54f, blueLight, .61f);
    block({bedX, .145f, -2.35f}, {3.11f, .29f, 2.79f}, graphite);
    block({bedX, .265f, -2.36f}, {3.47f, .03f, 3.06f}, ice);
    block({bedX, .344f, -2.36f}, {3.5f, .14f, 3.12f}, walnut, f.wood);
    block({bedX, .51f, -2.35f}, {3.17f, .21f, 2.77f}, lilac);
    block({bedX, .60f, -.91f}, {5.4f, 1.18f, .18f}, graphite);
    block({bedX, 1.183f, -.91f}, {5.43f, .036f, .19f}, amber);
    for (float s : {-1.f, 1.f}) {
        const float x = bedX + s * 2.18f;
        block({x, .34f, -1.29f}, {.84f, .47f, .65f}, walnut, f.wood);
        block({x, .58f, -1.29f}, {.88f, .055f, .69f}, slate);
        block({x, .4f, -1.628f}, {.36f, .023f, .024f}, amber);
        roundPart({x, .61f, -1.29f}, .12f, .045f, graphite);
        roundPart({x, .655f, -1.29f}, .026f, .22f, amber);
        roundPart({x, .875f, -1.29f}, .165f, .32f, V{1, .75f, .45f}, 1.26f);
        block({bedX + s * .81f, .88f, -1.056f}, {1.586f, .47f, .14f}, slate);
        cushion({bedX + s * .712f, .724f, -1.495f}, {1.205f, .31f, .68f}, linen);
    }
    cushion({bedX, .684f, -2.75f}, {3.37f, .249f, 2.187f}, V{.52f, .64f, .86f}, true);
    for (int i = 0; i < 21; i++) block({bedX - 2.45f + .245f * i, .60f, -.793f}, {.195f, 1.11f, .058f}, walnut, f.wood);
}

void plant() {
    const V p{5.55f, .02f, -1.05f};
    roundPart(p, .335f, .56f, slate, .75f);
    roundPart(p + V{0, .56f, 0}, .305f, .01f, graphite);
    for (int i = 0; i < 24; i++) {
        const float angle = i * 2.4f;
        const V out{std::cos(angle), 0, std::sin(angle)}, across{-out.z, 0, out.x};
        const float h = .64f + .89f * std::abs(std::sin(i * 4.4f)), r = 1.37f - h * .67f;
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= 10; j++) {
            const float u = j * .1f;
            const V mid = p + V{0, .56f + h * u - .54f * r * u * u, 0} + out * (r * u * u + .06f);
            const V spread = across * (.008f + .097f * std::sin(u * 3.14159f));
            const V a = mid - spread, b = mid + spread;
            glColor3f(.046f, .20f + .26f * u, .18f + .13f * u);
            glVertex3fv(&a.x);
            glColor3f(.13f, .29f + .25f * u, .34f + .29f * u);
            glVertex3fv(&b.x);
        }
        glEnd();
    }
}

void livingArea(const Finishes& f) {
    pool({5.6f, .027f, 2.77f}, 2.75f, 3.54f, blueLight, .5f);
    block({6.73f, .235f, 2.77f}, {1.31f, .42f, 4.22f}, graphite);
    block({7.24f, .75f, 2.77f}, {.32f, .63f, 4.22f}, lilac);
    for (int i = 0; i < 4; i++) {
        const float z = 1.27f + i;
        cushion({6.61f, .525f, z}, {1.05f, .24f, .985f}, lilac);
        block({7.01f, .845f, z}, {.22f, .53f, .97f}, i == 1 ? V{.81f, .36f, .18f} : lilac);
    }
    for (float z : {.73f, 4.81f}) block({6.73f, .62f, z}, {1.3f, .33f, .17f}, slate);
    roundPart({4.35f, .04f, 2.67f}, .41f, .4f, graphite, 1.3f);
    roundPart({4.35f, .44f, 2.67f}, .77f, .025f, amber);
    roundPart({4.35f, .465f, 2.67f}, .78f, .065f, slate);
    for (int i = 0; i < 2; i++) {
        const V p{4.36f + .2f * i, .53f, 2.82f - .11f * i};
        roundPart(p, .063f, .175f, i ? ice : amber);
        roundPart(p + V{0, .175f, 0}, .063f, .01f, steel);
    }
    block({4.01f, .55f, 2.54f}, {.31f, .04f, .46f}, graphite);
    horizontal(0, 4.01f, .574f, 2.54f, .274f, .414f, ice * .59f, 1);
    // Recessed galley along the entrance wall.
    block({2.06f, .53f, 7.23f}, {6.8f, 1.04f, 1.05f}, slate);
    block({2.06f, 1.06f, 7.23f}, {6.92f, .075f, 1.15f}, walnut, f.wood);
    block({2.06f, 1.6f, 7.73f}, {6.82f, 1.08f, .1f}, slate, f.panels);
    for (int i = 0; i < 8; i++) {
        const float x = -.915f + i * .85f;
        block({x, .57f, 6.69f}, {.83f, .83f, .04f}, graphite);
        block({x, 2.52f, 7.43f}, {.835f, 1.01f, .6f}, walnut, f.wood);
        block({x, 1.988f, 7.18f}, {.837f, .031f, .043f}, amber);
    }
    block({.17f, 1.35f, 7.18f}, {.89f, .52f, .59f}, graphite);
    drawSign(f.signs, 16, {.17f, 1.35f, 6.878f}, .78f, 180);
    block({3.31f, 1.103f, 7.19f}, {1.09f, .02f, .62f}, steel);
    block({3.31f, 1.116f, 7.19f}, {.97f, .013f, .51f}, graphite);
    block({3.31f, 1.34f, 7.54f}, {.05f, .49f, .052f}, steel);
    block({3.31f, 1.56f, 7.38f}, {.052f, .05f, .36f}, steel);
    for (int i = 0; i < 10; i++) {
        const float x = 1.04f + .13f * i, h = .23f + .028f * (i % 4);
        const V c = i % 2 ? V{.11f, .4f, .42f} : V{.6f, .26f, .13f};
        roundPart({x, 1.1f, 7.32f}, .051f, h, c);
        roundPart({x, 1.1f + h, 7.32f}, .022f, .091f, c);
    }
}

void entrance(const Finishes& f) {
    // A timber screen separates the stair landing from the sleeping area.
    for (int i = 0; i < 24; i++) block({-2.30f, 1.57f, -2.76f + .218f * i}, {.148f, 3.14f, .104f}, walnut, f.wood);
    block({-2.98f, 1.46f, -5.66f}, {1.14f, 2.88f, 4.14f}, graphite);
    for (int i = 0; i < 4; i++) {
        const float z = -7.19f + i * 1.02f;
        block({-2.39f, 1.46f, z}, {.045f, 2.72f, .98f}, slate, f.panels);
        block({-2.36f, 1.46f, z + .365f}, {.06f, .53f, .039f}, amber);
    }
    drawSign(f.signs, 17, {-2.347f, 1.56f, -5.21f}, .59f, 90);
    for (float z : {-6.93f, -.2f, 5.9f}) {
        block({2.53f, 3.062f, z}, {9.65f, .129f, .19f}, graphite);
        block({2.53f, 2.991f, z}, {9.52f, .025f, .054f}, z > 0 ? amber : ice);
    }
    for (float x : {-1.77f, 7.18f}) {
        block({x, 3.01f, -.53f}, {.075f, .068f, 12.76f}, x > 0 ? ice : amber);
    }
}

}  // namespace

void addPenthouseColliders(citylab::Context& ctx, const V& origin) {
    for (const Block& b : furniture) addBlockCollider(ctx, origin, b);
}

void drawPenthouse(const Finishes& f, const V& eye, float time) {
    vista(f, eye, time, false);
    vista(f, eye, time, true);
    pool({bedX, .02f, -6.f}, 5.f, 1.7f, blueLight, .34f);
    pool({2.1f, .02f, 6.24f}, 3.41f, 1.36f, amber, .25f);
    entrance(f);
    sleepingArea(f);
    livingArea(f);
    plant();
}
}  // namespace team07
