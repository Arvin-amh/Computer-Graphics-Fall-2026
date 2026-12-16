// Static geometry for SV-4. All coordinates are in plot-local metres.
#include "Drawing.h"
#include "Forecourt.h"
#include "FuelServices.h"
#include "PersianSign.h"
#include "ServiceBuilding.h"
#include "SiteDetails.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace team22 {
namespace {
using namespace citylab;

using drawing::block;
using drawing::color;
using drawing::paving;
using drawing::Color;
const Color asphalt{.21f, .25f, .29f};
const Color concrete{.67f, .71f, .72f};
const Color white{.94f, .96f, .94f};
const Color ink{.12f, .15f, .16f};
const Color teal{.04f, .65f, .59f};
const Color amber{1.f, .61f, .17f};
const Color exitPaint{.99f, .89f, .53f};
const Color grass{.32f, .49f, .29f};
constexpr float chargeAisleZ = 11.25f;
constexpr float chargeReturnX = 7.5f;

void vertex(glm::vec3 v) {
    glVertex3f(v.x, v.y, v.z);
}

// The profile is convex and winds counterclockwise in the XZ coordinate pair.
// Its two caps and N side quads form a closed solid.
template <std::size_t N>
void prism(const std::array<glm::vec2, N>& outline, float bottom, float top) {
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    for (auto i = outline.rbegin(); i != outline.rend(); ++i)
        vertex({i->x, top, i->y});
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, -1, 0);
    for (auto p : outline) vertex({p.x, bottom, p.y});
    glEnd();

    glBegin(GL_QUADS);
    for (std::size_t i = 0; i < N; ++i) {
        const auto a = outline[i];
        const auto b = outline[(i + 1) % N];
        const auto n = glm::normalize(glm::vec2{b.y - a.y, a.x - b.x});
        glNormal3f(n.x, 0, n.y);
        vertex({b.x, bottom, b.y});
        vertex({a.x, bottom, a.y});
        vertex({a.x, top, a.y});
        vertex({b.x, top, b.y});
    }
    glEnd();
}

const std::array<glm::vec2, 8> cabinet{{
    {-.4f, .5f}, {-.5f, .4f}, {-.5f, -.4f}, {-.4f, -.5f},
    {.4f, -.5f}, {.5f, -.4f}, {.5f, .4f}, {.4f, .5f}
}};
const std::array<glm::vec2, 3> arrowhead{{{-1, 1}, {0, -1}, {1, 1}}};
const std::array<glm::vec2, 4> lightHousing{{
    {-.40f, .28f}, {-.55f, -.28f}, {.55f, -.28f}, {.40f, .28f}
}};

void lamp(float x, float z, float heading) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(heading, 0, 1, 0);
    block(0, 2.25f, 0, .16f, 4.5f, .16f, ink);
    block(0, 4.45f, -.35f, .15f, .12f, .8f, ink);
    glTranslatef(0, 4.31f, -.78f);
    color(white);
    prism(lightHousing, 0, .14f);
    glPopMatrix();
}

void arrow(float x, float z, float heading, Color shade = white) {
    glPushMatrix();
    glTranslatef(x, .033f, z);
    glRotatef(heading, 0, 1, 0);
    color(shade);
    prism(arrowhead, 0, .008f);
    paving(0, .005f, 1.65f, .45f, 1.3f, shade);
    glPopMatrix();
}

void hangingHose(float x, float y, float z, float stretch) {
    constexpr std::array<glm::vec2, 8> path{{
        {0, 0}, {.18f, -.26f}, {.27f, -.59f}, {.21f, -.88f},
        {.08f, -1.03f}, {-.07f, -.96f}, {-.13f, -.64f}, {-.08f, -.32f}
    }};
    color(ink);
    for (std::size_t i = 1; i < path.size(); ++i) {
        const auto start = path[i - 1] * stretch;
        const auto delta = path[i] * stretch - start;
        glPushMatrix();
        glTranslatef(x + start.x, y + start.y, z);
        glRotatef(glm::degrees(std::atan2(-delta.x, delta.y)), 0, 0, 1);
        shapes::cylinder(.033f, glm::length(delta) + .022f, 6, false);
        glPopMatrix();
    }
}

constexpr unsigned digits[] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f};

void segments(unsigned mask, Color shade) {
    struct Segment { float x, y, w, h; };
    constexpr Segment layout[] = {
        {0,.15f,.14f,.03f},{.08f,.075f,.03f,.13f},{.08f,-.075f,.03f,.13f},
        {0,-.15f,.14f,.03f},{-.08f,-.075f,.03f,.13f},{-.08f,.075f,.03f,.13f},
        {0,0,.14f,.03f}
    };
    color(shade);
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    for (unsigned i = 0; i < 7; ++i) {
        if ((mask & (1u << i)) == 0) continue;
        const auto [x, y, w, h] = layout[i];
        glVertex3f(x - w / 2, y - h / 2, 0);
        glVertex3f(x + w / 2, y - h / 2, 0);
        glVertex3f(x + w / 2, y + h / 2, 0);
        glVertex3f(x - w / 2, y + h / 2, 0);
    }
    glEnd();
}

void pump(float x, float z, Color grade, bool premium, bool refueling) {
    glPushMatrix();
    glTranslatef(x, .20f, z);
    glPushMatrix();
    glScalef(1.05f, 1.8f, .78f);
    color(white);
    prism(cabinet, 0, 1);
    glPopMatrix();
    for (float side : {-1.f, 1.f}) {
        block(0, .54f, side * .399f, .76f, .72f, .035f, grade);
        block(0, 1.26f, side * .399f, .73f, .48f, .03f, ink);
        block(0, 1.34f, side * .421f, .44f, .16f, .014f, teal);
        glPushMatrix();
        glTranslatef(0, 1.34f, side * .431f);
        if (side < 0) glRotatef(180, 0, 1, 0);
        glScalef(.34f, .34f, 1);
        constexpr float offsets[] = {-.44f, -.15f, .23f, .52f};
        const unsigned display[] = {refueling ? digits[4] : 0u,
                                    refueling ? digits[5] : digits[0], digits[0], 0x38u};
        for (int i = 0; i < 4; ++i) {
            glPushMatrix();
            glTranslatef(offsets[i], 0, 0);
            segments(display[i], white);
            glPopMatrix();
        }
        color(white);
        glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);
        glVertex3f(.018f, -.164f, 0);
        glVertex3f(.073f, -.164f, 0);
        glVertex3f(.073f, -.109f, 0);
        glVertex3f(.018f, -.109f, 0);
        glEnd();
        glTranslatef(.12f, -2.38f, -.004f);
        // S identifies the premium island and U the regular islands.
        segments(premium ? 0x6d : 0x3e, white);
        glPopMatrix();
    }
    block(0, 1.78f, 0, .89f, .12f, .71f, grade);
    block(.53f, .98f, 0, .16f, .33f, .16f, ink);
    hangingHose(.63f, 1.48f, .12f, 1.05f);
    if (refueling) block(-.53f, 1.36f, .13f, .10f, .105f, .105f, ink);
    glPopMatrix();
}

void charger(float x, int number, bool connected) {
    constexpr Color shell{.78f, .84f, .83f};
    constexpr Color panelColour{.085f, .19f, .21f};
    glPushMatrix();
    glTranslatef(x, .14f, -23.8f);
    glPushMatrix();
    glScalef(.78f, 1.62f, .56f);
    color(shell);
    prism(cabinet, 0, 1);
    glPopMatrix();
    block(0, .083f, 0, .81f, .124f, .58f, ink);
    block(0, .885f, .283f, .532f, 1.34f, .023f, panelColour);
    block(0, .47f, .299f, .389f, .37f, .018f, {.062f, .45f, .43f});
    block(0, 1.245f, .302f, .440f, .345f, .024f, ink);
    block(0, 1.250f, .319f, .365f, .234f, .010f, {.16f, .33f, .38f});
    drawing::luminousPanel(0, 1.493f, .300f, .372f, .021f, .017f,
                          connected ? Color{.30f, 1.f, .59f} : Color{.30f, .67f, .72f});
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(-.075f, 1.278f, .325f);
    glScalef(.17f, .20f, 1);
    drawWayfindingLabel(0, 0, 0, "EV");
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0, .483f, .312f);
    glScalef(.66f, .66f, 1);
    segments(digits[number], white);
    glPopMatrix();
    glPopAttrib();
    if (connected) {
        block(.48f, 1.331f, .16f, .100f, .085f, .108f, ink);
        block(.415f, .92f, .13f, .094f, .213f, .137f, ink);
    } else {
        block(.43f, .91f, .13f, .14f, .29f, .14f, ink);
    }
    if (!connected) hangingHose(.48f, 1.36f, .16f, .94f);
    glPopMatrix();
}

constexpr float fuelDepth = 16.f;
constexpr float chargeDepth = 18.f;
constexpr float chargeCarX = 21.f;
constexpr float chargeCarZ = chargeDepth - 17.65f;
constexpr int bollardSlices = 8;

void bayNumber(int number, float x, float z) {
    block(x, 2.57f, z, .57f, .66f, .104f, ink);
    glPushMatrix();
    glTranslatef(x, 2.57f, z + .056f);
    glScalef(1.45f, 1.45f, 1);
    segments(digits[number], {1, .83f, .46f});
    glPopMatrix();
}

void bollard(float x, float z) {
    glPushMatrix();
    glTranslatef(x, .22f, z);
    color(ink);
    shapes::cylinder(.103f, .785f, bollardSlices);
    glTranslatef(0, .48f, 0);
    color(amber);
    shapes::cylinder(.106f, .145f, bollardSlices, false);
    glPopMatrix();
}

void fuelIslandSigns(float x, bool premium) {
    const Color green{.035f, .43f, .30f};
    block(x, 1.03f, 7.24f, .085f, 1.68f, .10f, ink);
    block(x, 1.89f, 7.24f, 1.72f, .64f, .115f, ink);
    block(x, 1.89f, 7.304f, 1.64f, .565f, .018f, {.96f, .93f, .84f});
    persianSign(Notice::noCard, x, 2.013f, 7.316f, 1.46f, .175f, ink);
    persianSign(Notice::noRequest, x, 1.775f, 7.316f, 1.47f, .148f, ink);
    if (premium) {
        block(x, 2.53f, 7.24f, 1.72f, .48f, .12f, green);
        persianSign(Notice::premium, x, 2.54f, 7.305f, 1.40f, .25f, white);
        block(x, 1.39f, 7.27f, 1.24f, .23f, .08f, green);
        persianSign(Notice::staff, x, 1.39f, 7.316f, 1.04f, .14f, white);
    }
}

void canopy(Context& ctx) {
    int bay = 1;
    glPushMatrix();  // station -> canopy
    glTranslatef(-15, 0, fuelDepth);
    for (float x : {-9.f, 0.f, 9.f}) {
        const bool premium = x > 0;
        const Color grade = premium ? Color{.07f, .48f, .31f} : amber;
        fuelIslandSigns(x, premium);
        const float plotX = x - 15;
        ctx.addCollider({plotX - .86f, .22f, fuelDepth + 7.16f},
                        {plotX + .86f, premium ? 2.77f : 2.21f, fuelDepth + 7.32f});
        block(x, .11f, 0, 1.95f, .22f, 16, white);
        block(x, .205f, 0, 1.72f, .05f, 15.62f, concrete);
        for (float end : {-7.8f, 7.8f})
            block(x, .228f, end, 1.65f, .012f, .20f, grade);
        const float height = 5.3f + std::abs(x) * .194f;
        for (float z : {-6.f, 6.f}) {
            block(x, height / 2, z, .48f, height, .60f, ink);
            block(x, height - .21f, z, .71f, .13f, .91f, {.25f, .31f, .32f});
        }
        for (float z : {-3.6f, 3.6f}) {
            pump(x, z, grade, premium, premium && z > 0);
            bayNumber(bay++, x, z + .31f);
            for (float offset : {-.82f, .82f}) {
                const float guardZ = z + 1.10f;
                bollard(x + offset, guardZ);
                const float centerX = x + offset - 15;
                ctx.addCollider({centerX - .11f, .22f, guardZ + fuelDepth - .11f},
                                {centerX + .11f, 1.04f, guardZ + fuelDepth + .11f});
            }
        }
    }

    glPushMatrix();  // canopy -> roof valley
    glTranslatef(0, 5.3f, 0);
    block(0, .32f, 0, .32f, .64f, 19, white);
    block(0, -.14f, 0, .38f, .19f, 19.04f, ink);
    drawing::tube({0, -.14f, -6.40f}, {0, -5.06f, -6.40f}, .075f, ink, 8);
    for (float wing : {-1.f, 1.f}) {
        glPushMatrix();  // roof valley -> folded wing
        glRotatef(wing * 11.f, 0, 0, 1);
        block(wing * 7, .32f, 0, 14, .64f, 19, white);
        for (float z : {-9.48f, 9.48f})
            block(wing * 7, .49f, z, 14, .44f, .26f, ink);
        for (float z : {-9.48f, 9.48f})
            block(wing * 7, .33f, z, 14, .08f, .28f, amber);
        block(wing * 13.95f, .42f, 0, .17f, .50f, 19, ink);
        block(wing * 14.043f, .32f, 0, .028f, .11f, 19, amber);
        for (float z : {-6.22f, 0.f, 6.22f})
            block(wing * 7.07f, -.079f, z, 13.68f, .163f, 6.13f,
                  z == 0 ? Color{.79f, .82f, .81f} : Color{.84f, .86f, .85f});
        for (float z : {-6.f, 6.f})
            block(wing * 7, -.152f, z, 13.8f, .14f, .18f, {.56f, .60f, .60f});

        for (float x : {3.f, 7.f, 11.f}) {
            for (float z : {-5.6f, 5.6f}) {
                glPushMatrix();  // folded wing -> fixture
                glTranslatef(wing * x, 0, z);
                block(0, -.10f, 0, 1.8f, .20f, .28f, ink);
                drawing::luminousPanel(0, -.22f, 0, 1.67f, .055f, .17f, {1, .88f, .67f});
                glPopMatrix();
            }
        }
        glPopMatrix();
    }
    block(0, .43f, 9.66f, 2.57f, .59f, .16f, ink);
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    drawWayfindingLabel(-.93f, .23f, 9.746f, "FUEL");
    glPopAttrib();
    glPopMatrix();
    glPopMatrix();
}

void chargeMark(float x, float z, int number) {
    glPushMatrix();
    glTranslatef(x, .040f, z);
    color(white);
    glBegin(GL_TRIANGLES);
    glNormal3f(0, 1, 0);
    for (float side : {-1.f, 1.f}) {
        glVertex3f(side * .20f, 0, side * -.65f);
        glVertex3f(side * -.40f, 0, side * .12f);
        glVertex3f(side * .09f, 0, side * .12f);
    }
    glEnd();
    glTranslatef(.80f, .001f, .025f);
    glRotatef(-90, 1, 0, 0);
    glScalef(2.6f, 2.6f, 1);
    segments(digits[number], white);
    glPopMatrix();
}

void chargingShelter() {
    glPushMatrix();
    glTranslatef(0, 0, chargeDepth);
    block(16, .08f, -24, 27, .16f, 2.8f, concrete);
    for (float x : {3.5f, 13.5f, 23.5f, 28.5f})
        block(x, 1.95f, -25, .26f, 3.9f, .32f, ink);
    glPushMatrix();
    glTranslatef(16, 4.12f, -20.6f);
    glRotatef(-5, 1, 0, 0);
    block(0, 0, 0, 27, .40f, 10.1f, white);
    block(0, .035f, 5.04f, 27, .32f, .19f, teal);
    block(0, .034f, 5.158f, 3.31f, .37f, .12f, ink);
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(-.33f, -.102f, 5.224f);
    glScalef(.78f, .76f, 1);
    drawWayfindingLabel(0, 0, 0, "EV");
    glPopMatrix();
    glPopAttrib();
    for (float x : {-13.4f, 13.4f})
        block(x, 0, 0, .18f, .30f, 10.1f, teal);
    for (float x : {-9.f, 0.f, 9.f})
        block(x, -.223f, 0, 8.91f, .053f, 9.91f,
              x == 0 ? Color{.73f, .79f, .79f} : Color{.82f, .85f, .83f});
    for (float x : {-9.8f, 0.f, 9.8f})
        drawing::luminousPanel(x, -.26f, 1.2f, 4.f, .045f, .115f, {.78f, .98f, .94f});
    glPopMatrix();
    for (int i = 0; i < 5; ++i) {
        const float x = 6.f + i * 5.f;
        charger(x, i + 1, x == chargeCarX);
        paving(x, .027f, -17.9f, 2.85f, 6.8f, {.08f, .36f, .34f});
        paving(x - 1.52f, .032f, -17.9f, .11f, 6.8f, white);
        paving(x + 1.52f, .032f, -17.9f, .11f, 6.8f, white);
        chargeMark(x, -15.23f, i + 1);
    }
    glPopMatrix();
}

void connectedChargingCable() {
    constexpr float portZ = chargeCarZ - 1.34f;
    block(chargeCarX + .928f, .758f, portZ, .044f, .121f, .142f, ink);
    block(chargeCarX + .975f, .755f, portZ, .067f, .080f, .086f, {.10f, .25f, .25f});
    block(chargeCarX + 1.036f, .754f, portZ, .072f, .061f, .069f, teal);
    glPushMatrix();
    glTranslatef(chargeCarX + .946f, .772f, portZ + .071f);
    glRotatef(56.f, 0, 1, 0);
    block(0, 0, .070f, .023f, .113f, .139f, {.15f, .43f, .47f});
    glPopMatrix();
    const std::array<glm::vec3, 8> cable{{
        {chargeCarX + .48f, 1.50f, chargeDepth - 23.64f},
        {chargeCarX + .74f, 1.10f, chargeDepth - 23.47f},
        {chargeCarX + .91f, .52f, chargeDepth - 23.14f},
        {chargeCarX + 1.02f, .19f, chargeDepth - 22.75f},
        {chargeCarX + 1.22f, .08f, chargeDepth - 22.12f},
        {chargeCarX + 1.33f, .22f, portZ - .84f},
        {chargeCarX + 1.29f, .63f, portZ - .28f},
        {chargeCarX + 1.069f, .754f, portZ}
    }};
    constexpr int steps = 3;
    constexpr int sides = 5;
    std::array<glm::vec3, (cable.size() - 1) * steps + 1> spine{};
    for (std::size_t i = 0; i + 1 < cable.size(); ++i) {
        const auto a = cable[i == 0 ? 0 : i - 1];
        const auto b = cable[i], c = cable[i + 1];
        const auto d = cable[std::min(i + 2, cable.size() - 1)];
        for (int step = 0; step < steps; ++step) {
            const float t = static_cast<float>(step) / steps;
            const auto tangent = c - a;
            const auto curvature = 2.f * a - 5.f * b + 4.f * c - d;
            const auto cubic = -a + 3.f * b - 3.f * c + d;
            spine[i * steps + step] = b + .5f * t * (tangent + t * (curvature + t * cubic));
        }
    }
    spine.back() = cable.back();
    const auto ringVertex = [&](std::size_t i, int side) {
        const auto previous = spine[i == 0 ? 0 : i - 1];
        const auto next = spine[std::min(i + 1, spine.size() - 1)];
        const auto tangent = glm::normalize(next - previous);
        const auto across = glm::normalize(glm::cross(tangent, glm::vec3{0, 1, 0}));
        const auto up = glm::cross(across, tangent);
        const float angle = 6.28318531f * side / sides;
        const auto normal = std::cos(angle) * across + std::sin(angle) * up;
        const auto p = spine[i] + .024f * normal;
        glNormal3f(normal.x, normal.y, normal.z);
        vertex(p);
    };
    color({.075f, .095f, .105f});
    for (std::size_t i = 1; i < spine.size(); ++i) {
        glBegin(GL_QUAD_STRIP);
        for (int side = 0; side <= sides; ++side) {
            ringVertex(i - 1, side);
            ringVertex(i, side);
        }
        glEnd();
    }
}

// Stations stand on either side of the optional service lane.
// The arm is centered at x=0 in its own frame, with the hinge at x=-2.4.
void barrier(float x, float yaw, float angle) {
    glPushMatrix();
    glTranslatef(x, 0, -35);
    glRotatef(yaw, 0, 1, 0);
    block(0, .6f, 0, .34f, 1.2f, .42f, ink);
    glTranslatef(2.4f, 1.05f, 0);
    const glm::vec3 pivot{-2.4f, 0, .16f};
    glTranslatef(pivot.x, pivot.y, pivot.z);      // T(p)
    glRotatef(angle, 0, 0, 1);                   // R
    glTranslatef(-pivot.x, -pivot.y, -pivot.z);   // T(-p)
    block(0, 0, .16f, 4.8f, .12f, .16f, white);
    for (float offset : {.7f, 1.8f, 2.9f, 4.f})
        block(offset - 2.4f, 0, .16f, .52f, .128f, .168f, amber);
    glPopMatrix();
}

constexpr float signX = -11.9f;
constexpr float signZ = 44.8f;
constexpr float signBase = .44f;
constexpr float signHeight = 7.8f;
constexpr float signShear = .09f;

void sign() {
    glPushMatrix();
    glTranslatef(signX, 0, signZ);
    block(0, signBase / 2, 0, 2.8f, signBase, 1.65f, concrete);
    // Lean the sign above its footing: x' = x + signShear * y, in column-major order.
    constexpr GLfloat shear[] = {
        1, 0, 0, 0,
        signShear, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    };
    glTranslatef(0, signBase, 0);
    glMultMatrixf(shear);
    glTranslatef(0, -signBase, 0);
    block(0, (signBase + signHeight) / 2, 0, 2.05f, signHeight - signBase, .75f, ink);

    block(-.18f, 6.05f, .40f, .85f, 1.20f, .09f, amber);
    block(-.18f, 6.25f, .46f, .63f, .37f, .05f, ink);
    block(.37f, 6.11f, .42f, .28f, .12f, .07f, amber);
    block(.56f, 5.94f, .42f, .12f, .42f, .07f, amber);
    block(.43f, 5.70f, .42f, .31f, .12f, .07f, amber);

    color(teal);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 0, 1);
    glVertex3f(0, 3.9f, .40f);
    glVertex3f(.28f, 4.77f, .40f);
    glVertex3f(-.62f, 3.78f, .40f);
    glVertex3f(-.13f, 3.78f, .40f);
    glVertex3f(-.35f, 2.99f, .40f);
    glVertex3f(.65f, 4.04f, .40f);
    glVertex3f(.16f, 4.04f, .40f);
    glVertex3f(.28f, 4.77f, .40f);
    glEnd();
    glPopMatrix();
}

void planter(float x, float z, float width, float depth) {
    block(x, .100f, z, width - .08f, .20f, depth - .08f, {.54f, .57f, .55f});
    block(x, .205f, z, width, .05f, depth, {.84f, .84f, .79f});
    paving(x, .233f, z, width - .14f, depth - .14f, {.19f, .15f, .10f});
    const unsigned theme = (width > 2.f ? 2u : 0u) + (x < 0.f ? 0u : 1u);
    drawMixedPlanting(x, .233f, z, width, depth, theme);
}

void tree(Context& ctx, float x, float z, float size) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    glScalef(size, size, size);
    color({.38f, .27f, .17f});
    shapes::cylinder(.19f, 3.2f, 8, false);
    for (const glm::vec3& crown : {glm::vec3{-.55f, 3.55f, 0},
                                   glm::vec3{.63f, 3.77f, .10f},
                                   glm::vec3{0, 4.38f, -.47f}}) {
        glPushMatrix();
        glTranslatef(crown.x, crown.y, crown.z);
        glScalef(1, 1.18f, .88f);
        color(crown.x < 0.f ? Color{.27f, .48f, .20f} : Color{.39f, .56f, .20f});
        shapes::sphere(1.13f, 5, 2);
        glPopMatrix();
    }
    glPopMatrix();
    const float radius = .19f * size;
    ctx.addCollider({x - radius, 0, z - radius}, {x + radius, 3.2f * size, z + radius});
}

void shortStayParking(Context& ctx) {
    constexpr float firstX = 13.6f;
    constexpr float bayWidth = 3.2f;
    constexpr float bayDepth = 6.0f;
    constexpr float rowZ = 19.f;
    constexpr int bays = 4;
    paving(firstX + (bays - 1) * bayWidth / 2, .024f, rowZ,
           bays * bayWidth, bayDepth, {.26f, .31f, .34f});
    for (int line = 0; line <= bays; ++line)
        paving(firstX + (line - .5f) * bayWidth, .035f, rowZ, .10f, bayDepth, white);
    for (int bay = 0; bay < bays; ++bay)
        paving(firstX + bay * bayWidth, .035f, rowZ - bayDepth / 2, bayWidth - .10f, .10f, white);

    // The striped pedestrian link meets the central walkway between the planters.
    for (int stripe = 0; stripe < 16; ++stripe)
        paving(1.90f + stripe * .67f, .042f, 15.f, .32f, 1.52f, white);
    paving(18.5f, .030f, 15.f, 13.f, 1.76f, {.77f, .72f, .57f});
    for (int joint = 0; joint < 7; ++joint)
        paving(12.6f + joint * 1.91f, .035f, 15.f, .032f, 1.73f, concrete * .74f);

    constexpr float postX = 25.55f;
    constexpr float postZ = 15.66f;
    block(postX, .91f, postZ, .082f, 1.82f, .082f, ink);
    block(postX, 1.89f, postZ, .67f, .62f, .10f, {.08f, .24f, .48f});
    block(postX, 1.385f, postZ, .99f, .34f, .09f, {.08f, .24f, .48f});
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    drawWayfindingLabel(postX - .185f, 1.705f, postZ + .054f, "P");
    glPushMatrix();
    glTranslatef(postX - .41f, 1.278f, postZ + .053f);
    glScalef(.235f, .27f, 1);
    drawWayfindingLabel(0, 0, 0, "CAFE");
    drawWayfindingLabel(0, .52f, 0, "MARKET");
    glPopMatrix();
    color(white);
    glBegin(GL_TRIANGLES);
    glNormal3f(0, 0, 1);
    glVertex3f(postX + .32f, 1.42f, postZ + .054f);
    glVertex3f(postX + .43f, 1.36f, postZ + .054f);
    glVertex3f(postX + .43f, 1.48f, postZ + .054f);
    glEnd();
    glPopAttrib();
    ctx.addCollider({postX - .047f, 0, postZ - .047f},
                    {postX + .047f, 2.20f, postZ + .047f});

    // Keep an open turning aisle in front of the parking bays.
    for (int dash = 0; dash < 4; ++dash)
        paving(13.f + dash * 3.9f, .025f, 27.5f, 1.45f, .11f, white);
}

void chargingRoutes(float gateDepth) {
    arrow(12.5f, gateDepth - 15, -90, teal);
    arrow(29.9f, 24.f, 0, teal);
    arrow(28.5f, chargeAisleZ, 90, teal);
    for (float x : {22.f, 16.f, 10.9f}) arrow(x, chargeAisleZ, 90, exitPaint);
    for (float z : {19.1f, 26.4f, 30.7f}) arrow(chargeReturnX, z, 180, exitPaint);
    arrow(4.1f, gateDepth - 12.75f, 132.f, exitPaint);
    paving(chargeReturnX, .044f, 33.6f, 3.9f, .24f, white);
    for (float side : {-1.f, 1.f})
        drawing::luminousPanel(chargeReturnX + side * 2.21f, .062f, 33.6f,
                              .17f, .025f, .18f, {.94f, .80f, .42f});
    for (float z : {17.2f, 20.5f, 23.8f, 27.1f, 30.4f}) {
        for (float side : {-1.f, 1.f})
            paving(chargeReturnX + side * 2.5f, .040f, z, .135f, 2.05f, exitPaint);
    }

    // The north side of the pedestals connects directly to the covered terrace.
    constexpr Color walkway{.75f, .70f, .56f};
    paving(12.4f, .032f, -9.30f, 21.4f, 1.8f, walkway);
    paving(18.f, .034f, -11.91f, 2.25f, 3.55f, walkway);
    for (int i = 0; i < 10; ++i)
        paving(2.5f + i * 2.05f, .035f, -9.30f, .035f, 1.76f, concrete * .75f);
}

void destinationSign(Context& ctx, float gateDepth) {
    constexpr float x = 10.8f;
    const float z = gateDepth - 6.2f;
    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(-32, 0, 1, 0);
    for (float side : {-1.f, 1.f})
        block(side * 1.09f, 1.03f, 0, .085f, 2.06f, .12f, ink);
    block(0, 1.96f, 0, 2.75f, 1.16f, .18f, ink);
    struct Row { float y, angle; Color shade; const char* label; };
    const Row rows[] = {{2.31f, 180.f, amber, "FUEL"}, {1.96f, 0.f, teal, "EV"},
                        {1.61f, 180.f, exitPaint, "EXIT"}};
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    for (const auto& row : rows) {
        glPushMatrix();
        glTranslatef(-.96f, row.y, .098f);
        glRotatef(row.angle, 0, 0, 1);
        color(row.shade);
        glBegin(GL_TRIANGLES);
        glNormal3f(0, 0, 1);
        glVertex3f(-.04f, -.112f, 0);
        glVertex3f(.175f, 0, 0);
        glVertex3f(-.04f, .112f, 0);
        glEnd();
        block(-.093f, 0, 0, .139f, .07f, .004f, row.shade);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-.53f, row.y - .11f, .101f);
        glScalef(.63f, .63f, 1);
        drawWayfindingLabel(0, 0, 0, row.label);
        glPopMatrix();
    }
    glPushMatrix();
    glRotatef(180, 0, 1, 0);
    drawWayfindingLabel(-.96f, 1.78f, .101f, "EXIT");
    glPopMatrix();
    glPopAttrib();
    glPopMatrix();
    ctx.addCollider({x - 1.23f, 0, z - .81f}, {x + 1.23f, 2.54f, z + .81f});
}

void fuelLaneMarkings(float gateDepth) {
    arrow(-10, gateDepth - 17, 90, amber);
    arrow(-23, gateDepth - 17, 90, amber);
    for (float x : {-28.7f, -19.3f, -9.3f}) {
        arrow(x, 28.6f, 0, amber);
        for (float z : {12.4f, 19.6f}) {
            for (float side : {-1.f, 1.f})
                paving(x + side * 1.28f, .041f, z, .11f, 5.0f, white);
            paving(x, .044f, z - 2.50f, 2.66f, .14f, amber);
        }
    }
    for (float x : {-9.3f, -19.3f, -27.7f}) arrow(x, 3.75f, 90, exitPaint);
    for (float z : {10.f, 22.f, 33.f}) arrow(-31.9f, z, 180, exitPaint);
    for (float x : {-25.f, -16.f, -6.6f}) arrow(x, gateDepth - 12.4f, -90, exitPaint);
    for (float x : {-28.f, -24.f, -20.f, -16.f, -12.f, -8.f})
        paving(x, .033f, gateDepth - 14.75f, 1.58f, .14f, exitPaint);
}

void terrain(Context& ctx) {
    const auto& plot = ctx.plot();
    const float halfWidth = plot.width / 2;
    const float halfDepth = plot.depth / 2;
    paving(0, .009f, 0, plot.width, plot.depth, grass);
    constexpr float drivewayLength = 11.f;
    constexpr float rearVerge = 8.f;
    // The driveway and the central asphalt meet at one edge without overlapping.
    paving(0, .016f, (rearVerge - drivewayLength) / 2,
           plot.width - 12, plot.depth - rearVerge - drivewayLength, asphalt);
    // Keep the entire gate clear and flare into the forecourt before the
    // pedestrian spine begins. The city owns the sidewalk beyond the gate.
    const float throat = plot.gateWidth / 2;
    const float flare = throat + 7;
    const std::array<glm::vec2, 4> driveway{{
        {-throat, halfDepth}, {-flare, halfDepth - drivewayLength},
        {flare, halfDepth - drivewayLength}, {throat, halfDepth}
    }};
    color(asphalt);
    prism(driveway, .015f, .018f);
    // Brushed concrete at the pumps, sandstone at the building, and asphalt
    // reserved for moving vehicles. Narrow joints keep the scale legible.
    paving(-15, .022f, fuelDepth, 28.1f, 18.4f, {.60f, .61f, .58f});
    for (int i = -4; i <= 4; ++i)
        paving(-15, .024f, fuelDepth + i * 2.15f, 28.0f, .030f, {.43f, .45f, .43f});
    for (float x : {-28.8f, -1.2f})
        paving(x, .025f, fuelDepth, .14f, 18.2f, {.95f, .77f, .36f});
    for (float x : {-29.f, -.9f})
        paving(x, .020f, fuelDepth, .72f, 18.4f, {.33f, .36f, .36f});

    paving(0, .022f, -27.85f, 22.8f, 3.5f, {.75f, .72f, .65f});
    for (int i = -5; i <= 5; ++i)
        paving(i * 2.f, .024f, -27.85f, .027f, 3.48f, {.52f, .51f, .48f});
    paving(0, .021f, -26.4f, 46, 1.5f, concrete);
    paving(0, .022f, -.75f, 3.46f, 51.5f, {.44f, .47f, .45f});
    for (float side : {-1.f, 1.f}) {
        paving(side * 1.68f, .033f, -.75f, .11f, 51.5f, {.91f, .79f, .44f});
        paving(side * 1.68f, .033f, -27.96f, .11f, 3.10f, {.91f, .79f, .44f});
    }
    for (int row = 0; row < 23; ++row) {
        const float z = 23.8f - row * 2.2f;
        const Color tile = row % 3 == 1 ? Color{.79f, .76f, .68f} : Color{.83f, .80f, .72f};
        for (float x : {-1.05f, 1.05f})
            paving(x, .027f, z, 1.29f, 2.165f, tile);
        paving(0, .027f, z, .77f, 2.165f, {.90f, .86f, .77f});
    }

    for (float side : {-1.f, 1.f}) {
        planter(side * 7.6f, halfDepth - 2.7f, 2.25f, 1.12f);
        for (float z : {-12.8f, 7.f})
            planter(side * 2.45f, z, 1.14f, 2.65f);
    }

    // A dashed centerline marks the gate lanes. Further in, the forecourt is open
    // across its width so an arriving vehicle can turn towards either bay.
    for (float distance : {1.6f, 4.5f, 7.4f})
        paving(0, .024f, halfDepth - distance, .11f, 1.35f, white);
    arrow(throat / 2, halfDepth - 5, 0);
    arrow(-throat / 2, halfDepth - 5, 180);
    fuelLaneMarkings(halfDepth);
    chargingRoutes(halfDepth);
    destinationSign(ctx, halfDepth);

    shortStayParking(ctx);
    for (int i = -4; i <= 4; ++i)
        paving(i * .49f, .031f, 27, .23f, 4, white);
    arrow(15, -8, 90);

    for (float z : {-35.f, -18.f, 0.f, 18.f, 35.f}) {
        for (float x : {-halfWidth + 3.4f, halfWidth - 3.4f}) {
            block(x, .18f, z, 3.9f, .36f, 5.2f, concrete);
            block(x, .33f, z, 3.6f, .10f, 4.9f, grass);
            lamp(x, z, x < 0 ? 90.f : -90.f);
        }
    }
    for (float side : {-1.f, 1.f}) {
        for (float z : {-31.f, -15.f, 10.f, 28.f})
            tree(ctx, side * (halfWidth - 3.2f), z, .92f);
        drawBranchingTree(ctx, side * 14.8f, -halfDepth + 6.f, side * 28.f);
        for (float x : {24.f, 32.f})
            tree(ctx, side * x, -halfDepth + 6.f, 1.12f);
    }

    for (float x : {-24.f, -12.f, 0.f, 12.f, 24.f}) {
        block(x, .18f, -halfDepth + 4, 8, .36f, 3.4f, concrete);
        block(x, .33f, -halfDepth + 4, 7.7f, .10f, 3.1f, grass);
    }
}
}  // namespace

class FuelStation : public citylab::Zone {
public:
    void init(citylab::Context& ctx) override {
        for (float x : {-24.f, -15.f, -6.f}) {
            for (float z : {-6.f, 6.f})
                ctx.addCollider({x - .24f, 0, z + fuelDepth - .30f}, {x + .24f, 5.3f + std::abs(x + 15) * .194f, z + fuelDepth + .30f});
            for (float z : {-3.6f, 3.6f})
                ctx.addCollider({x - .53f, 0, z + fuelDepth - .40f}, {x + .62f, 2, z + fuelDepth + .40f});
        }
        for (float x : {6.f, 11.f, 16.f, 21.f, 26.f})
            ctx.addCollider({x - .41f, 0, chargeDepth - 24.1f},
                            {x + .78f, 1.8f, chargeDepth - 23.46f});
        for (float x : {3.5f, 13.5f, 23.5f, 28.5f})
            ctx.addCollider({x - .13f, 0, chargeDepth - 25.16f}, {x + .13f, 3.9f, chargeDepth - 24.84f});
        ctx.addCollider({signX - 1.025f, signBase, signZ - .375f},
                        {signX + 1.025f + signShear * (signHeight - signBase), signHeight, signZ + .375f});

        scenery_ = glGenLists(1);
        glNewList(scenery_, GL_COMPILE);
        terrain(ctx);
        canopy(ctx);
        buildStaffFacilities(ctx, -6.f, fuelDepth + 3.6f);
        buildTankerBay(ctx);
        drawWaterTank(ctx, -27.65f, -31.4f);
        chargingShelter();
        buildParkedEv(ctx, chargeCarX, chargeCarZ);
        connectedChargingCable();
        buildWaitingTerrace(ctx);
        buildServiceBuilding(ctx);
        barrier(11, 0, 61);
        barrier(21, 180, 51);
        sign();
        drawServiceGlazing();
        glEndList();
    }

    void draw(const citylab::Context&) const override {
        glCallList(scenery_);
    }

private:
    GLuint scenery_ = 0;
};
}  // namespace team22

CITYLAB_REGISTER_ZONE(team22::FuelStation);
