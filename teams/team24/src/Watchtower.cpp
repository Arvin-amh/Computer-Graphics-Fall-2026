#include "Watchtower.h"

#include <cmath>

#include <citylab/CityLab.h>

namespace team24 {
namespace {

using namespace citylab;

// Draws a compact 3-sided structural strut beam between a and b (18 feedback verts vs 24).
void drawStrutBetween(const glm::vec3& a, const glm::vec3& b, float thickness) {
    const glm::vec3 delta = b - a;
    const float len = glm::length(delta);
    if (len < 0.01f) return;

    const glm::vec3 mid = 0.5f * (a + b);
    const float horiz = std::sqrt(delta.x * delta.x + delta.z * delta.z);
    const float yawDeg = std::atan2(delta.x, delta.z) * (180.0f / kPi);
    const float pitchFromYDeg = std::atan2(horiz, delta.y) * (180.0f / kPi);
    const float ht = thickness * 0.5f;
    const float hl = len * 0.5f;

    glPushMatrix();
    glTranslatef(mid.x, mid.y, mid.z);
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);
    glRotatef(pitchFromYDeg, 1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-ht, -hl, ht); glVertex3f(ht, -hl, ht); glVertex3f(ht, hl, ht); glVertex3f(-ht, hl, ht);
    glNormal3f(0.86f, 0.0f, -0.5f);
    glVertex3f(ht, -hl, ht); glVertex3f(0.0f, -hl, -ht); glVertex3f(0.0f, hl, -ht); glVertex3f(ht, hl, ht);
    glNormal3f(-0.86f, 0.0f, -0.5f);
    glVertex3f(0.0f, -hl, -ht); glVertex3f(-ht, -hl, ht); glVertex3f(-ht, hl, ht); glVertex3f(0.0f, hl, -ht);
    glEnd();
    glPopMatrix();
}

// Draws the concrete base plinth and access threshold step.
void drawTowerFoundation() {
    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(0.0f, 0.25f, 0.0f);
    glScalef(4.20f, 0.50f, 4.20f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.85f, 0.0f);
    glScalef(3.50f, 0.70f, 3.50f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Concrete access pad on the inward (+z) side.
    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(0.0f, 0.12f, 2.25f);
    glScalef(1.30f, 0.24f, 0.60f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Draws the tapered 4-leg steel truss frame, X-bracing, ring girders, and central ladder.
void drawTowerSupportTruss() {
    constexpr float kYBase = 1.20f;
    constexpr float kYTop = 8.20f;
    constexpr float kSpanBase = 1.40f;
    constexpr float kSpanTop = 1.10f;

    // 4 inclined corner legs connecting base corners to deck support corners.
    glColor3fv(palette::kSteelDark);
    for (const float sx : {-1.0f, 1.0f}) {
        for (const float sz : {-1.0f, 1.0f}) {
            drawStrutBetween({sx * kSpanBase, kYBase, sz * kSpanBase}, {sx * kSpanTop, kYTop, sz * kSpanTop}, 0.24f);
        }
    }

    // Horizontal ring girders and diagonal X-bracing across 2 structural bays.
    constexpr float kLevels[3] = {kYBase, 4.70f, kYTop};
    auto spanAt = [&](float y) {
        const float t = (y - kYBase) / (kYTop - kYBase);
        return kSpanBase * (1.0f - t) + kSpanTop * t;
    };

    for (int level = 1; level < 3; ++level) {
        const float y = kLevels[level];
        const float s = spanAt(y);
        for (int side = 0; side < 4; ++side) {
            glPushMatrix();
            glRotatef(static_cast<float>(side) * 90.0f, 0.0f, 1.0f, 0.0f);
            glTranslatef(0.0f, y - 0.08f, s);
            glScalef(2.0f * s, 0.16f, 0.16f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
    }

    // Diagonal cross-bracing on each of the 4 faces across both vertical bays.
    for (int bay = 0; bay < 2; ++bay) {
        const float y0 = kLevels[bay];
        const float y1 = kLevels[bay + 1];
        const float s0 = spanAt(y0);
        const float s1 = spanAt(y1);
        for (int side = 0; side < 4; ++side) {
            glPushMatrix();
            glRotatef(static_cast<float>(side) * 90.0f, 0.0f, 1.0f, 0.0f);
            drawStrutBetween({-s0, y0, s0}, {s1, y1, s1}, 0.09f);
            drawStrutBetween({s0, y0, s0}, {-s1, y1, s1}, 0.09f);
            glPopMatrix();
        }
    }

    // Central steel access ladder rising from the plinth to the observation deck.
    glColor3fv(palette::kIronPicket);
    for (const float railX : {-0.24f, 0.24f}) {
        drawStrutBetween({railX, kYBase, 0.35f}, {railX, kYTop, 0.35f}, 0.055f);
    }
    for (float ry = kYBase + 0.55f; ry < kYTop - 0.1f; ry += 0.65f) {
        drawStrutBetween({-0.24f, ry, 0.35f}, {0.24f, ry, 0.35f}, 0.04f);
    }
}

// Draws the cantilevered observation deck slab, under-deck corbels, safety railing, and guard cabin.
void drawObservationDeckAndCabin() {
    constexpr float kDeckY = 8.20f;
    constexpr float kDeckThick = 0.35f;
    constexpr float kDeckSpan = 4.40f;
    constexpr float kFloorTop = kDeckY + kDeckThick;  // 8.55 m

    // 4 diagonal steel corbel brackets supporting the cantilevered platform corners.
    glColor3fv(palette::kSteelDark);
    for (const float sx : {-1.0f, 1.0f}) {
        for (const float sz : {-1.0f, 1.0f}) {
            drawStrutBetween({sx * 1.15f, 7.45f, sz * 1.15f}, {sx * 1.95f, kDeckY, sz * 1.95f}, 0.13f);
        }
    }

    // Platform slab.
    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(0.0f, kDeckY + kDeckThick * 0.5f, 0.0f);
    glScalef(kDeckSpan, kDeckThick, kDeckSpan);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Catwalk perimeter safety railing (corner posts + mid & top horizontal rails).
    glColor3fv(palette::kSteelDark);
    constexpr float kRailSpan = 2.08f;
    constexpr float kRailH = 1.10f;
    const float postCoords[4][2] = {
        {-kRailSpan, -kRailSpan}, {kRailSpan, -kRailSpan},
        {kRailSpan, kRailSpan},   {-kRailSpan, kRailSpan},
    };
    for (const auto& p : postCoords) {
        drawStrutBetween({p[0], kFloorTop, p[1]}, {p[0], kFloorTop + kRailH, p[1]}, 0.06f);
    }
    for (const float railY : {kFloorTop + 0.55f, kFloorTop + kRailH}) {
        for (int side = 0; side < 4; ++side) {
            glPushMatrix();
            glRotatef(static_cast<float>(side) * 90.0f, 0.0f, 1.0f, 0.0f);
            drawStrutBetween({-kRailSpan * 1.02f, railY, kRailSpan}, {kRailSpan * 1.02f, railY, kRailSpan}, 0.055f);
            glPopMatrix();
        }
    }

    // Enclosed Guard Cabin (2.8 x 2.65 x 2.8 m).
    constexpr float kCabinW = 2.80f;
    constexpr float kLowerH = 1.05f;
    constexpr float kWinH = 1.28f;
    constexpr float kHeaderH = 0.32f;

    // Armored concrete waist walls.
    glColor3fv(palette::kTowerCabinWall);
    glPushMatrix();
    glTranslatef(0.0f, kFloorTop + kLowerH * 0.5f, 0.0f);
    glScalef(kCabinW, kLowerH, kCabinW);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Recessed panoramic dark glass band.
    const float winCenterY = kFloorTop + kLowerH + kWinH * 0.5f;
    glColor3fv(palette::kTowerGlass);
    glPushMatrix();
    glTranslatef(0.0f, winCenterY, 0.0f);
    glScalef(kCabinW - 0.18f, kWinH, kCabinW - 0.18f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 4 corner steel window mullions + 4 center window mullions.
    glColor3fv(palette::kSteelDark);
    for (const float sx : {-1.0f, 1.0f}) {
        for (const float sz : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(sx * (kCabinW * 0.5f - 0.11f), winCenterY, sz * (kCabinW * 0.5f - 0.11f));
            glScalef(0.22f, kWinH, 0.22f);
            shapes::box(1.0f, 1.0f, 1.0f);
            glPopMatrix();
        }
    }
    for (int side = 0; side < 4; ++side) {
        glPushMatrix();
        glRotatef(static_cast<float>(side) * 90.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, winCenterY, kCabinW * 0.5f - 0.06f);
        glScalef(0.10f, kWinH, 0.10f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Cabin door frame on the inward (+z) catwalk side.
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, kFloorTop + 1.02f, kCabinW * 0.5f + 0.02f);
    glScalef(0.84f, 2.04f, 0.06f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Upper roof header band.
    glColor3fv(palette::kTowerCabinWall);
    glPushMatrix();
    glTranslatef(0.0f, kFloorTop + kLowerH + kWinH + kHeaderH * 0.5f, 0.0f);
    glScalef(kCabinW + 0.12f, kHeaderH, kCabinW + 0.12f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

}  // namespace

void drawOctagonalTowerRoof(float eaveRadius, float fasciaHeight, float roofHeight, float cupolaRadius,
                            float cupolaHeight, float capHeight) {
    constexpr int kSides = 8;
    const float angleStep = 2.0f * kPi / static_cast<float>(kSides);
    const float angleOffset = kPi / 8.0f;  // align flat sides with cardinal axes

    auto ringX = [&](int i, float r) {
        return r * std::cos(angleOffset + static_cast<float>(i % kSides) * angleStep);
    };
    auto ringZ = [&](int i, float r) {
        return -r * std::sin(angleOffset + static_cast<float>(i % kSides) * angleStep);
    };

    const float yFasciaTop = fasciaHeight;
    const float ySlopeTop = yFasciaTop + roofHeight;
    const float yCupolaTop = ySlopeTop + cupolaHeight;
    const float yApex = yCupolaTop + capHeight;
    const float capEaveR = cupolaRadius + 0.12f;

    glColor3fv(palette::kTowerRoof);
    glNormal3f(0.0f, 1.0f, 0.0f);

    // 1. Closed underside soffit (8 triangles, CCW viewed from below) + top pyramid cap (8 triangles).
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < kSides; ++i) {
        // Bottom soffit at y = 0 facing -y
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(ringX(i + 1, eaveRadius), 0.0f, ringZ(i + 1, eaveRadius));
        glVertex3f(ringX(i, eaveRadius), 0.0f, ringZ(i, eaveRadius));

        // Top pyramidal cupola cap facing outward/upward
        glVertex3f(ringX(i, capEaveR), yCupolaTop, ringZ(i, capEaveR));
        glVertex3f(ringX(i + 1, capEaveR), yCupolaTop, ringZ(i + 1, capEaveR));
        glVertex3f(0.0f, yApex, 0.0f);
    }
    glEnd();

    // 2. Fascia rim (8 quads), main sloped roof (8 quads), cupola walls (8 quads), cupola soffit (8 quads) = 32 quads.
    glBegin(GL_QUADS);
    for (int i = 0; i < kSides; ++i) {
        const float ex0 = ringX(i, eaveRadius), ez0 = ringZ(i, eaveRadius);
        const float ex1 = ringX(i + 1, eaveRadius), ez1 = ringZ(i + 1, eaveRadius);
        const float cx0 = ringX(i, cupolaRadius), cz0 = ringZ(i, cupolaRadius);
        const float cx1 = ringX(i + 1, cupolaRadius), cz1 = ringZ(i + 1, cupolaRadius);
        const float ox0 = ringX(i, capEaveR), oz0 = ringZ(i, capEaveR);
        const float ox1 = ringX(i + 1, capEaveR), oz1 = ringZ(i + 1, capEaveR);

        // Vertical eave fascia
        glVertex3f(ex0, 0.0f, ez0);
        glVertex3f(ex1, 0.0f, ez1);
        glVertex3f(ex1, yFasciaTop, ez1);
        glVertex3f(ex0, yFasciaTop, ez0);

        // Sloped 8-sided roof panels
        glVertex3f(ex0, yFasciaTop, ez0);
        glVertex3f(ex1, yFasciaTop, ez1);
        glVertex3f(cx1, ySlopeTop, cz1);
        glVertex3f(cx0, ySlopeTop, cz0);

        // Raised octagonal ventilation cupola wall
        glVertex3f(cx0, ySlopeTop, cz0);
        glVertex3f(cx1, ySlopeTop, cz1);
        glVertex3f(cx1, yCupolaTop, cz1);
        glVertex3f(cx0, yCupolaTop, cz0);

        // Cupola overhang underside sealing the cap overhang
        glVertex3f(cx0, yCupolaTop, cz0);
        glVertex3f(ox0, yCupolaTop, oz0);
        glVertex3f(ox1, yCupolaTop, oz1);
        glVertex3f(cx1, yCupolaTop, cz1);
    }
    glEnd();
}

void drawSearchlight(float pitchDeg, float yawDeg) {
    glPushMatrix();
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);

    // Swivel post mounting onto the railing.
    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(0.0f, 0.12f, 0.0f);
    glScalef(0.08f, 0.24f, 0.08f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Tilted lamp drum (rotation around local x axis aims light downward into the yard).
    glPushMatrix();
    glTranslatef(0.0f, 0.28f, 0.0f);
    glRotatef(pitchDeg, 1.0f, 0.0f, 0.0f);

    // Cylindrical lamp housing along local z.
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.22f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    shapes::cylinder(0.20f, 0.44f, 8, true);
    glPopMatrix();

    // Bright front lens face.
    glColor3fv(palette::kSearchlightLens);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.23f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    shapes::disk(0.17f, 8);
    glPopMatrix();

    glPopMatrix();
    glPopMatrix();
}

void drawWatchtower(const WatchtowerSpec& spec) {
    glPushMatrix();
    glTranslatef(spec.x, 0.0f, spec.z);
    glRotatef(spec.yawDeg, 0.0f, 1.0f, 0.0f);

    drawTowerFoundation();
    drawTowerSupportTruss();
    drawObservationDeckAndCabin();

    // Hand-made closed 48-face octagonal flared roof sitting at y = 11.20 m.
    glPushMatrix();
    glTranslatef(0.0f, 11.20f, 0.0f);
    drawOctagonalTowerRoof(2.60f, 0.20f, 1.15f, 0.65f, 0.26f, 0.44f);
    glPopMatrix();

    // Roof antenna mast and red aviation beacon (top at ~14.4 m).
    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 13.25f, 0.0f);
    shapes::cylinder(0.035f, 1.10f, 6, true);
    glPopMatrix();

    glColor3fv(palette::kBeaconRed);
    glPushMatrix();
    glTranslatef(0.0f, 14.38f, 0.0f);
    shapes::box(0.20f, 0.20f, 0.20f);
    glPopMatrix();

    // Two swiveled searchlights mounted on the inward (+z) catwalk corners.
    for (const float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * 2.02f, 9.65f, 2.02f);
        drawSearchlight(28.0f, -side * 18.0f);
        glPopMatrix();
    }

    glPopMatrix();
}

}  // namespace team24
