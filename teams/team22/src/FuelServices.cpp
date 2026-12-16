#include "FuelServices.h"
#include "Drawing.h"
#include "Forecourt.h"
#include "PersianSign.h"
#include "ServiceBuilding.h"

#include <array>

namespace team22 {
namespace {
using namespace drawing;
constexpr Color steel{.12f, .16f, .17f};
constexpr Color ivory{.93f, .91f, .83f};
constexpr Color jade{.07f, .44f, .36f};
constexpr Color amber{1.f, .61f, .16f};
constexpr Color oak{.62f, .43f, .26f};
constexpr float officeX = -13.6f;
constexpr float officeZ = -17.5f;

void ellipsoid(glm::vec3 center, glm::vec3 radii, Color shade, int slices, int stacks) {
    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    glScalef(radii.x, radii.y, radii.z);
    color(shade);
    citylab::shapes::sphere(1, slices, stacks);
    glPopMatrix();
}

void faceDetail(glm::vec3 center, float width, float height, Color shade) {
    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    glRotatef(90, 1, 0, 0);
    glScalef(width, 1, height);
    color(shade);
    citylab::shapes::disk(1, 8);
    glPopMatrix();
}

void attendantHead(Color skin) {
    constexpr Color cap{.058f, .29f, .24f};
    constexpr Color eye{.11f, .076f, .056f};
    const Color ear = skin * .90f;
    ellipsoid({0, 1.495f, 0}, {.093f, .124f, .105f}, skin, 16, 8);
    for (float side : {-1.f, 1.f}) {
        ellipsoid({side * .090f, 1.489f, -.009f}, {.016f, .027f, .017f}, ear, 8, 3);
        faceDetail({side * .035f, 1.526f, .100f}, .016f, .006f, ivory);
        faceDetail({side * .035f, 1.526f, .101f}, .007f, .0057f, eye);
        faceDetail({side * .036f, 1.543f, .096f}, .014f, .0028f, eye * 1.35f);
    }
    ellipsoid({0, 1.500f, .105f}, {.013f, .020f, .015f}, skin * 1.05f, 8, 4);
    faceDetail({0, 1.456f, .101f}, .022f, .003f, skin * .68f);
    ellipsoid({0, 1.590f, -.009f}, {.102f, .058f, .110f}, cap, 12, 5);
    ellipsoid({0, 1.566f, .083f}, {.102f, .011f, .084f}, cap, 12, 3);
    block(0, 1.595f, .098f, .032f, .014f, .006f, ivory);
}

void officeSolid(citylab::Context& ctx, float x, float y, float z,
                 float w, float h, float d, Color shade) {
    block(x, y, z, w, h, d, shade);
    const glm::vec3 center{x + officeX, y, z + officeZ}, half{w / 2, h / 2, d / 2};
    ctx.addCollider(center - half, center + half);
}

void attendant(citylab::Context& ctx, float x, float y, float z, float yaw, Color skin,
               bool refueling = false) {
    constexpr Color uniform{.18f, .31f, .29f};
    constexpr Color vest{.96f, .57f, .16f};
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(yaw, 0, 1, 0);
    for (float side : {-1.f, 1.f}) {
        block(side * .10f, .39f, 0, .155f, .65f, .17f, uniform);
        block(side * .10f, .065f, .035f, .165f, .13f, .27f, steel);
        if (refueling && side < 0) {
            const glm::vec3 shoulder{-.237f, 1.188f, .037f};
            const glm::vec3 elbow{-.278f, .900f, .236f};
            const glm::vec3 wrist{-.245f, .856f, .609f};
            tube(shoulder, elbow, .063f, uniform);
            tube(elbow, wrist, .053f, uniform);
            ellipsoid({-.245f, .856f, .656f}, {.047f, .046f, .067f}, skin, 8, 3);
            continue;
        }
        glPushMatrix();
        glTranslatef(side * .256f, 1.07f, .018f);
        glRotatef(side * 14.f, 0, 0, 1);
        block(0, .09f, 0, .105f, .35f, .128f, uniform);
        block(0, -.10f, 0, .087f, .10f, .095f, skin);
        glPopMatrix();
    }
    block(0, 1.02f, 0, .40f, .51f, .235f, vest);
    block(0, .965f, .121f, .38f, .045f, .014f, ivory);
    block(-.105f, 1.17f, .123f, .10f, .048f, .012f, ivory);
    ellipsoid({0, 1.338f, 0}, {.052f, .081f, .051f}, skin * .96f, 8, 4);
    block(0, 1.300f, .042f, .19f, .066f, .150f, uniform);
    glTranslatef(0, -.017f, 0);
    if (refueling) {
        glTranslatef(0, 1.42f, 0);
        glRotatef(-11.f, 0, 1, 0);
        glRotatef(12.f, 1, 0, 0);
        glTranslatef(0, -1.42f, 0);
    }
    attendantHead(skin);
    glPopMatrix();
    ctx.addCollider({x - .30f, y, z - .25f}, {x + .30f, y + 1.66f, z + .25f});
}

void office(citylab::Context& ctx) {
    glPushMatrix();
    glTranslatef(officeX, 0, officeZ);
    officeSolid(ctx, 0, .075f, 0, 7.8f, .15f, 6.3f, ivory);
    paving(0, .158f, 0, 7.20f, 5.79f, {.65f, .63f, .58f});
    paving(-.35f, .164f, .83f, 2.34f, 1.44f, {.39f, .47f, .42f});
    officeSolid(ctx, 0, 1.72f, -2.91f, 7.6f, 3.14f, .24f, ivory);
    for (float side : {-1.f, 1.f})
        officeSolid(ctx, side * 3.70f, 1.72f, 0, .20f, 3.14f, 5.94f, ivory);
    officeSolid(ctx, -2.14f, .65f, 2.92f, 3.19f, 1.00f, .23f, ivory);
    officeSolid(ctx, -2.14f, 2.53f, 2.92f, 3.19f, .40f, .23f, ivory);
    for (float x : {-3.58f, -.71f})
        officeSolid(ctx, x, 1.74f, 2.92f, .31f, 1.18f, .23f, ivory);
    officeSolid(ctx, 2.95f, 1.44f, 2.92f, 1.41f, 2.58f, .23f, ivory);
    officeSolid(ctx, 0, 2.875f, 2.92f, 7.6f, .30f, .23f, jade);
    officeSolid(ctx, 0, 3.27f, 0, 8.00f, .24f, 6.35f, ivory);
    block(0, 3.20f, 3.18f, 7.95f, .24f, .17f, jade);
    for (float y : {1.18f, 2.30f})
        block(-2.14f, y, 3.044f, 2.66f, .072f, .10f, steel);
    for (float x : {-3.44f, -2.14f, -.85f})
        block(x, 1.74f, 3.044f, .074f, 1.16f, .10f, steel);
    ctx.addCollider({officeX - 3.45f, 1.15f, officeZ + 2.94f},
                    {officeX - .84f, 2.33f, officeZ + 3.06f});
    for (float x : {-.50f, 2.19f})
        block(x, 1.43f, 3.015f, .10f, 2.58f, .19f, steel);
    block(.84f, 2.68f, 3.034f, 2.82f, .11f, .21f, steel);
    persianSign(Notice::office, .85f, 2.88f, 3.044f, 3.08f, .205f, ivory);

    officeSolid(ctx, .33f, .947f, -.61f, 2.22f, .09f, .83f, oak);
    for (float x : {-.71f, 1.37f})
        officeSolid(ctx, x, .53f, -.61f, .096f, .76f, .73f, steel);
    block(.33f, .68f, -.231f, 2.00f, .37f, .045f, oak);
    block(-.365f, 1.145f, -.54f, .48f, .29f, .085f, steel);
    block(-.365f, 1.145f, -.586f, .415f, .217f, .014f, jade);
    block(.43f, 1.0f, -.84f, .36f, .013f, .23f, ivory);
    block(.65f, 1.01f, -.81f, .018f, .017f, .15f, jade);
    officeSolid(ctx, .36f, .56f, -1.41f, .59f, .11f, .54f, jade);
    block(.36f, .81f, -1.66f, .56f, .44f, .087f, steel);
    block(.36f, .32f, -1.41f, .11f, .31f, .11f, steel);
    officeSolid(ctx, -.65f, .55f, .57f, .59f, .102f, .53f, jade);
    block(-.65f, .79f, .81f, .56f, .39f, .085f, steel);
    for (float x : {-.88f, -.42f})
        for (float z : {.39f, .76f})
            block(x, .337f, z, .045f, .374f, .045f, steel);
    block(1.09f, 1.006f, -.78f, .18f, .033f, .18f, steel);
    tube({1.09f, 1.026f, -.78f}, {1.09f, 1.31f, -.77f}, .022f, steel, 5);
    block(1.09f, 1.318f, -.685f, .22f, .057f, .215f, steel);
    officeSolid(ctx, -2.98f, 1.07f, -1.46f, .81f, 1.82f, 1.98f, steel);
    for (float z : {-1.93f, -.99f})
        block(-2.562f, 1.05f, z, .028f, 1.70f, .86f, jade);
    for (int i = 0; i < 6; ++i)
        block(-3.04f, 2.105f, -2.19f + i * .24f, .30f, .24f, .13f,
              i % 2 == 0 ? oak : ivory);
    glPushMatrix();
    glTranslatef(3.588f, 1.59f, .74f);
    glRotatef(-90, 0, 1, 0);
    block(0, 0, 0, .72f, .64f, .033f, oak);
    block(0, 0, .022f, .656f, .578f, .017f, ivory);
    block(0, .184f, .034f, .57f, .125f, .006f, jade);
    for (float y : {-.17f, -.065f, .04f})
        block(0, y, .034f, .47f, .009f, .006f, {.58f, .57f, .51f});
    glPopMatrix();
    luminousPanel(.53f, 3.125f, -.63f, 3.18f, .055f, .22f, {1, .9f, .73f});
    glPopMatrix();

    drawOfficeManager(ctx, officeX + .36f, .15f, officeZ - 1.41f);
    glPushMatrix();
    glTranslatef(officeX, 0, officeZ);
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(.39f, .60f, .60f, .19f);
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    glVertex3f(-3.43f, 1.19f, 3.054f);
    glVertex3f(-.85f, 1.19f, 3.054f);
    glVertex3f(-.85f, 2.29f, 3.054f);
    glVertex3f(-3.43f, 2.29f, 3.054f);
    glEnd();
    glPopAttrib();
    glPopMatrix();
    paving(-8.05f, .029f, -13.5f, 13.7f, 2.03f, {.75f, .73f, .66f});
}

}  // namespace

void buildStaffFacilities(citylab::Context& ctx, float pumpX, float pumpZ) {
    office(ctx);
    buildFuelCar(ctx, pumpX - 3.30f, pumpZ);
    attendant(ctx, pumpX - 1.50f, .024f, pumpZ + 1.34f, -90, {.79f, .57f, .41f}, true);

    const float inletZ = pumpZ + 1.095f;
    const float inletX = pumpX - 2.34f;
    block(inletX, .810f, inletZ, .042f, .123f, .173f, steel);
    block(inletX + .04f, .816f, inletZ + .104f, .092f, .115f, .032f, {.58f, .24f, .18f});
    block(pumpX - 2.119f, .872f, inletZ, .139f, .052f, .064f, jade);
    block(pumpX - 2.081f, .823f, inletZ, .045f, .070f, .041f, steel);
    tube({pumpX - 2.173f, .877f, inletZ}, {inletX, .811f, inletZ}, .018f, ivory);
    tube({pumpX - 2.025f, .839f, inletZ}, {pumpX - 2.071f, .870f, inletZ}, .029f, ivory);
    tube({pumpX - 2.088f, .836f, inletZ}, {pumpX - 2.176f, .834f, inletZ}, .011f, amber, 5);
    const std::array<glm::vec3, 8> hose{{
        {pumpX - .555f, 1.56f, pumpZ + .13f}, {pumpX - .792f, 1.23f, pumpZ + .17f},
        {pumpX - 1.04f, .64f, pumpZ + .26f}, {pumpX - 1.33f, .33f, pumpZ + .39f},
        {pumpX - 1.65f, .28f, pumpZ + .61f}, {pumpX - 1.86f, .38f, pumpZ + .83f},
        {pumpX - 1.92f, .59f, pumpZ + 1.03f}, {pumpX - 2.05f, .851f, inletZ}
    }};
    for (std::size_t i = 1; i < hose.size(); ++i) tube(hose[i - 1], hose[i], .029f, steel);
}
void buildTankerBay(citylab::Context& ctx) {
    constexpr float x = -27.65f, z = -17.5f;
    paving(x, .024f, z, 7.15f, 18.5f, {.42f, .43f, .42f});
    for (float side : {-1.f, 1.f}) {
        paving(x + side * 3.50f, .027f, z, .13f, 18.5f, amber);
        for (int i = 0; i < 10; ++i) {
            glPushMatrix();
            glTranslatef(x + side * 3.05f, .031f, z - 7.85f + i * 1.64f);
            glRotatef(side * 32.f, 0, 1, 0);
            paving(0, 0, 0, .135f, .91f, amber);
            glPopMatrix();
        }
    }
    paving(x, .029f, z - 9.18f, 7.1f, .14f, amber);
    paving(x, .035f, z - 6.75f, 5.0f, .32f, ivory);
    for (float side : {-1.f, 1.f})
        paving(x + side * 1.6f, .037f, z + 6.9f, .105f, 2.45f, ivory);
    for (int dash = 0; dash < 4; ++dash)
        paving(x - 2.1f, .035f, -1.7f - dash * 1.7f, .14f, .97f, amber);
    for (int stripe = 0; stripe < 6; ++stripe) {
        paving(x + 4.83f + stripe * .19f, .197f, -18.32f, .095f, .40f, amber);
        paving(x + 4.83f + stripe * .19f, .197f, -23.77f, .095f, .40f, amber);
    }

    // Low access island and capped, color-coded delivery covers.
    block(-22.8f, .09f, -21.05f, 2.55f, .18f, 5.65f, ivory);
    for (int i = 0; i < 3; ++i) {
        glPushMatrix();
        glTranslatef(-22.78f, .18f, -22.60f + i * 1.42f);
        color(steel);
        citylab::shapes::cylinder(.40f, .040f, 12);
        glTranslatef(0, .043f, 0);
        color(i == 2 ? jade : amber);
        citylab::shapes::disk(.25f, 12);
        block(0, .035f, 0, .19f, .070f, .076f, steel);
        glPopMatrix();
    }
    for (float stopZ : {-23.85f, -18.35f}) {
        block(-21.78f, .52f, stopZ, .13f, .80f, .13f, steel);
        block(-21.78f, .70f, stopZ, .15f, .17f, .15f, amber);
        ctx.addCollider({-21.86f, .18f, stopZ - .075f}, {-21.70f, .92f, stopZ + .075f});
    }

    constexpr float signX = -33.15f, signZ = -11.15f;
    for (float side : {-1.f, 1.f}) {
        block(signX + side * 1.32f, 1.19f, signZ, .11f, 2.20f, .125f, steel);
        ctx.addCollider({signX + side * 1.32f - .06f, 0, signZ - .07f},
                        {signX + side * 1.32f + .06f, 2.30f, signZ + .07f});
    }
    block(signX, 2.14f, signZ, 3.39f, .92f, .14f, steel);
    block(signX, 2.17f, signZ + .077f, 3.22f, .78f, .017f, amber);
    persianSign(Notice::tanker, signX, 2.31f, signZ + .089f, 3.02f, .235f, steel);
    persianSign(Notice::noParking, signX, 1.995f, signZ + .089f, 2.94f, .205f, steel);
}
}
