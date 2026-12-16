#include "Interiors.h"

#include <array>
#include <cmath>

#include "Surfaces.h"

namespace team07 {
namespace {
using namespace surface;
constexpr float top = kPodium - .22f;
constexpr float stairHalf = 5.6f;
constexpr float stairDepth = .84f;
constexpr int steps = 7;
constexpr float guardHeight = .81f;
constexpr float entrance = -9.75f;
constexpr float halfDoor = 1.4f;
constexpr V concrete{.48f, .49f, .47f}, brass{.98f, .74f, .29f};
constexpr V paper{1.f, .89f, .52f};

// x, z, width and depth. Loops in the passages allow several routes back.
// The two thick cores sit below the northern tower.
struct Run {
    float x, z, w, d;
};
constexpr Run partitions[] = {
    {-16.36f, -17.42f, 4.5f, 5},
    {-9.35f, -16.54f, 3.1f, 3.6f},
    {-18, 30, .28f, 12},
    {-4, 30, .28f, 12},
    {-10, 26, 7, .32f},
    {-28, 28, 10, .3f},
    {-30, 18, .3f, 12},
    {-23, 20, 14, .3f},
    {-35, 6, 10, .28f},
    {-22, 9, .36f, 14},
    {-14, 13, 16, .32f},
    {-11, 19, .32f, 6},
    {-6, 8, .32f, 10},
    {-14, 2, 8, .32f},
    {6, 25, .32f, 15},
    {15, 28, 10, .32f},
    {20, 21, .32f, 14},
    {27, 23, 7, .3f},
    {32, 27, .35f, 12},
    {32, 14, 16, .32f},
    {12, 10, 16, .32f},
    {1, 9, .32f, 8},
    {10, 1, .42f, 10},
    {22, 3, 14, .32f},
    {32, 0, .32f, 14},
    {25, -7, 14, .32f},
    {18, -17, .34f, 12},
    {28, -19, 12, .34f},
    {34, -27, .34f, 16},
    {24, -32, 12, .34f},
    {23, -40, .34f, 10},
    {10, -38, 16, .3f},
    {6, -28, .3f, 12},
    {4, -16, 16, .32f},
    {4, -6, .3f, 12},
    {-4, -8, 8, .34f},
    {-24, -5, 12, .34f},
    {-30, -15, .34f, 20},
    {-24, -25, 12, .34f},
    {-35, -32, 10, .34f},
    {-23, -36, .34f, 14},
    {-12, -32, 14, .32f},
    {-10, -41, .34f, 10},
    {-2, -45, 7, .32f},
    {-22, 31, 1.2f, 1.2f},
    {-13, 21, 1.3f, 1.3f},
    {-8, 17, 1.3f, 1.3f},
    {13, 20, 1.6f, 1.6f},
    {26, 10, 1.4f, 1.4f},
    {-23, -14, 1.6f, 1.6f},
};
template <class Visit>
void perimeter(float halfWidth, float rear, Visit visit) {
    const float depth = kPlazaFront - rear;
    for (float x : {-halfWidth + .15f, halfWidth - .15f}) visit(Run{x, rear + depth / 2, .30f, depth});
    visit(Run{0, rear + .15f, 2 * halfWidth, .30f});
    const auto front = [&](float l, float r) { visit(Run{(l + r) / 2, kPlazaFront - .15f, r - l, .30f}); };
    front(-halfWidth, entrance - halfDoor);
    front(entrance + halfDoor, halfWidth);
}

void linedWall(const Finishes& f, Run run) {
    const V a{run.x - run.w / 2, 0, run.z - run.d / 2};
    const V x{run.w, 0, 0}, z{0, 0, run.d};
    const auto face = [&](V origin, V edge, float length, float shade) {
        const V mid = paper * shade;
        // Let the old paper darken under the ceiling grid and at the base.
        quad(f.wallpaper, origin, edge, {0, 1.72f, 0}, mid * .53f, mid, length / 1.85f, .72f);
        quad(f.wallpaper, origin + V{0, 1.72f, 0}, edge, {0, top - 1.72f, 0}, mid, mid * .68f, length / 1.85f, .42f, 0,
             .72f);
    };
    face(a, z, run.d, .89f);
    face(a + x, z, run.d, .98f);
    face(a, x, run.w, .81f);
    face(a + z, x, run.w, .94f);
    block({run.x, .076f, run.z}, {run.w + .04f, .152f, run.d + .04f}, {.48f, .37f, .17f});
}

void maze(const Finishes& f, float halfWidth, float rear, float time) {
    const float depth = kPlazaFront - rear;
    const float center = rear + depth / 2;
    horizontal(f.carpet, 0, .003f, center, 2 * halfWidth, depth, {.74f, .59f, .34f}, 2.4f);
    horizontal(f.lights, 0, top, center, 2 * halfWidth, depth, {1, .98f, .77f}, 4.2f);
    perimeter(halfWidth, rear, [&](Run run) { linedWall(f, run); });
    for (Run run : partitions) linedWall(f, run);
    // Pools of warm fluorescent light. A single failing ballast varies gently.
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glBegin(GL_TRIANGLES);
    for (float x = -halfWidth + 2.1f; x < halfWidth - 1.84f; x += 4.2f) {
        for (float z = rear + 2.1f; z < kPlazaFront - 1.84f; z += 4.2f) {
            const float power = .18f + .055f * std::sin(x * .75f + z);
            for (int i = 0; i < 10; i++) {
                glColor4f(1, .89f, .53f, power);
                glVertex3f(x, .013f, z);
                glColor4f(1, .82f, .39f, 0);
                for (int k = i; k <= i + 1; k++) {
                    const float a = k * .62831853f;
                    glVertex3f(x + 1.82f * std::cos(a), .013f, z + 1.82f * std::sin(a));
                }
            }
        }
    }
    glEnd();
    glDisable(GL_BLEND);
    const float flicker = .75f + .18f * std::sin(time * 5 + .41f * std::cos(time * 11));
    horizontal(0, -halfWidth + 31.5f, top - .016f, rear + 81.9f, 1.02f, 1.02f, V{1, .98f, .77f} * flicker, 1);
    drawSign(f.signs, 19, {entrance, 2.50f, kPlazaFront - .385f}, .84f, 180);
    drawSign(f.signs, 19, {-10, 1.65f, 25.82f}, 1.26f, 180);
    drawSign(f.signs, 21, {13, 1.48f, 20.81f}, 1.01f);
    drawSign(f.signs, 21, {-16.36f, 1.32f, -14.9f}, .93f);
}

}  // namespace

void addPodiumColliders(citylab::Context& ctx) {
    const float halfWidth = ctx.plot().width / 2, rear = -ctx.plot().depth / 2;
    ctx.addCollider({-halfWidth, top, rear}, {halfWidth, kPodium, kPlazaFront});
    perimeter(halfWidth, rear, [&](Run r) {
        const float cap = r.z > kPlazaFront - .3f ? kPodium : kPodium + guardHeight;
        ctx.addCollider({r.x - r.w / 2, 0, r.z - r.d / 2}, {r.x + r.w / 2, cap, r.z + r.d / 2});
    });
    for (float side : {-1.f, 1.f}) {
        const float x = side * (halfWidth + stairHalf) / 2;
        addBlockCollider(
            ctx, {}, {{x, kPodium + guardHeight / 2, kPlazaFront - .15f}, {halfWidth - stairHalf, guardHeight, .3f}});
        addBlockCollider(
            ctx, {},
            {{side * stairHalf, 1.95f, kPlazaFront + steps * stairDepth / 2}, {.12f, 3.9f, steps * stairDepth}});
    }
    for (int i = 0; i < steps; i++) {
        const float z = kPlazaFront + (steps - i) * stairDepth;
        ctx.addCollider({-stairHalf, 0, z - stairDepth}, {stairHalf, kPodium * (i + 1) / steps, z});
    }
    for (Run r : partitions) ctx.addCollider({r.x - r.w / 2, 0, r.z - r.d / 2}, {r.x + r.w / 2, top, r.z + r.d / 2});
}

void drawPodium(const citylab::Context& ctx, const Finishes& f) {
    const float halfWidth = ctx.plot().width / 2, rear = -ctx.plot().depth / 2;
    const auto eye = ctx.frame().cameraPosition;
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT | GL_COLOR_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    if ((eye.y < kPodium && eye.z > rear && std::abs(eye.x) < halfWidth) || eye.z >= kPlazaFront)
        maze(f, halfWidth, rear, static_cast<float>(ctx.frame().time));
    if (eye.y >= top || eye.z > kPlazaFront - 11 || eye.z < rear || std::abs(eye.x) >= halfWidth) {
        horizontal(f.panels, 0, 0, (kPlazaFront - rear) / 2, 2 * halfWidth, -rear - kPlazaFront, {.65f, .63f, .59f},
                   3.7f);
        perimeter(halfWidth, rear, [&](Run r) {
            const float cap = r.z > kPlazaFront - .3f ? kPodium : kPodium + guardHeight;
            // Keep the exterior stone just behind the interior paper.
            const float dx = r.w < .31f ? (r.x < 0 ? -.01f : .01f) : 0;
            const float dz = r.d < .31f ? (r.z < 0 ? -.01f : .01f) : 0;
            block({r.x + dx / 2, cap / 2, r.z + dz / 2}, {r.w - std::abs(dx), cap, r.d - std::abs(dz)}, concrete,
                  f.concrete, 3);
        });
        block({0, kPodium - .11f, kPlazaFront - .14f}, {2 * halfWidth, .22f, .28f}, steel);
        for (int i = 0; i < steps * 2; i++) {
            const float h = kPodium * (i + 1) / (steps * 2);
            const float z = kPlazaFront + (steps * 2 - i - .5f) * stairDepth / 2;
            block({0, h / 2, z}, {2 * stairHalf, h, stairDepth / 2}, V(.64f, .62f, .57f));
            horizontal(0, 0, h + .004f, z + .15f, 2 * stairHalf - .11f, .037f, brass, 1);
        }
        for (float side : {-1.f, 1.f}) {
            const float x = side * (halfWidth + stairHalf) / 2;
            block({x, kPodium + guardHeight / 2, kPlazaFront - .15f}, {halfWidth - stairHalf, guardHeight, .3f},
                  concrete, f.concrete);
            block({x, kPodium + guardHeight, kPlazaFront - .15f}, {halfWidth - stairHalf, .064f, .32f}, dark);
            for (int i = 0; i <= steps; i++) {
                const float u = i / float(steps);
                block({side * stairHalf, kPodium * u + .47f, kPlazaFront + (1 - u) * steps * stairDepth},
                      {.09f, .94f, .09f}, steel);
            }
            const ModelMatrix handrail;
            glTranslatef(side * stairHalf, kPodium / 2 + .93f, kPlazaFront + steps * stairDepth / 2);
            glRotatef(glm::degrees(std::atan2(kPodium, steps * stairDepth)), 1, 0, 0);
            block({0, 0, 0}, {.12f, .10f, std::hypot(kPodium, steps * stairDepth) + .14f}, dark);
        }
        for (float x : {entrance - halfDoor, entrance + halfDoor}) {
            block({x, 1.28f, kPlazaFront + .04f}, {.16f, 2.56f, .23f}, dark);
            block({x, 1.28f, kPlazaFront + .16f}, {.05f, 2.46f, .02f}, brass);
        }
        block({entrance, 2.60f, kPlazaFront - .1f}, {3, .64f, .54f}, dark);
        horizontal(0, entrance, 2.265f, kPlazaFront, 2.48f, .15f, white, 1);
        // Repeat the entrance mark on the parapet, above the stair rail.
        drawSign(f.signs, 20, {entrance, 3.26f, kPlazaFront + .012f}, 1.28f);
        drawSign(f.signs, 20, {entrance - 2.86f, 1.45f, kPlazaFront + .01f}, 2.3f);
        drawSign(f.signs, 22, {7.6f, 1.45f, kPlazaFront + .01f}, 2.38f);
    }
    glPopAttrib();
}

}  // namespace team07
