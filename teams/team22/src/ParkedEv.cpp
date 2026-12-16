#include "Forecourt.h"
#include "Drawing.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace team22 {
namespace {
using namespace drawing;
constexpr Color evPaint{.15f, .43f, .47f};
constexpr Color sill{.062f, .096f, .106f};
constexpr Color rubber{.038f, .045f, .050f};
constexpr Color glass{.10f, .19f, .25f};
constexpr Color rim{.62f, .69f, .71f};
constexpr float axleFront = -1.35f;
constexpr float axleRear = 1.32f;
constexpr float tireRadius = .327f;
constexpr float archRadius = .393f;
constexpr float rocker = .235f;

void panel(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d, Color shade) {
    const auto normal = glm::normalize(glm::cross(b - a, c - a));
    color(shade);
    glBegin(GL_QUADS);
    glNormal3f(normal.x, normal.y, normal.z);
    for (const auto& p : {a, b, c, d}) glVertex3f(p.x, p.y, p.z);
    glEnd();
}

void sidePanel(float side, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d, Color shade) {
    if (side > 0) {
        panel(a, b, c, d, shade);
    } else {
        const glm::vec3 mirror{-1, 1, 1};
        panel(b * mirror, a * mirror, d * mirror, c * mirror, shade);
    }
}

void wheel(float side, float z, int slices, int spokes) {
    using namespace citylab;
    glPushMatrix();
    glTranslatef(side * .745f, tireRadius, z);
    glRotatef(-90 * side, 0, 0, 1);
    color(rubber);
    shapes::cylinder(tireRadius, .228f, slices);
    glTranslatef(0, .230f, 0);
    color(rim);
    shapes::disk(.235f, slices);
    glTranslatef(0, .002f, 0);
    color(sill);
    shapes::disk(.209f, slices);
    for (int spoke = 0; spoke < spokes; ++spoke) {
        glPushMatrix();
        glRotatef(360.f * spoke / spokes, 0, 1, 0);
        block(0, .005f, .134f, .037f, .010f, .151f, rim);
        glPopMatrix();
    }
    color(rim);
    shapes::cylinder(.058f, .015f, 10);
    glPopMatrix();
}

struct Section { float z, width, shoulder, top; };
constexpr std::array<Section, 10> bodyProfile{{
    {-2.16f, .69f, .55f, .64f}, {-2.03f, .826f, .63f, .722f},
    {-1.72f, .925f, .68f, .77f}, {-1.14f, .957f, .713f, .807f},
    {-.68f, .961f, .72f, .824f}, {.50f, .959f, .729f, .829f},
    {1.19f, .963f, .747f, .84f}, {1.69f, .951f, .755f, .849f},
    {2.01f, .875f, .729f, .816f}, {2.16f, .784f, .683f, .758f}
}};

Section sampleBody(float z) {
    const auto next = std::lower_bound(bodyProfile.begin() + 1, bodyProfile.end(), z,
        [](const Section& section, float at) { return section.z < at; });
    const auto a = *(next - 1), b = *next;
    const float t = (z - a.z) / (b.z - a.z);
    return {z, glm::mix(a.width, b.width, t), glm::mix(a.shoulder, b.shoulder, t),
            glm::mix(a.top, b.top, t)};
}

float bodyBottom(float z) {
    const float fromAxle = std::min(std::abs(z - axleFront), std::abs(z - axleRear));
    if (fromAxle >= archRadius) return rocker;
    return rocker + (2.f * tireRadius + .045f - rocker) *
        std::sqrt(1.f - fromAxle * fromAxle / (archRadius * archRadius));
}

glm::vec3 shoulder(const Section& section) { return {section.width, section.shoulder, section.z}; }
glm::vec3 deck(const Section& section) { return {section.width - .074f, section.top, section.z}; }
glm::vec3 lowerEdge(const Section& section) { return {section.width - .04f, bodyBottom(section.z), section.z}; }

void bodyShell(Color paint) {
    std::array<float, bodyProfile.size() + 18> positions{};
    auto position = positions.begin();
    for (const auto& section : bodyProfile) *position++ = section.z;
    for (float axle : {axleFront, axleRear}) {
        for (int step = -4; step <= 4; ++step) *position++ = axle + archRadius * step / 4.f;
    }
    std::sort(positions.begin(), positions.end());
    for (std::size_t i = 1; i < positions.size(); ++i) {
        const auto a = sampleBody(positions[i - 1]);
        const auto b = sampleBody(positions[i]);
        const auto aDeck = deck(a), bDeck = deck(b);
        const auto aLower = lowerEdge(a), bLower = lowerEdge(b);
        const glm::vec3 mirror{-1, 1, 1};
        panel(aDeck * mirror, bDeck * mirror, bDeck, aDeck, paint);
        panel(aLower, bLower, bLower * mirror, aLower * mirror, sill);
        for (float side : {-1.f, 1.f}) {
            sidePanel(side, aLower, shoulder(a), shoulder(b), bLower, paint);
            sidePanel(side, shoulder(a), aDeck, bDeck, shoulder(b), paint * 1.08f);
        }
    }
    const auto a = bodyProfile.front(), b = bodyProfile.back();
    for (const auto& end : {a, b}) {
        const glm::vec3 mirror{-1, 1, 1};
        const auto bottom = lowerEdge(end), middle = shoulder(end), top = deck(end);
        const auto bumper = glm::mix(bottom, middle, .53f);
        if (end.z < 0) {
            panel(bottom, bottom * mirror, bumper * mirror, bumper, sill);
            panel(bumper, bumper * mirror, middle * mirror, middle, paint * .88f);
            panel(middle, middle * mirror, top * mirror, top, paint);
        } else {
            panel(bottom * mirror, bottom, bumper, bumper * mirror, sill);
            panel(bumper * mirror, bumper, middle, middle * mirror, paint * .88f);
            panel(middle * mirror, middle, top, top * mirror, paint);
        }
    }
}

void glasshouse(Color paint, bool sedan) {
    // Asymmetric windshields give the hatchback a clear nose and tail.
    const glm::vec3 baseFront{.767f, .821f, -1.10f};
    const glm::vec3 roofFront{.615f, 1.423f, -.486f};
    const glm::vec3 roofRear = sedan ? glm::vec3{.572f, 1.416f, .45f}
                                    : glm::vec3{.602f, 1.425f, .805f};
    const glm::vec3 baseRear = sedan ? glm::vec3{.752f, .836f, 1.19f}
                                    : glm::vec3{.779f, .846f, 1.629f};
    const glm::vec3 mirror{-1, 1, 1};
    panel(baseFront, baseFront * mirror, roofFront * mirror, roofFront, glass);
    panel(baseRear * mirror, baseRear, roofRear, roofRear * mirror, glass * .91f);
    panel(roofFront * mirror, roofRear * mirror, roofRear, roofFront, sill);
    constexpr std::array<float, 8> sections{0.f, .055f, .435f, .477f, .810f, .852f, .934f, 1.f};
    for (float side : {-1.f, 1.f}) {
        for (std::size_t i = 1; i < sections.size(); ++i) {
            const float a = sections[i - 1], b = sections[i];
            sidePanel(side, glm::mix(baseFront, baseRear, a), glm::mix(roofFront, roofRear, a),
                      glm::mix(roofFront, roofRear, b), glm::mix(baseFront, baseRear, b),
                      i % 2 && i < 7 ? sill : glass);
        }
        block(side * .891f, .844f, -.806f, .215f, .098f, .193f, paint);
        block(side * .981f, .831f, -.808f, .017f, .047f, .116f, sill);
        for (float z : {-.105f, .791f}) block(side * .954f, .692f, z, .022f, .020f, .115f, sill);
    }
}

void trim(Color paint) {
    // Thin lighting strips follow the fascia, with red wrap-around tails.
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    for (float side : {-1.f, 1.f}) {
        const glm::vec3 a{.25f, .578f, -2.183f}, b{.585f, .578f, -2.183f};
        const glm::vec3 c{.688f, .633f, -2.154f}, d{.25f, .621f, -2.183f};
        const glm::vec3 mirror{-1, 1, 1};
        if (side > 0) panel(b, a, d, c, {.85f, .95f, 1.f});
        else panel(a * mirror, b * mirror, c * mirror, d * mirror, {.85f, .95f, 1.f});
        sidePanel(side, {.781f,.686f,2.164f}, {.781f,.727f,2.164f},
                  {.875f,.764f,1.995f}, {.875f,.722f,1.995f}, {.77f, .10f, .094f});
    }
    block(0, .705f, 2.162f, 1.55f, .035f, .009f, {.81f, .07f, .06f});
    glPopAttrib();
    block(0, .451f, -2.162f, .755f, .092f, .040f, rubber);
    block(0, .503f, 2.172f, .323f, .081f, .026f, {.83f, .87f, .86f});
    block(0, .751f, 2.160f, .14f, .018f, .020f, rim);
}
void parkedCar(citylab::Context& ctx, float x, float z, Color paint, bool sedan) {
    glPushMatrix();
    glTranslatef(x, .033f, z);
    paving(0, .009f, 0, 1.98f, 4.44f, {.08f, .15f, .14f});
    bodyShell(paint);
    glasshouse(paint, sedan);
    trim(paint);
    for (float side : {-1.f, 1.f})
        for (float axle : {axleFront, axleRear}) wheel(side, axle, sedan ? 12 : 20, sedan ? 4 : 5);
    glPopMatrix();
    ctx.addCollider({x - 1.06f, 0, z - 2.20f}, {x + 1.06f, 1.47f, z + 2.20f});
}
}  // namespace

void buildParkedEv(citylab::Context& ctx, float x, float z) {
    parkedCar(ctx, x, z, evPaint, false);
}

void buildFuelCar(citylab::Context& ctx, float x, float z) {
    parkedCar(ctx, x, z, {.55f, .21f, .16f}, true);
}
}
