#include "Forecourt.h"
#include "Drawing.h"
#include "SiteDetails.h"

namespace team22 {
namespace {
using namespace drawing;
constexpr Color steel{.13f, .17f, .18f};
constexpr Color ivory{.93f, .91f, .84f};
constexpr Color mint{.09f, .53f, .47f};
constexpr Color honeyOak{.55f, .34f, .19f};
constexpr float deckX = 18.f;
constexpr float deckZ = -17.f;

void terraceSolid(citylab::Context& ctx, float x, float y, float z,
                  float w, float h, float d, Color c) {
    block(x, y, z, w, h, d, c);
    const glm::vec3 center{x, y, z}, half{w / 2, h / 2, d / 2};
    ctx.addCollider(center - half + glm::vec3{deckX, 0, deckZ},
                    center + half + glm::vec3{deckX, 0, deckZ});
}

void terraceBench(citylab::Context& ctx, float x, float z) {
    for (float end : {-1.f, 1.f})
        block(x + end * 1.03f, .35f, z, .09f, .47f, .54f, steel);
    terraceSolid(ctx, x, .48f, z, 2.45f, .13f, .70f, honeyOak);
    for (float height : {.68f, .835f})
        block(x, height, z - .275f, 2.42f, .112f, .071f, height < .7f ? mint : honeyOak);
    for (float side : {-1.f, 1.f})
        block(x + side * 1.205f, .66f, z, .055f, .052f, .49f, steel);
}

void terracePlanter(citylab::Context& ctx, float x, float z) {
    constexpr Color planterStone{.84f, .84f, .79f};
    terraceSolid(ctx, x, .29f, z, 1.92f, .32f, .86f, planterStone);
    paving(x, .455f, z, 1.73f, .70f, {.19f, .15f, .10f});
    drawMixedPlanting(x, .455f, z, 1.75f, .72f, x < 0.f ? 2u : 3u);
}
void cafeDirectory(citylab::Context& ctx) {
    constexpr float x = 7.1f, z = -18.68f;
    block(x, .12f, z, .47f, .24f, .38f, ivory);
    block(x, .84f, z, .11f, 1.53f, .12f, steel);
    block(x, 1.38f, z, 1.23f, .41f, .13f, mint);
    ctx.addCollider({x - .24f, 0, z - .19f}, {x + .24f, 1.59f, z + .19f});

    block(x + .24f, 1.36f, z + .074f, .24f, .14f, .028f, ivory);
    block(x + .368f, 1.37f, z + .074f, .079f, .024f, .028f, ivory);
    block(x + .400f, 1.34f, z + .074f, .027f, .075f, .028f, ivory);
    block(x + .24f, 1.25f, z + .074f, .36f, .023f, .028f, ivory);
    block(x - .18f, 1.37f, z + .074f, .37f, .038f, .028f, ivory);
    for (float direction : {-1.f, 1.f}) {
        glPushMatrix();
        glTranslatef(x - .36f, 1.37f + direction * .045f, z + .074f);
        glRotatef(direction * 34.f, 0, 0, 1);
        block(0, 0, 0, .15f, .035f, .029f, ivory);
        glPopMatrix();
    }
}
}  // namespace

void buildWaitingTerrace(citylab::Context& ctx) {
    cafeDirectory(ctx);
    // The branch meets the shop approach on the north side of the stall row.
    paving(6.7f, .028f, deckZ, 10.1f, 2.65f, {.77f, .74f, .65f});
    for (int i = 0; i < 7; ++i)
        paving(2.2f + i * 1.45f, .030f, deckZ, .024f, 2.62f, {.53f, .53f, .46f});

    glPushMatrix();
    glTranslatef(deckX, 0, deckZ);
    terraceSolid(ctx, 0, .059f, 0, 12.6f, .118f, 6.5f, ivory);
    block(0, .105f, 0, 12.1f, .03f, 6.02f, honeyOak);
    for (int i = -11; i <= 11; ++i)
        paving(i * .49f, .129f, 0, .027f, 5.98f, {.39f, .27f, .19f});
    for (float side : {-1.f, 1.f})
        paving(0, .132f, side * 2.93f, 12.07f, .14f, {.41f, .29f, .16f});

    for (float z : {-2.73f, 2.73f}) {
        for (float x : {-5.6f, 5.6f})
            terraceSolid(ctx, x, 1.68f, z, .19f, 3.14f, .23f, steel);
        block(0, 3.23f, z, 11.6f, .26f, .27f, steel);
        block(0, 3.38f, z, 11.65f, .076f, .32f, mint);
    }
    block(0, 3.43f, 0, 11.85f, .20f, 6.03f, steel);
    block(0, 3.305f, 0, 11.63f, .045f, 5.84f, honeyOak);
    glPushMatrix();
    glTranslatef(0, 3.278f, 0);
    glRotatef(180, 1, 0, 0);
    for (int i=-14; i<=14; ++i)
        paving(i*.40f, 0, 0, .018f, 5.80f, {.29f,.19f,.11f});
    glPopMatrix();
    for (float z : {-2.94f,2.94f})
        luminousPanel(0,3.32f,z,11.65f,.025f,.025f,{1,.73f,.34f});
    for (float x : {-4.f,0.f,4.f})
        for (float z : {-1.65f,1.65f})
            luminousPanel(x,3.265f,z,.30f,.025f,.30f,{1,.85f,.57f});
    luminousPanel(0,.14f,3.16f,12.2f,.025f,.022f,{1,.72f,.31f});
    for (float x : {-5.6f,5.6f})
        luminousPanel(x,1.98f,2.856f,.075f,.48f,.025f,{1,.79f,.43f});

    for (float x : {-3.35f, 3.35f}) {
        terraceBench(ctx, x, -.78f);
        terracePlanter(ctx, x, -2.08f);
        for (float y : {.88f, 1.16f})
            block(x, y, -2.63f, 3.21f, .13f, .074f, honeyOak);
        for (float dx : {-1.51f, 1.51f})
            block(x + dx, .68f, -2.63f, .071f, 1.12f, .086f, steel);
    }
    for (float x : {-3.35f, 3.35f}) {
        // A small table at the outer end of each bench leaves the centre open.
        const float sideX = x + (x < 0 ? -1.60f : 1.60f);
        block(sideX, .29f, -.78f, .38f, .075f, .42f, steel);
        block(sideX, .52f, -.78f, .09f, .45f, .09f, steel);
        terraceSolid(ctx, sideX, .75f, -.78f, .64f, .085f, .58f, honeyOak);
    }
    glPopMatrix();
}
}
