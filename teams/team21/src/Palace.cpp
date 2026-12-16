#include "Palace.h"
#include "Geometry.h"

#include <array>
#include <cmath>
#include <string_view>

namespace team21 {
namespace {

constexpr float pi = 3.14159265f;
constexpr float palaceZ = -13;
constexpr float facadeZ = 10.1f;
constexpr float clockHeight = 27.1f;
constexpr float towerDepth = 2.25f;
constexpr float towerHalfWidth = 3.4f;
constexpr Color darkRoof{0.20f, 0.23f, 0.25f};
constexpr Color dialStone{0.80f, 0.67f, 0.43f};
constexpr Color windowStone{0.58f, 0.54f, 0.47f};
constexpr float embeddedBack = -0.16f;

void surface(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d) {
    const auto normal = glm::normalize(glm::cross(b - a, c - a));
    glNormal3f(normal.x, normal.y, normal.z);
    for (const glm::vec3 point : {a, b, c, d}) glVertex3f(point.x, point.y, point.z);
}

struct ProfilePoint {
    float x, y;
};

ProfilePoint archPoint(int segment, float radius, float spring, int segments) {
    const float angle = pi * segment / segments;
    return {radius * std::cos(angle), spring + radius * std::sin(angle)};
}

void vertex(ProfilePoint point, float z) {
    glVertex3f(point.x, point.y, z);
}

// Emit cap quads. Clock brows are closed, and window trim ends inside the masonry.
void archCap(float inner, float outer, float spring, float depth, int segments, bool wallMounted = false) {
    const float back = wallMounted ? embeddedBack : 0;
    for (int i = 0; i < segments; ++i) {
        const auto a = archPoint(i, inner, spring, segments);
        const auto b = archPoint(i + 1, inner, spring, segments);
        const auto c = archPoint(i + 1, outer, spring, segments);
        const auto d = archPoint(i, outer, spring, segments);

        glNormal3f(0, 0, 1);
        vertex(a, depth); vertex(d, depth); vertex(c, depth); vertex(b, depth);
        if (!wallMounted) {
            glNormal3f(0, 0, -1);
            vertex(b, back); vertex(c, back); vertex(d, back); vertex(a, back);
        }

        const float middle = pi * (i + 0.5f) / segments;
        glNormal3f(std::cos(middle), std::sin(middle), 0);
        vertex(d, back); vertex(c, back); vertex(c, depth); vertex(d, depth);
        glNormal3f(-std::cos(middle), -std::sin(middle), 0);
        vertex(a, depth); vertex(b, depth); vertex(b, back); vertex(a, back);
    }
    if (!wallMounted) {
        glNormal3f(0, -1, 0);
        for (float side : {1.0f, -1.0f}) {
            const ProfilePoint left{side > 0 ? inner : -outer, spring};
            const ProfilePoint right{side > 0 ? outer : -inner, spring};
            vertex(left, back); vertex(right, back); vertex(right, depth); vertex(left, depth);
        }
    }
}

void archedOpening(bool doorway, int segments) {
    constexpr float spring = 1.65f;
    constexpr float inner = 0.53f;
    constexpr float outer = 0.67f;
    constexpr float depth = 0.16f;
    color(doorway ? metal : glass);
    glNormal3f(0, 0, 1);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0, spring, 0.025f);
    for (int i = 0; i <= segments; ++i) vertex(archPoint(i, inner, spring, segments), 0.025f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex3f(-inner, 0, 0.025f); glVertex3f(inner, 0, 0.025f);
    glVertex3f(inner, spring, 0.025f); glVertex3f(-inner, spring, 0.025f);
    color(trim);
    archCap(inner, outer, spring, depth, segments, true);
    for (float side : {-1.0f, 1.0f}) {
        const float left = side < 0 ? -outer : inner;
        const float right = side < 0 ? -inner : outer;
        surface({left, 0, depth}, {right, 0, depth}, {right, spring, depth}, {left, spring, depth});
        surface({left, 0, embeddedBack}, {left, 0, depth},
                {left, spring, depth}, {left, spring, embeddedBack});
        surface({right, 0, depth}, {right, 0, embeddedBack},
                {right, spring, embeddedBack}, {right, spring, depth});
    }
    boxFaces(0, 0, 0.12f, 1.52f, 0.14f, 0.34f);
    // Mullions lie on the glazing and only need their exposed front faces.
    color(baseStone);
    glNormal3f(0, 0, 1);
    constexpr float front = 0.055f;
    glVertex3f(-0.025f, 0, front); glVertex3f(0.025f, 0, front);
    glVertex3f(0.025f, spring + 0.32f, front); glVertex3f(-0.025f, spring + 0.32f, front);
    if (!doorway) {
        for (float side : {-1.0f, 1.0f}) {
            const float left = side < 0 ? -inner : 0.025f;
            const float right = side < 0 ? -0.025f : inner;
            glVertex3f(left, spring - 0.1025f, front); glVertex3f(right, spring - 0.1025f, front);
            glVertex3f(right, spring - 0.0575f, front); glVertex3f(left, spring - 0.0575f, front);
        }
    }
    glEnd();
}

void opening(float x, float y, float z, float yaw, float width, float height,
             int segments = 8, bool doorway = false) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(yaw, 0, 1, 0);
    glScalef(width, height, 1);
    archedOpening(doorway, segments);
    glPopMatrix();
}

void pilaster() {
    box(0, 0.24f, 0, 0.75f, 0.48f, 0.48f, baseStone);
    box(0, 1.73f, 0, 0.46f, 2.5f, 0.34f, stone);
    box(0, 3.04f, 0, 0.7f, 0.20f, 0.50f, trim);
}

// The outer blocks turn at a single corner beyond each straight connector.
struct WingStation {
    float x, back, front;
};

constexpr std::array<WingStation, 6> wingStations{{
    {5.9f, -11.2f, 8.8f}, {11.1f, -11.2f, 8.8f},
    {16.3f, -11.2f, 8.8f}, {19.5f, -8.0f, 8.8f},
    {25.1f, -3.5f, 13.3f}, {30.7f, 1.0f, 17.8f},
}};
constexpr std::array<float, 3> wingFloors{1.23f, 4.12f, 7.65f};


WingStation wingStation(int index, float side, float lip) {
    const int last = static_cast<int>(wingStations.size()) - 1;
    const int stationIndex = side > 0 ? index : last - index;
    const auto station = wingStations[stationIndex];
    const float x = side * (station.x + (stationIndex == last ? lip : 0));
    return {x, station.back - lip, station.front + lip};
}

void wingMasonry(float side, float bottom, float top, float lip, Color finish) {
    const int last = static_cast<int>(wingStations.size()) - 1;
    color(finish);
    glBegin(GL_QUADS);
    for (int i = 0; i < last; ++i) {
        const auto a = wingStation(i, side, lip);
        const auto b = wingStation(i + 1, side, lip);
        surface({a.x, bottom, a.front}, {b.x, bottom, b.front},
                {b.x, top, b.front}, {a.x, top, a.front});
        surface({b.x, bottom, b.back}, {a.x, bottom, a.back},
                {a.x, top, a.back}, {b.x, top, b.back});
        surface({a.x, top, a.front}, {b.x, top, b.front},
                {b.x, top, b.back}, {a.x, top, a.back});
        surface({a.x, bottom, a.back}, {b.x, bottom, b.back},
                {b.x, bottom, b.front}, {a.x, bottom, a.front});
    }
    const auto left = wingStation(0, side, lip);
    const auto right = wingStation(last, side, lip);
    surface({left.x, bottom, left.back}, {left.x, bottom, left.front},
            {left.x, top, left.front}, {left.x, top, left.back});
    surface({right.x, bottom, right.front}, {right.x, bottom, right.back},
            {right.x, top, right.back}, {right.x, top, right.front});
    glEnd();
}

constexpr float roofEave = 11.68f;
constexpr int roofSeamCount = 7;
constexpr Color zinc{0.44f, 0.48f, 0.52f};
constexpr Color roofSeam{0.34f, 0.39f, 0.43f};

void vent(glm::vec3 base) {
    glPushMatrix();
    glTranslatef(base.x, base.y, base.z);
    box(0, 0.15f, 0, 0.46f, 0.55f, 0.47f, baseStone);
    box(0, 0.44f, 0, 0.59f, 0.13f, 0.60f, zinc);
    box(0, 0.55f, 0, 0.44f, 0.11f, 0.44f, darkRoof);
    glPopMatrix();
}

void wingRoofSection(float side, int inner, int outer, float ridge) {
    const int last = static_cast<int>(wingStations.size()) - 1;
    const int first = side > 0 ? inner : last - outer;
    const int final = side > 0 ? outer : last - inner;
    const auto left = wingStation(first, side, 0.24f);
    const auto right = wingStation(final, side, 0.24f);
    glBegin(GL_QUADS);
    for (int i = first; i < final; ++i) {
        const auto a = wingStation(i, side, 0.24f);
        const auto b = wingStation(i + 1, side, 0.24f);
        for (float slope : {-1.0f, 1.0f}) {
            const glm::vec3 lowA{a.x, roofEave, slope > 0 ? a.front : a.back};
            const glm::vec3 lowB{b.x, roofEave, slope > 0 ? b.front : b.back};
            const glm::vec3 highA{a.x, ridge, (a.front + a.back) / 2};
            const glm::vec3 highB{b.x, ridge, (b.front + b.back) / 2};
            color(slope > 0 ? zinc : roof);
            if (slope > 0) surface(lowA, lowB, highB, highA);
            else surface(highA, highB, lowB, lowA);

            // Raised standing seams follow each roof slope from gutter to ridge.
            color(roofSeam);
            constexpr glm::vec3 offset{0, 0.084f, 0};
            for (int panel = 0; panel < roofSeamCount; ++panel) {
                const float t = (panel + 0.5f) / 7;
                const float u = t + 0.10f / (b.x - a.x);
                const auto p = glm::mix(lowA, lowB, t) + offset;
                const auto q = glm::mix(lowA, lowB, u) + offset;
                const auto r = glm::mix(highA, highB, u) + offset;
                const auto s = glm::mix(highA, highB, t) + offset;
                if (slope > 0) surface(p, q, r, s);
                else surface(s, r, q, p);
            }
        }

        color(zinc);
        constexpr float capHalfWidth = 0.13f;
        const float za = (a.front + a.back) / 2;
        const float zb = (b.front + b.back) / 2;
        surface({a.x, ridge + 0.045f, za + capHalfWidth}, {b.x, ridge + 0.045f, zb + capHalfWidth},
                {b.x, ridge + 0.045f, zb - capHalfWidth}, {a.x, ridge + 0.045f, za - capHalfWidth});
    }
    glEnd();

    color(darkRoof);
    glBegin(GL_TRIANGLES);
    glNormal3f(-1, 0, 0);
    glVertex3f(left.x, roofEave, left.back);
    glVertex3f(left.x, roofEave, left.front);
    glVertex3f(left.x, ridge, (left.front + left.back) / 2);
    glNormal3f(1, 0, 0);
    glVertex3f(right.x, roofEave, right.front);
    glVertex3f(right.x, roofEave, right.back);
    glVertex3f(right.x, ridge, (right.front + right.back) / 2);
    glEnd();

    for (float fraction : {0.24f, 0.54f, 0.80f}) {
        const float x = side > 0 ? fraction : 1 - fraction;
        const float z = fraction == 0.54f ? 0.67f : 0.30f;
        const float back = glm::mix(left.back, right.back, x);
        const float front = glm::mix(left.front, right.front, x);
        const float y = glm::mix(roofEave, ridge, 1 - 2 * std::abs(z - 0.5f));
        vent({glm::mix(left.x, right.x, x), y, glm::mix(back, front, z)});
    }
}

void wingRoof(float side) {
    wingRoofSection(side, 0, 2, 14.22f);
    wingRoofSection(side, 3, 5, 13.96f);

    // Flat lead-covered link between the two gables.
    const auto a = wingStation(2, side, 0);
    const auto b = wingStation(3, side, 0);
    color(darkRoof);
    glBegin(GL_QUADS);
    surface({a.x, 11.72f, a.front}, {b.x, 11.72f, b.front},
            {b.x, 11.72f, b.back}, {a.x, 11.72f, a.back});
    glEnd();
    box(side * 17.9f, 11.86f, 3.9f, 2.5f, 0.28f, 3.7f, baseStone);
    box(side * 17.9f, 12.02f, 3.9f, 2.56f, 0.10f, 3.78f, zinc);
}

void wing(float side, const Appearance& appearance) {
    wingMasonry(side, 0, 11.3f, 0, stone);
    wingMasonry(side, 0, 1.10f, 0.13f, baseStone);
    glow(appearance, Accent::stone);
    for (float y : {3.8f, 7.25f, 10.85f}) {
        wingMasonry(side, y - 0.085f, y + 0.085f, 0.18f, trim);
    }
    glow(appearance, Accent::off);
    wingMasonry(side, 11.30f, 11.69f, 0.29f, baseStone);
    wingRoof(side);

    for (std::size_t panel = 1; panel < wingStations.size(); ++panel) {
        const auto a = wingStations[panel - 1];
        const auto b = wingStations[panel];
        const float span = b.x - a.x;
        const float frontYaw = -side * std::atan2(b.front - a.front, span) * 180 / pi;
        const float rearYaw = 180 - side * std::atan2(b.back - a.back, span) * 180 / pi;
        const float x = side * (a.x + b.x) / 2;
        for (float y : wingFloors) {
            opening(x, y, (a.front + b.front) / 2 + 0.04f, frontYaw, 1.15f, 0.91f, 6);
            opening(x, y, (a.back + b.back) / 2 - 0.04f, rearYaw, 1.0f, 0.91f, 6);
        }
        glPushMatrix();
        glTranslatef(side * (b.x - 0.14f), 7.25f, b.front + 0.02f);
        glRotatef(frontYaw, 0, 1, 0);
        pilaster();
        glPopMatrix();
    }
    const auto tip = wingStations.back();
    for (float fraction : {0.19f, 0.50f, 0.81f}) {
        const float z = tip.back + fraction * (tip.front - tip.back);
        for (float y : wingFloors) {
            opening(side * (tip.x + 0.025f), y, z, side * 90, 1.0f, 0.91f, 6);
        }
    }

    const auto elbow = wingStations[3];
    box(side * elbow.x, 5.65f, elbow.front + 0.04f, 0.60f, 11.3f, 0.42f, windowStone);
}

void dialStroke(glm::vec2 a, glm::vec2 b, float thickness, float z) {
    const auto direction = glm::normalize(b - a);
    const auto edge = glm::vec2(-direction.y, direction.x) * (thickness / 2);
    for (const auto point : {a - edge, b - edge, b + edge, a + edge}) {
        glVertex3f(point.x, point.y, z);
    }
}

float glyphWidth(char mark) {
    return mark == 'I' ? 0.102f : 0.155f;
}

void romanNumeral(std::string_view text, glm::vec2 center) {
    constexpr float height = 0.260f, gap = 0.029f, faceZ = 0.055f;
    float width = -gap;
    for (char mark : text) width += glyphWidth(mark) + gap;
    float left = center.x - width / 2;
    const float top = center.y + height / 2;
    const float bottom = center.y - height / 2;
    for (char mark : text) {
        const float span = glyphWidth(mark);
        const float right = left + span;
        const float mid = (left + right) / 2;
        if (mark == 'I') {
            dialStroke({mid, bottom}, {mid, top}, 0.034f, faceZ);
            dialStroke({left, top}, {right, top}, 0.021f, faceZ);
            dialStroke({left, bottom}, {right, bottom}, 0.021f, faceZ);
        } else if (mark == 'V') {
            dialStroke({left, top}, {mid, bottom}, 0.034f, faceZ);
            dialStroke({mid, bottom}, {right, top}, 0.034f, faceZ);
        } else {
            dialStroke({left, top}, {right, bottom}, 0.034f, faceZ);
            dialStroke({left, bottom}, {right, top}, 0.034f, faceZ);
        }
        left = right + gap;
    }
}

void dialMarks() {
    constexpr std::array<std::string_view, 12> numerals{
        "XII", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI",
    };
    constexpr Color ink{0.12f, 0.105f, 0.087f};
    color(ink);
    glNormal3f(0, 0, 1);
    glBegin(GL_QUADS);
    const float angleStep = 2.0f * pi / static_cast<float>(numerals.size());



    for (std::size_t hour = 0; hour < numerals.size(); ++hour) {
    const float angle = angleStep * static_cast<float>(hour);
    romanNumeral(numerals[hour], {1.19f * std::sin(angle), 1.19f * std::cos(angle)});
}
    for (int minute = 0; minute < 60; ++minute) {
        const float angle = pi * minute / 30;
        const glm::vec2 direction{std::sin(angle), std::cos(angle)};
        const bool major = minute % 5 == 0;
        dialStroke(direction * (major ? 1.465f : 1.51f), direction * 1.55f,
                   major ? 0.032f : 0.018f, 0.055f);
    }
    glEnd();

    // A fine railway track separates the lettering from the clock hands.
    color({0.36f, 0.32f, 0.25f});
    glBegin(GL_QUAD_STRIP);
    for (int mark = 0; mark <= 32; ++mark) {
        const float angle = pi * mark / 16;
        const float x = std::cos(angle), y = std::sin(angle);
        glVertex3f(0.936f * x, 0.936f * y, 0.053f);
        glVertex3f(0.956f * x, 0.956f * y, 0.053f);
    }
    glEnd();
}

void clockHand(float length, float halfWidth, float yaw, float z) {
    glPushMatrix();
    glRotatef(yaw, 0, 0, 1);
    color({0.095f, 0.085f, 0.070f});
    glNormal3f(0, 0, 1);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0, length * 0.24f, z);
    glVertex3f(0, -0.22f, z);
    glVertex3f(halfWidth * 0.63f, -0.092f, z);
    glVertex3f(halfWidth * 0.44f, length * 0.16f, z);
    glVertex3f(halfWidth, length * 0.58f, z);
    glVertex3f(halfWidth * 0.39f, length * 0.82f, z);
    glVertex3f(0, length, z);
    glVertex3f(-halfWidth * 0.39f, length * 0.82f, z);
    glVertex3f(-halfWidth, length * 0.58f, z);
    glVertex3f(-halfWidth * 0.44f, length * 0.16f, z);
    glVertex3f(-halfWidth * 0.63f, -0.092f, z);
    glVertex3f(0, -0.22f, z);
    glEnd();
    glPopMatrix();
}

void clockFace(const Appearance& appearance) {
    glPushMatrix();
    glTranslatef(0, 0, -0.115f);
    glRotatef(90, 1, 0, 0);
    color(baseStone);
    citylab::shapes::cylinder(1.73f, 0.135f, 28);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0, 0, 0.03f);
    glRotatef(90, 1, 0, 0);
    glow(appearance, Accent::dial);
    color({0.91f, 0.86f, 0.73f});
    citylab::shapes::disk(1.59f, 32);
    glow(appearance, Accent::off);
    glPopMatrix();

    dialMarks();
    // Both hands show 10:10 on each face.
    clockHand(1.00f, 0.098f, 55, 0.073f);
    clockHand(1.36f, 0.072f, -60, 0.089f);
    glPushMatrix();
    glTranslatef(0, 0, 0.095f);
    glRotatef(90, 1, 0, 0);
    color(dialStone);
    citylab::shapes::cylinder(0.105f, 0.052f, 12);
    glPopMatrix();
}

// The octagonal roof narrows through a curved shoulder to the flagpole.
void lanternRoof() {
    glPushMatrix();
    glTranslatef(0, 31.65f, 0);
    color(darkRoof);
    citylab::shapes::cylinder(2.18f, 1.65f, 8);
    glTranslatef(0, 1.59f, 0);
    color(baseStone);
    citylab::shapes::cylinder(2.27f, 0.13f, 8);
    glTranslatef(0, 0.13f, 0);
    constexpr std::array<ProfilePoint, 6> rings{{
        {2.25f, 0.0f}, {2.21f, 0.25f}, {1.88f, 0.61f},
        {1.36f, 0.96f}, {0.72f, 1.29f}, {0.0f, 1.58f},
    }};
    color(darkRoof);
    glBegin(GL_QUADS);
    for (int face = 0; face < 8; ++face) {
        const float a = pi * (face + 0.5f) / 4;
        const float b = a + pi / 4;
        const glm::vec2 left{std::cos(a), std::sin(a)};
        const glm::vec2 right{std::cos(b), std::sin(b)};
        const glm::vec2 outward = glm::normalize(left + right);
        for (std::size_t ring = 1; ring < rings.size(); ++ring) {
            const auto low = rings[ring - 1];
            const auto high = rings[ring];
            const float rise = high.y - low.y;
            glNormal3f(outward.x * rise, low.x - high.x, outward.y * rise);
            glVertex3f(right.x * low.x, low.y, right.y * low.x);
            glVertex3f(left.x * low.x, low.y, left.y * low.x);
            glVertex3f(left.x * high.x, high.y, left.y * high.x);
            glVertex3f(right.x * high.x, high.y, right.y * high.x);
        }
    }
    glEnd();
    glPopMatrix();

    for (int side = 0; side < 4; ++side) {
        glPushMatrix();
        glRotatef(90.0f * side, 0, 1, 0);
        box(0, 32.39f, 2.03f, 0.88f, 1.04f, 0.24f, baseStone);
        box(0, 32.40f, 2.18f, 0.72f, 0.83f, 0.07f, glass);
        box(0, 32.93f, 2.09f, 1.02f, 0.12f, 0.30f, trim);
        glPopMatrix();
    }
}

void cornerUrn(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 31.25f, z);
    box(0, 0.30f, 0, 0.84f, 0.60f, 0.84f, stone);
    box(0, 0.65f, 0, 1.00f, 0.16f, 1.00f, trim);
    glTranslatef(0, 0.75f, 0);
    color(trim);
    citylab::shapes::cylinder(0.19f, 0.24f, 8);
    glTranslatef(0, 0.37f, 0);
    glScalef(0.25f, 0.35f, 0.25f);
    citylab::shapes::sphere(1, 8, 6);
    glPopMatrix();
}

void dialBrow(const Appearance& appearance) {
    glPushMatrix();
    glTranslatef(0, 0.09f, -0.02f);
    glow(appearance, Accent::clockBrow);
    color(dialStone);
    glBegin(GL_QUADS);
    archCap(1.76f, 2.22f, 0, 0.21f, 16);
    glEnd();
    glTranslatef(0, 0, -0.04f);
    color(trim);
    glBegin(GL_QUADS);
    archCap(2.23f, 2.41f, 0, 0.24f, 16);
    glEnd();
    glow(appearance, Accent::off);
    color({0.43f, 0.38f, 0.28f});
    glNormal3f(0, 0, 1);
    glBegin(GL_QUADS);
    for (int joint = 1; joint < 12; ++joint) {
        const float angle = pi * joint / 12;
        const glm::vec2 direction{std::cos(angle), std::sin(angle)};
        dialStroke(direction * 1.82f, direction * 2.19f, 0.012f, 0.263f);
    }
    glEnd();
    glPopMatrix();
}

void stoneRosette(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0.16f);
    box(0, 0, 0, 0.39f, 0.39f, 0.09f, trim);
    color(dialStone);
    glNormal3f(0, 0, 1);
    glBegin(GL_TRIANGLES);
    for (int petal = 0; petal < 8; ++petal) {
        const float angle = pi * petal / 4;
        const glm::vec2 direction{std::cos(angle), std::sin(angle)};
        const glm::vec2 edge{-direction.y, direction.x};
        const auto a = 0.024f * direction + 0.035f * edge;
        const auto b = 0.024f * direction - 0.035f * edge;
        const auto c = 0.163f * direction;
        glVertex3f(a.x, a.y, 0.05f);
        glVertex3f(b.x, b.y, 0.05f);
        glVertex3f(c.x, c.y, 0.05f);
    }
    glEnd();
    glPopMatrix();
}

void towerFace(const Appearance& appearance) {
    // All face details are local to the same facade plane.
    glTranslatef(0, 0, towerHalfWidth + 0.025f);
    for (float x : {-2.94f, 2.94f}) {
        box(x, 21.60f, 0.08f, 0.49f, 17.76f, 0.38f, windowStone);
        glow(appearance, Accent::stone);
        for (float edge : {-0.16f, 0.16f}) {
            box(x + edge, 21.60f, 0.30f, 0.087f, 17.76f, 0.11f, trim);
        }
        for (float y : {15.25f, 18.64f, 23.35f, 30.42f}) {
            box(x, y, 0.22f, 0.73f, 0.28f, 0.57f, trim);
        }
        glow(appearance, Accent::off);
    }

    glow(appearance, Accent::stone);
    for (float y : {15.4f, 18.0f, 23.4f}) {
        box(0, y, 0.14f, 6.28f, 0.17f, 0.37f, trim);
    }
    glow(appearance, Accent::off);
    for (float y : {13.6f, 16.0f}) {
        opening(-1.1f, y, 0.02f, 0, 0.83f, 0.87f);
        opening(1.1f, y, 0.02f, 0, 0.83f, 0.87f);
    }
    for (float x : {-1.89f, -0.63f, 0.63f, 1.89f}) {
        opening(x, 19.01f, 0.03f, 0, 0.79f, 1.62f);
        box(x, 18.82f, 0.23f, 1.01f, 0.14f, 0.42f, baseStone);
    }

    box(0, 18.63f, 0.30f, 5.34f, 0.19f, 0.68f, trim);
    for (int bracket = -2; bracket <= 2; ++bracket) {
        box(0.95f * bracket, 18.44f, 0.22f, 0.28f, 0.29f, 0.43f, windowStone);
    }

    box(0, 26.65f, 0.045f, 4.91f, 5.77f, 0.075f, windowStone);
    box(0, 24.36f, 0.12f, 4.92f, 0.15f, 0.21f, trim);
    for (float x : {-1.65f, 1.65f}) stoneRosette(x, 25.32f);
    for (float x : {-2.44f, 2.44f}) {
        opening(x, 25.11f, 0.13f, 0, 0.60f, 1.46f);
        glow(appearance, Accent::clockBrow);
        box(x, 24.84f, 0.23f, 0.90f, 0.16f, 0.39f, dialStone);
        box(x, 28.53f, 0.15f, 0.66f, 0.095f, 0.22f, dialStone);
        glow(appearance, Accent::off);
    }
    glTranslatef(0, clockHeight, 0.19f);
    dialBrow(appearance);
    clockFace(appearance);
}

void roofFlag() {
    constexpr float mastBase = 34.95f, mastHeight = 4.65f;
    box(0, mastBase + mastHeight / 2, 0, 0.09f, mastHeight, 0.09f, metal);

    constexpr int panels = 8;
    constexpr float width = 3.25f, stripeHeight = 0.58f, baseY = 37.53f;
    constexpr Color stripes[] = {{0.71f, 0.16f, 0.18f},
                                 {0.95f, 0.94f, 0.88f}, {0.17f, 0.51f, 0.29f}};
    glPushAttrib(GL_ENABLE_BIT);
    glDisable(GL_CULL_FACE);  // Both sides of the flag cloth are visible.
    glPushMatrix();
    glRotatef(-12.0f, 0, 1, 0);
    glBegin(GL_QUADS);
    for (int stripe = 0; stripe < 3; ++stripe) {
        color(stripes[stripe]);
        const float y = baseY + stripeHeight * stripe;
        for (int panel = 0; panel < panels; ++panel) {
            const float a = static_cast<float>(panel) / panels;
            const float b = static_cast<float>(panel + 1) / panels;
            const float az = 0.18f * std::sin(a * 2.8f * pi);
            const float bz = 0.18f * std::sin(b * 2.8f * pi);
            surface({a * width, y - 0.24f * a, az}, {b * width, y - 0.24f * b, bz},
                    {b * width, y + stripeHeight - 0.24f * b, bz},
                    {a * width, y + stripeHeight - 0.24f * a, az});
        }
    }
    glEnd();
    glPopMatrix();
    glPopAttrib();
}

void tower(const Appearance& appearance) {
    glPushMatrix();
    glTranslatef(0, 0, towerDepth);
    box(0, 15.26f, 0, 6.8f, 30.52f, 6.8f, stone);
    box(0, 18.55f, 0, 7.0f, 0.24f, 7.0f, baseStone);
    glow(appearance, Accent::stone);
    box(0, 23.57f, 0, 7.16f, 0.22f, 7.16f, trim);
    box(0, 30.43f, 0, 7.25f, 0.22f, 7.25f, baseStone);
    box(0, 30.71f, 0, 7.55f, 0.28f, 7.55f, trim);
    glow(appearance, Accent::off);
    box(0, 31.03f, 0, 7.35f, 0.36f, 7.35f, darkRoof);
    lanternRoof();

    for (float x : {-3.08f, 3.08f}) {
        for (float z : {-3.08f, 3.08f}) cornerUrn(x, z);
    }
    for (int side = 0; side < 4; ++side) {
        glPushMatrix();
        glRotatef(90.0f * side, 0, 1, 0);
        for (int post = -2; post <= 2; ++post) {
            box(post * 0.90f, 31.57f, 3.27f, 0.22f, 0.70f, 0.22f, baseStone);
        }
        box(0, 31.98f, 3.27f, 4.85f, 0.18f, 0.32f, trim);
        towerFace(appearance);
        glPopMatrix();
    }

    roofFlag();
    glPopMatrix();
}

}  // namespace

void drawPalace(const Appearance& appearance) {
    glPushAttrib(GL_ENABLE_BIT | GL_POLYGON_BIT);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glPushMatrix();
    glTranslatef(0, 0, palaceZ);
    wing(-1, appearance);
    wing(1, appearance);
    box(0, 7.1f, 0, 12, 14.2f, 20.2f, stone);
    box(0, 0.55f, 0, 12.35f, 1.1f, 20.43f, baseStone);
    glow(appearance, Accent::stone);
    box(0, 14.19f, 0, 12.44f, 0.32f, 20.55f, trim);
    box(0, 13.08f, facadeZ, 12.16f, 0.22f, 0.54f, trim);
    glow(appearance, Accent::off);
    for (float side : {-1.0f, 1.0f}) {
        box(side * 4.92f, 6.55f, facadeZ, 0.76f, 13.1f, 0.64f, trim);
        opening(side * 3.34f, 1.18f, facadeZ + 0.03f, 0, 1.03f, 1.12f);
        opening(side * 3.05f, 7.8f, facadeZ + 0.03f, 0, 1.07f, 1.45f);
        opening(side * 1.40f, 7.8f, facadeZ + 0.03f, 0, 1.07f, 1.45f);
        opening(side * 2.8f, 7.8f, -facadeZ - 0.03f, 180, 1.14f, 1.2f);
    }
    for (int step = 0; step < 4; ++step) {
        const float y = 0.15f * (step + 1);
        box(0, y / 2, 11.03f - 0.20f * step, 6.55f - 0.23f * step, y,
            1.9f - 0.40f * step, step % 2 == 0 ? baseStone : stone);
    }
    opening(0, 0.63f, facadeZ + 0.03f, 0, 2.65f, 2.65f, 16, true);
    glow(appearance, Accent::stone);
    box(0, 6.93f, facadeZ, 8.0f, 0.22f, 0.82f, trim);
    glow(appearance, Accent::off);
    tower(appearance);
    glPopMatrix();
    glPopAttrib();
}

void drawStoneOpening(float x, float y, float z, float yaw,
                      float width, float height, bool doorway) {
    opening(x, y, z, yaw, width, height, doorway ? 12 : 6, doorway);
}

void enableNightLights() {
    struct Light {
        GLenum slot;
        glm::vec4 position;
        glm::vec3 target;
        float intensity;
        float cutoff;
    };

    // The pair of front floods covers the wings as well as the tower.
    // The rear flood covers the garden facade, and a soft overhead fill lifts the square.
    constexpr float z = palaceZ + towerDepth;
    const Light lights[] = {
        {GL_LIGHT1, {23, 12, z + 24, 1}, {13, 12, z}, 0.96f, 74},
        {GL_LIGHT2, {-23, 12, z + 24, 1}, {-13, 12, z}, 0.96f, 74},
        {GL_LIGHT3, {0, 16, z - 24, 1}, {0, 14, z}, 1.05f, 78},
        {GL_LIGHT4, {0, 1, 0.48f, 0}, {0, 0, 0}, 0.31f, 180},
    };
    constexpr GLfloat dark[] = {0, 0, 0, 1};
    for (const Light& light : lights) {
        const auto aim = glm::normalize(light.target - glm::vec3(light.position));
        const auto beam = warmWhite(light.intensity);
        const GLfloat position[] = {light.position.x, light.position.y, light.position.z, light.position.w};
        const GLfloat direction[] = {aim.x, aim.y, aim.z};
        const GLfloat diffuse[] = {beam.red, beam.green, beam.blue, 1};
        glLightfv(light.slot, GL_POSITION, position);
        glLightfv(light.slot, GL_SPOT_DIRECTION, direction);
        glLightfv(light.slot, GL_DIFFUSE, diffuse);
        glLightfv(light.slot, GL_AMBIENT, dark);
        glLightfv(light.slot, GL_SPECULAR, dark);
        glLightf(light.slot, GL_SPOT_CUTOFF, light.cutoff);
        glLightf(light.slot, GL_SPOT_EXPONENT, 1.4f);
        glLightf(light.slot, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(light.slot, GL_LINEAR_ATTENUATION, 0.007f);
        glLightf(light.slot, GL_QUADRATIC_ATTENUATION, 0.00055f);
        glEnable(light.slot);
    }
}

void addPalaceColliders(citylab::Context& ctx) {
    constexpr int divisions = 4;

    constexpr float colliderHeight = 13.45f;
    for (std::size_t i = 1; i < wingStations.size(); ++i) {
        const auto a = wingStations[i - 1];
        const auto b = wingStations[i];
        for (int part = 0; part < divisions; ++part) {
            const float t0 = static_cast<float>(part) / divisions;
            const float t1 = static_cast<float>(part + 1) / divisions;
            const float center = (t0 + t1) / 2;
            const float minX = a.x + (b.x - a.x) * t0;
            const float maxX = a.x + (b.x - a.x) * t1;
            const float back = palaceZ + a.back + (b.back - a.back) * center;
            const float front = palaceZ + a.front + (b.front - a.front) * center;
            ctx.addCollider({minX, 0, back}, {maxX, colliderHeight, front});
ctx.addCollider({-maxX, 0, back}, {-minX, colliderHeight, front});
        }
    }
    ctx.addCollider({-6, 0, palaceZ - facadeZ}, {6, 34.90f, palaceZ + facadeZ});
}

}  // namespace team21
