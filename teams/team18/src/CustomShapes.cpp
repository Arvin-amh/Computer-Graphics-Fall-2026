#include "CustomShapes.h"

#include <cmath>

#include <citylab/CityLab.h>

namespace team18 {
namespace {

constexpr float kTwoPi = 6.28318530717958647692f;

void emitNormalized(float nx, float ny, float nz) {
    const float len = std::sqrt(nx * nx + ny * ny + nz * nz);
    if (len > 1e-6f) {
        glNormal3f(nx / len, ny / len, nz / len);
    }
}

void emitQuad(const float p0[3], const float p1[3], const float p2[3], const float p3[3]) {
    glVertex3fv(p0);
    glVertex3fv(p1);
    glVertex3fv(p2);
    glVertex3fv(p3);
}

}  // namespace

void drawWaveCanopySegment(float width, float depth, float thickness, int numWaves) {
    const int segments = (numWaves < 1 ? 1 : numWaves) * 2;
    const float halfW = width * 0.5f;
    const float halfD = depth * 0.5f;
    const float halfT = thickness * 0.5f;
    const float amplitude = thickness * 0.95f;

    auto waveY = [segments, numWaves, amplitude](int idx) -> float {
        const float t = static_cast<float>(idx) / static_cast<float>(segments);
        return amplitude * std::sin(kTwoPi * static_cast<float>(numWaves) * t);
    };

    // Required baseline normal before glBegin for custom shapes.
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);

    for (int i = 0; i < segments; ++i) {
        const float t0 = static_cast<float>(i) / static_cast<float>(segments);
        const float t1 = static_cast<float>(i + 1) / static_cast<float>(segments);
        const float x0 = -halfW + width * t0;
        const float x1 = -halfW + width * t1;
        const float yc0 = waveY(i);
        const float yc1 = waveY(i + 1);
        const float yt0 = yc0 + halfT;
        const float yt1 = yc1 + halfT;
        const float yb0 = yc0 - halfT;
        const float yb1 = yc1 - halfT;
        const float dx = x1 - x0;
        const float dy = yt1 - yt0;

        // Top surface (CCW from +y)
        emitNormalized(-dy, dx, 0.0f);
        const float top0[3] = {x0, yt0, halfD};
        const float top1[3] = {x1, yt1, halfD};
        const float top2[3] = {x1, yt1, -halfD};
        const float top3[3] = {x0, yt0, -halfD};
        emitQuad(top0, top1, top2, top3);

        // Bottom surface (CCW from -y)
        emitNormalized(dy, -dx, 0.0f);
        const float bot0[3] = {x0, yb0, -halfD};
        const float bot1[3] = {x1, yb1, -halfD};
        const float bot2[3] = {x1, yb1, halfD};
        const float bot3[3] = {x0, yb0, halfD};
        emitQuad(bot0, bot1, bot2, bot3);

        // Front rim at +z (CCW from +z)
        glNormal3f(0.0f, 0.0f, 1.0f);
        const float f0[3] = {x0, yb0, halfD};
        const float f1[3] = {x1, yb1, halfD};
        const float f2[3] = {x1, yt1, halfD};
        const float f3[3] = {x0, yt0, halfD};
        emitQuad(f0, f1, f2, f3);

        // Back rim at -z (CCW from -z)
        glNormal3f(0.0f, 0.0f, -1.0f);
        const float b0[3] = {x1, yb1, -halfD};
        const float b1[3] = {x0, yb0, -halfD};
        const float b2[3] = {x0, yt0, -halfD};
        const float b3[3] = {x1, yt1, -halfD};
        emitQuad(b0, b1, b2, b3);
    }

    // Left end cap at x = -halfW (CCW from -x)
    const float yStart = waveY(0);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    const float l0[3] = {-halfW, yStart - halfT, -halfD};
    const float l1[3] = {-halfW, yStart - halfT, halfD};
    const float l2[3] = {-halfW, yStart + halfT, halfD};
    const float l3[3] = {-halfW, yStart + halfT, -halfD};
    emitQuad(l0, l1, l2, l3);

    // Right end cap at x = +halfW (CCW from +x)
    const float yEnd = waveY(segments);
    glNormal3f(1.0f, 0.0f, 0.0f);
    const float r0[3] = {halfW, yEnd - halfT, halfD};
    const float r1[3] = {halfW, yEnd - halfT, -halfD};
    const float r2[3] = {halfW, yEnd + halfT, -halfD};
    const float r3[3] = {halfW, yEnd + halfT, halfD};
    emitQuad(r0, r1, r2, r3);

    glEnd();
}

void drawAccessRamp(float width, float height, float depth) {
    const float xL = -width * 0.5f;
    const float xR = width * 0.5f;
    const float zFront = depth * 0.5f;
    const float zBack = -depth * 0.5f;
    const float zLand = zBack + depth * 0.2f;
    const float slopeRun = zFront - zLand;

    // Required baseline normal before glBegin for custom shapes.
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);

    // 1. Bottom face (y = 0, CCW from -y)
    glNormal3f(0.0f, -1.0f, 0.0f);
    const float bot0[3] = {xL, 0.0f, zBack};
    const float bot1[3] = {xR, 0.0f, zBack};
    const float bot2[3] = {xR, 0.0f, zFront};
    const float bot3[3] = {xL, 0.0f, zFront};
    emitQuad(bot0, bot1, bot2, bot3);

    // 2. Back vertical face (z = zBack, CCW from -z)
    glNormal3f(0.0f, 0.0f, -1.0f);
    const float back0[3] = {xR, 0.0f, zBack};
    const float back1[3] = {xL, 0.0f, zBack};
    const float back2[3] = {xL, height, zBack};
    const float back3[3] = {xR, height, zBack};
    emitQuad(back0, back1, back2, back3);

    // 3. Top flat landing (y = height, CCW from +y)
    glNormal3f(0.0f, 1.0f, 0.0f);
    const float top0[3] = {xL, height, zLand};
    const float top1[3] = {xR, height, zLand};
    const float top2[3] = {xR, height, zBack};
    const float top3[3] = {xL, height, zBack};
    emitQuad(top0, top1, top2, top3);

    // 4. Sloped surface (CCW from outward slope normal)
    emitNormalized(0.0f, slopeRun, height);
    const float slp0[3] = {xL, 0.0f, zFront};
    const float slp1[3] = {xR, 0.0f, zFront};
    const float slp2[3] = {xR, height, zLand};
    const float slp3[3] = {xL, height, zLand};
    emitQuad(slp0, slp1, slp2, slp3);

    // 5. Left side trapezoidal face (CCW from -x)
    glNormal3f(-1.0f, 0.0f, 0.0f);
    const float left0[3] = {xL, 0.0f, zBack};
    const float left1[3] = {xL, 0.0f, zFront};
    const float left2[3] = {xL, height, zLand};
    const float left3[3] = {xL, height, zBack};
    emitQuad(left0, left1, left2, left3);

    // 6. Right side trapezoidal face (CCW from +x)
    glNormal3f(1.0f, 0.0f, 0.0f);
    const float right0[3] = {xR, 0.0f, zFront};
    const float right1[3] = {xR, 0.0f, zBack};
    const float right2[3] = {xR, height, zBack};
    const float right3[3] = {xR, height, zLand};
    emitQuad(right0, right1, right2, right3);

    glEnd();
}

void drawRoadArrow(float shaftWidth, float shaftLength, float headWidth, float headLength) {
    const float hs = shaftWidth * 0.5f;
    const float hh = headWidth * 0.5f;
    const float totalLen = shaftLength + headLength;
    const float zTail = totalLen * 0.5f;
    const float zNeck = zTail - shaftLength;
    const float zTip = -totalLen * 0.5f;

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(-hs, 0.0f, zTail);
    glVertex3f(hs, 0.0f, zTail);
    glVertex3f(hs, 0.0f, zNeck);
    glVertex3f(-hs, 0.0f, zNeck);
    glEnd();

    glBegin(GL_TRIANGLES);
    glVertex3f(-hh, 0.0f, zNeck);
    glVertex3f(hh, 0.0f, zNeck);
    glVertex3f(0.0f, 0.0f, zTip);
    glEnd();
}

struct ProfilePoint {
    float r;
    float y;
};

void applyRy(float angleRad, float r, float y, float out[3]) {
    const float c = std::cos(angleRad);
    const float s = std::sin(angleRad);
    // Explicit 3x3 Ry(theta) rotation matrix applied to (r, y, 0)^T
    const float ry[3][3] = {
        { c,   0.0f, s },
        { 0.0f, 1.0f, 0.0f },
        {-s,   0.0f, c },
    };
    out[0] = ry[0][0] * r + ry[0][1] * y;
    out[1] = ry[1][0] * r + ry[1][1] * y;
    out[2] = ry[2][0] * r + ry[2][1] * y;
}

void drawLatheWaterTank(float scale) {
    // Closed 2D profile (r, y) from bottom center to top center
    constexpr ProfilePoint kProfile[] = {
        {0.00f, 0.00f}, {0.62f, 0.00f}, {0.54f, 0.25f},
        {0.72f, 0.40f}, {0.74f, 1.45f}, {0.62f, 1.75f},
        {0.38f, 1.92f}, {0.20f, 2.02f}, {0.22f, 2.15f}, {0.00f, 2.18f},
    };
    constexpr int kCount = static_cast<int>(sizeof(kProfile) / sizeof(kProfile[0]));
    constexpr int kSlices = 20;  // 680 vertices total

    glPushMatrix();
    glScalef(scale, scale, scale);
    glNormal3f(0.0f, 1.0f, 0.0f);  // baseline normal before glBegin

    // Bottom cap (dark steel, CCW from -y)
    glColor3f(0.22f, 0.25f, 0.29f);
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f, -1.0f, 0.0f);
    for (int j = 0; j < kSlices; ++j) {
        const float a0 = kTwoPi * static_cast<float>(j) / static_cast<float>(kSlices);
        const float a1 = kTwoPi * static_cast<float>(j + 1) / static_cast<float>(kSlices);
        float p1[3], p2[3];
        applyRy(a1, kProfile[1].r, kProfile[1].y, p1);
        applyRy(a0, kProfile[1].r, kProfile[1].y, p2);
        glVertex3f(0.0f, kProfile[0].y, 0.0f);
        glVertex3fv(p1);
        glVertex3fv(p2);
    }
    glEnd();

    // Side rings (colored by section, CCW outward)
    for (int i = 1; i < kCount - 2; ++i) {
        const float dr = kProfile[i + 1].r - kProfile[i].r;
        const float dy = kProfile[i + 1].y - kProfile[i].y;
        const float len = std::sqrt(dr * dr + dy * dy);
        if (len < 1e-6f) continue;
        const float nr = dy / len;
        const float ny = -dr / len;

        if (i == 1 || i == 7) {
            glColor3f(0.22f, 0.25f, 0.29f);  // Dark steel base skirt & top collar
        } else if (i == 2 || i == 6) {
            glColor3f(0.92f, 0.48f, 0.14f);  // Transit orange accent bands
        } else {
            glColor3f(0.14f, 0.45f, 0.72f);  // Transit blue tank body & dome
        }

        glBegin(GL_QUADS);
        for (int j = 0; j < kSlices; ++j) {
            const float a0 = kTwoPi * static_cast<float>(j) / static_cast<float>(kSlices);
            const float a1 = kTwoPi * static_cast<float>(j + 1) / static_cast<float>(kSlices);
            float p00[3], p01[3], p11[3], p10[3], n0[3], n1[3];
            applyRy(a0, kProfile[i].r, kProfile[i].y, p00);
            applyRy(a1, kProfile[i].r, kProfile[i].y, p01);
            applyRy(a1, kProfile[i + 1].r, kProfile[i + 1].y, p11);
            applyRy(a0, kProfile[i + 1].r, kProfile[i + 1].y, p10);
            applyRy(a0, nr, ny, n0);
            applyRy(a1, nr, ny, n1);

            glNormal3f(n0[0], n0[1], n0[2]); glVertex3fv(p00);
            glNormal3f(n1[0], n1[1], n1[2]); glVertex3fv(p01);
            glNormal3f(n1[0], n1[1], n1[2]); glVertex3fv(p11);
            glNormal3f(n0[0], n0[1], n0[2]); glVertex3fv(p10);
        }
        glEnd();
    }

    // Top hatch cap (dark steel, CCW from +y)
    glColor3f(0.22f, 0.25f, 0.29f);
    glBegin(GL_TRIANGLES);
    const int prev = kCount - 2;
    const int top = kCount - 1;
    const float drTop = kProfile[top].r - kProfile[prev].r;
    const float dyTop = kProfile[top].y - kProfile[prev].y;
    const float lenTop = std::sqrt(drTop * drTop + dyTop * dyTop);
    const float nrTop = dyTop / lenTop;
    const float nyTop = -drTop / lenTop;
    for (int j = 0; j < kSlices; ++j) {
        const float a0 = kTwoPi * static_cast<float>(j) / static_cast<float>(kSlices);
        const float a1 = kTwoPi * static_cast<float>(j + 1) / static_cast<float>(kSlices);
        float pA[3], pB[3], nA[3], nB[3];
        applyRy(a0, kProfile[prev].r, kProfile[prev].y, pA);
        applyRy(a1, kProfile[prev].r, kProfile[prev].y, pB);
        applyRy(a0, nrTop, nyTop, nA);
        applyRy(a1, nrTop, nyTop, nB);
        glNormal3f(0.0f, 1.0f, 0.0f); glVertex3f(0.0f, kProfile[top].y, 0.0f);
        glNormal3f(nA[0], nA[1], nA[2]); glVertex3fv(pA);
        glNormal3f(nB[0], nB[1], nB[2]); glVertex3fv(pB);
    }
    glEnd();

    glPopMatrix();
}

}  // namespace team18
