#include "BuildingShared.h"

#include <algorithm>
#include <cmath>

#include <citylab/CityLab.h>

#include "PrisonTypes.h"

namespace team24 {
namespace {

using namespace citylab;

void drawWallBlock(float x0, float x1, float y0, float y1, float thickness) {
    const float w = x1 - x0;
    const float h = y1 - y0;
    if (w < 0.01f || h < 0.01f) return;
    glPushMatrix();
    glTranslatef(0.5f * (x0 + x1), 0.5f * (y0 + y1), 0.0f);
    glScalef(w, h, thickness);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

}  // namespace

void drawWallWithOpenings(float width, float y0, float y1, float thickness, const std::vector<WallOpening>& openings,
                          const float wallColor[3]) {
    glColor3fv(wallColor);
    const float xStart = -width * 0.5f;
    const float xEnd = width * 0.5f;
    float cursor = xStart;

    for (const WallOpening& op : openings) {
        const float ox0 = std::clamp(op.xMin, xStart, xEnd);
        const float ox1 = std::clamp(op.xMax, ox0, xEnd);
        const float oy0 = std::clamp(op.yMin, y0, y1);
        const float oy1 = std::clamp(op.yMax, oy0, y1);

        if (ox0 > cursor + 0.01f) {
            drawWallBlock(cursor, ox0, y0, y1, thickness);
        }
        if (oy0 > y0 + 0.01f) {
            drawWallBlock(ox0, ox1, y0, oy0, thickness);
        }
        if (oy1 < y1 - 0.01f) {
            drawWallBlock(ox0, ox1, oy1, y1, thickness);
        }
        cursor = ox1;
    }

    if (cursor < xEnd - 0.01f) {
        drawWallBlock(cursor, xEnd, y0, y1, thickness);
    }
}

void drawBarredWindowFrame(float width, float height, int verticalBars, bool horizontalBar) {
    constexpr float kFrameThick = 0.075f;
    constexpr float kBarHalf = 0.018f;
    const float hw = width * 0.5f;
    const float hh = height * 0.5f;
    const float innerW = width - 2.0f * kFrameThick;
    const float innerH = height - 2.0f * kFrameThick;

    // 1. Concrete sill projecting slightly outward (omitting hidden bottom face: 30 vs 36 verts).
    glColor3fv(palette::kConcreteDark);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    const float sw = hw + 0.07f;
    const float sy0 = -hh - 0.08f, sy1 = -hh;
    const float sz0 = -0.16f, sz1 = 0.22f;
    glVertex3f(-sw, sy1, sz1); glVertex3f(sw, sy1, sz1); glVertex3f(sw, sy1, sz0); glVertex3f(-sw, sy1, sz0);
    glVertex3f(-sw, sy0, sz1); glVertex3f(sw, sy0, sz1); glVertex3f(sw, sy1, sz1); glVertex3f(-sw, sy1, sz1);
    glVertex3f(sw, sy0, sz1); glVertex3f(sw, sy0, sz0); glVertex3f(sw, sy1, sz0); glVertex3f(sw, sy1, sz1);
    glVertex3f(-sw, sy0, sz0); glVertex3f(-sw, sy0, sz1); glVertex3f(-sw, sy1, sz1); glVertex3f(-sw, sy1, sz0);
    glEnd();

    // 2. Slim steel perimeter frame (two-sided single quad layer at z=0.04 matches the jail bars).
    glColor3fv(palette::kSteelDark);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-hw, hh - kFrameThick, 0.04f); glVertex3f(hw, hh - kFrameThick, 0.04f);
    glVertex3f(hw, hh, 0.04f); glVertex3f(-hw, hh, 0.04f);
    glVertex3f(-hw, -hh, 0.04f); glVertex3f(hw, -hh, 0.04f);
    glVertex3f(hw, -hh + kFrameThick, 0.04f); glVertex3f(-hw, -hh + kFrameThick, 0.04f);
    glVertex3f(-hw, -hh + kFrameThick, 0.04f); glVertex3f(-hw + kFrameThick, -hh + kFrameThick, 0.04f);
    glVertex3f(-hw + kFrameThick, hh - kFrameThick, 0.04f); glVertex3f(-hw, hh - kFrameThick, 0.04f);
    glVertex3f(hw - kFrameThick, -hh + kFrameThick, 0.04f); glVertex3f(hw, -hh + kFrameThick, 0.04f);
    glVertex3f(hw, hh - kFrameThick, 0.04f); glVertex3f(hw - kFrameThick, hh - kFrameThick, 0.04f);
    glEnd();

    glColor3fv(palette::kIronPicket);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    for (int i = 1; i <= verticalBars; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(verticalBars + 1);
        const float bx = -innerW * 0.5f + t * innerW;
        glVertex3f(bx - kBarHalf, -innerH * 0.5f, 0.03f);
        glVertex3f(bx + kBarHalf, -innerH * 0.5f, 0.03f);
        glVertex3f(bx + kBarHalf, innerH * 0.5f, 0.03f);
        glVertex3f(bx - kBarHalf, innerH * 0.5f, 0.03f);
    }
    if (horizontalBar) {
        glVertex3f(-innerW * 0.5f, -kBarHalf, 0.025f);
        glVertex3f(innerW * 0.5f, -kBarHalf, 0.025f);
        glVertex3f(innerW * 0.5f, kBarHalf, 0.025f);
        glVertex3f(-innerW * 0.5f, kBarHalf, 0.025f);
    }
    glEnd();
}

void drawWindowGlassPane(float width, float height) {
    const float hw = (width - 0.12f) * 0.5f;
    const float hh = (height - 0.12f) * 0.5f;
    glColor4f(0.45f, 0.70f, 0.85f, 0.25f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-hw, -hh, 0.0f);
    glVertex3f(hw, -hh, 0.0f);
    glVertex3f(hw, hh, 0.0f);
    glVertex3f(-hw, hh, 0.0f);
    glEnd();
}

void drawOfficeDeskSet(float deskWidth) {
    // Desk top + two side pedestals.
    glColor3fv(palette::kDeskWood);
    glPushMatrix();
    glTranslatef(0.0f, 0.74f, 0.0f);
    glScalef(deskWidth, 0.06f, 0.80f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    for (const float sx : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(sx * (deskWidth * 0.5f - 0.20f), 0.36f, 0.0f);
        glScalef(0.32f, 0.72f, 0.72f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Monitor screen tilted slightly back + stand.
    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(0.0f, 0.86f, -0.15f);
    glScalef(0.10f, 0.20f, 0.10f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 1.04f, -0.14f);
    glRotatef(-8.0f, 1.0f, 0.0f, 0.0f);
    glScalef(0.56f, 0.34f, 0.04f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Office chair behind desk (-z side).
    glColor3fv(palette::kChairFabric);
    glPushMatrix();
    glTranslatef(0.0f, 0.45f, -0.70f);
    glScalef(0.48f, 0.08f, 0.48f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.78f, -0.91f);
    glScalef(0.46f, 0.58f, 0.07f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.22f, -0.70f);
    glScalef(0.10f, 0.44f, 0.10f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawTopBoxFaces(float cx, float cy, float cz, float sx, float sy, float sz) {
    const float x0 = cx - sx * 0.5f, x1 = cx + sx * 0.5f;
    const float y0 = cy - sy * 0.5f, y1 = cy + sy * 0.5f;
    const float z0 = cz - sz * 0.5f, z1 = cz + sz * 0.5f;
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
    glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
    glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0); glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
    glVertex3f(x0, y0, z0); glVertex3f(x0, y0, z1); glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
    glEnd();
}

void drawPrisonCellFurniture() {
    // 1. Steel prison bunk bed with mattress & pillow (top + 4 visible sides = 30 verts each vs 36).
    glColor3fv(palette::kSteelDark);
    drawTopBoxFaces(-1.15f, 0.42f, -0.95f, 1.90f, 0.12f, 0.88f);

    glColor3fv(palette::kMattressBlue);
    drawTopBoxFaces(-1.15f, 0.54f, -0.95f, 1.82f, 0.14f, 0.80f);

    // 2. Wall-mounted metal toilet/sink fixture (+x, -z) + cell desk & stool.
    glColor3fv(palette::kConcreteLight);
    drawTopBoxFaces(1.45f, 0.24f, -1.05f, 0.44f, 0.48f, 0.56f);

    glColor3fv(palette::kSteelDark);
    drawTopBoxFaces(0.45f, 0.72f, -1.10f, 0.92f, 0.06f, 0.52f);
    drawTopBoxFaces(0.45f, 0.36f, -0.60f, 0.32f, 0.44f, 0.32f);
}

void drawInteriorStaircase(float width, float yStart, float zStart, float yEnd, float zEnd, int steps,
                           bool bothRails) {
    if (steps <= 0) return;
    const float rise = (yEnd - yStart) / static_cast<float>(steps);
    const float run = (zEnd - zStart) / static_cast<float>(steps);
    const float absRun = std::abs(run);

    // Solid overlapping concrete steps ending flush with yEnd at zEnd (bottom face omitted).
    glColor3fv(palette::kConcreteDark);
    for (int i = 0; i < steps; ++i) {
        const float yTop = yStart + static_cast<float>(i + 1) * rise;
        const float yBot = (i == 0) ? yStart : (yStart + static_cast<float>(i) * rise - 0.14f);
        const float stepH = yTop - yBot;
        const float zCenter = zStart + (static_cast<float>(i) + 0.5f) * run;
        drawTopBoxFaces(0.0f, 0.5f * (yBot + yTop), zCenter, width, stepH, absRun + 0.02f);
    }

    // Steel handrails with bottom, mid, and top stanchion posts.
    const float totalDz = zEnd - zStart;
    const float totalDy = yEnd - yStart;
    const float railLen = std::sqrt(totalDy * totalDy + totalDz * totalDz);
    const float slopeDeg = std::atan2(totalDy, totalDz) * (180.0f / kPi);
    const float railOffset = width * 0.5f - 0.05f;
    constexpr float kPostH = 0.90f;

    auto drawSideRail = [&](float railX) {
        glColor3fv(palette::kSteelDark);
        glPushMatrix();
        glTranslatef(railX, yStart + kPostH * 0.5f, zStart + 0.15f * run);
        glScalef(0.05f, kPostH, 0.05f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(railX, 0.5f * (yStart + yEnd) + kPostH * 0.5f, 0.5f * (zStart + zEnd));
        glScalef(0.05f, kPostH, 0.05f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(railX, yEnd + kPostH * 0.5f, zEnd - 0.15f * run);
        glScalef(0.05f, kPostH, 0.05f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(railX, 0.5f * (yStart + yEnd) + kPostH, 0.5f * (zStart + zEnd));
        glRotatef(-slopeDeg, 1.0f, 0.0f, 0.0f);
        glScalef(0.05f, 0.05f, railLen);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    };

    drawSideRail(railOffset);
    if (bothRails) {
        drawSideRail(-railOffset);
    }
}

}  // namespace team24
