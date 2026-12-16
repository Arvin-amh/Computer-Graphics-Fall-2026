#include "Perimeter.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace team24 {
namespace {

using namespace citylab;

float hash2d(int x, int y, int seed) {
    unsigned int h = static_cast<unsigned int>(x) * 374761393u + static_cast<unsigned int>(y) * 668265263u +
                     static_cast<unsigned int>(seed) * 1442695041u;
    h = (h ^ (h >> 13u)) * 1274126177u;
    h ^= (h >> 16u);
    return static_cast<float>(h & 0xFFFFu) / 65535.0f;
}

float tileableNoise(float x, float y, int period, int seed) {
    const int xi = static_cast<int>(std::floor(x));
    const int yi = static_cast<int>(std::floor(y));
    const float fx = x - static_cast<float>(xi);
    const float fy = y - static_cast<float>(yi);
    const auto wrap = [period](int v) { return ((v % period) + period) % period; };
    const float a = hash2d(wrap(xi), wrap(yi), seed);
    const float b = hash2d(wrap(xi + 1), wrap(yi), seed);
    const float c = hash2d(wrap(xi), wrap(yi + 1), seed);
    const float d = hash2d(wrap(xi + 1), wrap(yi + 1), seed);
    const float u = fx * fx * (3.0f - 2.0f * fx);
    const float v = fy * fy * (3.0f - 2.0f * fy);
    return (a + (b - a) * u) + ((c + (d - c) * u) - (a + (b - a) * u)) * v;
}

float tileableFbm(float x, float y, int octaves, int period, int seed) {
    float sum = 0.0f;
    float total = 0.0f;
    float amp = 0.5f;
    for (int i = 0; i < octaves; ++i) {
        sum += amp * tileableNoise(x, y, period, seed + i * 31);
        total += amp;
        x *= 2.0f;
        y *= 2.0f;
        period *= 2;
        amp *= 0.5f;
    }
    return sum / total;
}

// Draws a textured grass bed divided into alternating mowed lawn strips with optional concrete curbing.
void drawTexturedLawnBed(const LawnBedSpec& bed, unsigned int grassTex) {
    constexpr float kUvPerMeter = 0.25f;
    constexpr float kLawnY = 0.032f;
    const float x0 = bed.cx - bed.width * 0.5f;
    const float x1 = bed.cx + bed.width * 0.5f;
    const float z0 = bed.cz - bed.depth * 0.5f;
    const float z1 = bed.cz + bed.depth * 0.5f;

    if (grassTex != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, grassTex);
    }

    const float totalSpan = bed.stripesAlongZ ? bed.depth : bed.width;
    const int stripCount = std::max(1, static_cast<int>(std::round(totalSpan / bed.stripeWidth)));
    const float step = totalSpan / static_cast<float>(stripCount);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < stripCount; ++i) {
        const bool even = (i % 2) == 0;
        if (grassTex != 0) {
            if (even) glColor3f(0.92f, 0.98f, 0.90f);
            else glColor3f(1.06f, 1.12f, 1.00f);
        } else {
            if (even) glColor3f(0.28f, 0.45f, 0.22f);
            else glColor3f(0.33f, 0.52f, 0.26f);
        }

        const float sx0 = bed.stripesAlongZ ? x0 : (x0 + static_cast<float>(i) * step);
        const float sx1 = bed.stripesAlongZ ? x1 : (x0 + static_cast<float>(i + 1) * step);
        const float sz0 = bed.stripesAlongZ ? (z0 + static_cast<float>(i) * step) : z0;
        const float sz1 = bed.stripesAlongZ ? (z0 + static_cast<float>(i + 1) * step) : z1;

        glTexCoord2f(sx0 * kUvPerMeter, -sz1 * kUvPerMeter);
        glVertex3f(sx0, kLawnY, sz1);
        glTexCoord2f(sx1 * kUvPerMeter, -sz1 * kUvPerMeter);
        glVertex3f(sx1, kLawnY, sz1);
        glTexCoord2f(sx1 * kUvPerMeter, -sz0 * kUvPerMeter);
        glVertex3f(sx1, kLawnY, sz0);
        glTexCoord2f(sx0 * kUvPerMeter, -sz0 * kUvPerMeter);
        glVertex3f(sx0, kLawnY, sz0);
    }
    glEnd();

    if (grassTex != 0) {
        glDisable(GL_TEXTURE_2D);
    }

    if (!bed.hasCurb) return;

    // Low concrete lawn curbing around all four edges of the grass bed.
    constexpr float kCurbW = 0.16f;
    constexpr float kCurbH = 0.14f;
    glColor3fv(palette::kConcreteLight);
    for (const float sz : {z0, z1}) {
        glPushMatrix();
        glTranslatef(bed.cx, kCurbH * 0.5f, sz);
        glScalef(bed.width + kCurbW, kCurbH, kCurbW);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    for (const float sx : {x0, x1}) {
        glPushMatrix();
        glTranslatef(sx, kCurbH * 0.5f, bed.cz);
        glScalef(kCurbW, kCurbH, bed.depth - kCurbW);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
}

void drawPavedRect(float cx, float y, float cz, float w, float d, const float color[3]) {
    glColor3fv(color);
    glPushMatrix();
    glTranslatef(cx, y, cz);
    shapes::plane(w, d);
    glPopMatrix();
}

// Draws a closed 4-sided vertical prism (4 side quads; optional top cap).
void drawColumnPrism(float x, float y0, float y1, float halfX, float halfZ, bool topCap) {
    glBegin(GL_QUADS);
    // Front (+z)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(x - halfX, y0, halfZ);
    glVertex3f(x + halfX, y0, halfZ);
    glVertex3f(x + halfX, y1, halfZ);
    glVertex3f(x - halfX, y1, halfZ);
    // Back (-z)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(x + halfX, y0, -halfZ);
    glVertex3f(x - halfX, y0, -halfZ);
    glVertex3f(x - halfX, y1, -halfZ);
    glVertex3f(x + halfX, y1, -halfZ);
    // Right (+x)
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(x + halfX, y0, halfZ);
    glVertex3f(x + halfX, y0, -halfZ);
    glVertex3f(x + halfX, y1, -halfZ);
    glVertex3f(x + halfX, y1, halfZ);
    // Left (-x)
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(x - halfX, y0, -halfZ);
    glVertex3f(x - halfX, y0, halfZ);
    glVertex3f(x - halfX, y1, halfZ);
    glVertex3f(x - halfX, y1, -halfZ);
    if (topCap) {
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x - halfX, y1, halfZ);
        glVertex3f(x + halfX, y1, halfZ);
        glVertex3f(x + halfX, y1, -halfZ);
        glVertex3f(x - halfX, y1, -halfZ);
    }
    glEnd();
}

// Draws a continuous 3D helical concertina wire coil along local x in [0, length].
void drawConcertinaCoil(float length, float centerY, float radius, float pitch) {
    if (length <= 0.1f) return;
    constexpr int kStepsPerTurn = 3;
    constexpr float kRibbonHalf = 0.022f;
    const float turns = length / (pitch * 1.35f);
    const int totalSteps = static_cast<int>(std::ceil(turns * static_cast<float>(kStepsPerTurn)));
    const float stepDx = length / static_cast<float>(totalSteps);
    const float dTheta = (2.0f * kPi) / static_cast<float>(kStepsPerTurn);

    glColor3fv(palette::kBarbedWire);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < totalSteps; ++i) {
        const float x0 = static_cast<float>(i) * stepDx;
        const float x1 = static_cast<float>(i + 1) * stepDx;
        const float a0 = static_cast<float>(i) * dTheta;
        const float a1 = static_cast<float>(i + 1) * dTheta;

        const float c0 = std::cos(a0);
        const float s0 = std::sin(a0);
        const float c1 = std::cos(a1);
        const float s1 = std::sin(a1);

        const float y0 = centerY + radius * s0;
        const float z0 = radius * c0;
        const float y1 = centerY + radius * s1;
        const float z1 = radius * c1;

        const float oy0 = kRibbonHalf * (0.7f * c0 + 0.7f);
        const float oz0 = kRibbonHalf * (-0.7f * s0 + 0.7f);
        const float oy1 = kRibbonHalf * (0.7f * c1 + 0.7f);
        const float oz1 = kRibbonHalf * (-0.7f * s1 + 0.7f);

        glVertex3f(x0, y0 - oy0, z0 - oz0);
        glVertex3f(x1, y1 - oy1, z1 - oz1);
        glVertex3f(x1, y1 + oy1, z1 + oz1);
        glVertex3f(x0, y0 + oy0, z0 + oz0);
    }
    glEnd();
}

}  // namespace

unsigned int createGrassTexture(Context& ctx) {
    constexpr int kSize = 256;
    std::vector<unsigned char> rgba(static_cast<size_t>(kSize) * kSize * 4u);

    auto byteVal = [](float v) {
        return static_cast<unsigned char>(std::clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f);
    };

    for (int y = 0; y < kSize; ++y) {
        for (int x = 0; x < kSize; ++x) {
            const float u = (static_cast<float>(x) + 0.5f) / static_cast<float>(kSize);
            const float v = (static_cast<float>(y) + 0.5f) / static_cast<float>(kSize);

            const float broad = tileableFbm(u * 4.0f, v * 4.0f, 4, 4, 19);
            const float patches = tileableFbm(u * 2.0f, v * 2.0f, 3, 2, 43);
            const float blades = hash2d(x, y, 7);
            const float fineClump = tileableNoise(u * 32.0f, v * 32.0f, 32, 71);

            // Mix rich turf greens with subtle sunlit blades and occasional warm soil/dry flecks.
            float r = 0.22f + (0.37f - 0.22f) * std::clamp(broad * 1.25f - 0.1f, 0.0f, 1.0f);
            float g = 0.41f + (0.56f - 0.41f) * std::clamp(broad * 1.25f - 0.1f, 0.0f, 1.0f);
            float b = 0.16f + (0.24f - 0.16f) * std::clamp(broad * 1.25f - 0.1f, 0.0f, 1.0f);

            const float dryMix = std::clamp((patches - 0.56f) / 0.24f, 0.0f, 1.0f) * 0.45f;
            r = r + (0.52f - r) * dryMix;
            g = g + (0.54f - g) * dryMix;
            b = b + (0.30f - b) * dryMix;

            const float shade = 0.80f + 0.24f * blades + 0.14f * fineClump;
            const size_t idx = (static_cast<size_t>(y) * kSize + static_cast<size_t>(x)) * 4u;
            rgba[idx + 0] = byteVal(r * shade);
            rgba[idx + 1] = byteVal(g * shade);
            rgba[idx + 2] = byteVal(b * shade);
            rgba[idx + 3] = 255;
        }
    }

    TextureOptions opts;
    opts.repeat = true;
    opts.mipmaps = true;
    opts.nearest = false;
    return ctx.createTexture(kSize, kSize, rgba.data(), opts);
}

void drawGround(const PrisonLayout& layout) {
    // 1. Base asphalt compound floor with cutout opening for the Solitary Confinement Basement stairwell.
    const float xMin = -layout.halfW, xMax = layout.halfW;
    const float zMin = -layout.halfD, zMax = layout.halfD;
    const float bx0 = layout.basementCutMinX, bx1 = layout.basementCutMaxX;
    const float bz0 = layout.basementCutMinZ, bz1 = layout.basementCutMaxZ;
    drawPavedRect(0.5f * (xMin + bx0), 0.01f, 0.0f, bx0 - xMin, layout.plotDepth, palette::kYardAsphalt);
    drawPavedRect(0.5f * (bx1 + xMax), 0.01f, 0.0f, xMax - bx1, layout.plotDepth, palette::kYardAsphalt);
    drawPavedRect(0.5f * (bx0 + bx1), 0.01f, 0.5f * (zMin + bz0), bx1 - bx0, bz0 - zMin, palette::kYardAsphalt);
    drawPavedRect(0.5f * (bx0 + bx1), 0.01f, 0.5f * (bz1 + zMax), bx1 - bx0, zMax - bz1, palette::kYardAsphalt);

    // 2. Outer perimeter textured grass margin outside the wall.
    const float borderStrip = fence_dim::kPlotInset;
    const float outerEdgeX = layout.halfW - borderStrip * 0.5f;
    const float outerEdgeZ = layout.halfD - borderStrip * 0.5f;
    drawTexturedLawnBed({0.0f, -outerEdgeZ, layout.plotWidth - 0.1f, borderStrip, 1.0f, false, false},
                        layout.grassTexture);
    for (const float side : {-1.0f, 1.0f}) {
        drawTexturedLawnBed({side * outerEdgeX, 0.0f, borderStrip, layout.plotDepth - 0.1f, 2.5f, true, false},
                            layout.grassTexture);
    }
    const float frontWingW = layout.halfW - layout.gateHalfClear;
    const float frontWingCenterX = layout.gateHalfClear + frontWingW * 0.5f;
    for (const float side : {-1.0f, 1.0f}) {
        drawTexturedLawnBed({side * frontWingCenterX, outerEdgeZ, frontWingW, borderStrip, 2.5f, false, false},
                            layout.grassTexture);
    }

    // 3. Textured lawn beds inside the compound (computed relative to halfW / halfD).
    for (const LawnBedSpec& bed : layout.lawnBeds) {
        drawTexturedLawnBed(bed, layout.grassTexture);
    }

    // 4. Main entrance driveway from street gate (z = +halfD) to central courtyard (plazaMaxZ).
    const float plazaMinZ = layout.yardMinZ + 0.5f;
    const float plazaMaxZ = layout.yardMaxZ - 3.5f;
    const float roadW = (layout.gateHalfClear - 0.28f) * 2.0f;
    const float roadStartZ = plazaMaxZ - 1.0f;
    const float roadLen = layout.halfD - roadStartZ;
    drawPavedRect(0.0f, 0.024f, roadStartZ + roadLen * 0.5f, roadW, roadLen, palette::kEntryRoad);

    // Sidewalk aprons along both sides of the entrance driveway.
    for (const float side : {-1.0f, 1.0f}) {
        drawPavedRect(side * (roadW * 0.5f + 0.75f), 0.036f, roadStartZ + roadLen * 0.5f, 1.50f, roadLen - 0.4f,
                      palette::kWalkwayConcrete);
    }

    // 5. Central concrete assembly plaza scaled strictly inside yardMinX and plazaMinZ..plazaMaxZ.
    const float plazaW = std::min(19.6f, 2.0f * (layout.yardMinX - 0.7f));
    const float plazaD = plazaMaxZ - plazaMinZ;
    const float plazaCz = 0.5f * (plazaMinZ + plazaMaxZ);
    drawPavedRect(0.0f, 0.024f, plazaCz, plazaW, plazaD, palette::kPlazaPaver);

    // Axial walkways: Gate -> Cellblock and West branches to Admin Building & West lawns.
    drawPavedRect(0.0f, 0.042f, plazaCz - 0.5f, 4.4f, plazaD + 2.5f, palette::kWalkwayConcrete);
    const float admBridgeX0 = layout.adminBuilding.x + 7.4f;
    drawPavedRect(0.5f * (admBridgeX0 + 2.2f), 0.044f, layout.adminBuilding.z, 2.2f - admBridgeX0, 4.8f,
                  palette::kWalkwayConcrete);
    const float westWalkZ = layout.yardMinZ + 15.0f;
    const float westWalkX0 = layout.adminBuilding.x + 7.0f;
    drawPavedRect(0.5f * (westWalkX0 + 2.2f), 0.044f, westWalkZ, 2.2f - westWalkX0, 3.2f, palette::kWalkwayConcrete);

    // Gatehouse aprons on both sides of the entrance road.
    for (const GatehouseSpec& g : layout.gatehouses) {
        drawPavedRect(g.x, 0.028f, g.z, 8.6f, 8.6f, palette::kWalkwayConcrete);
    }

    // Admin building front walkway & patio apron on the west side.
    drawPavedRect(layout.adminBuilding.x + 6.5f, 0.036f, layout.adminBuilding.z, 6.0f, 12.0f,
                  palette::kWalkwayConcrete);

    // Rear perimeter service patrol path behind the Cellblock.
    drawPavedRect(0.0f, 0.026f, layout.rearRoadZ, layout.plotWidth - 15.0f, 4.0f, palette::kEntryRoad);
}

void drawFencePostAssembly() {
    // Structural concrete pilaster buttress with beveled concrete cap.
    glColor3fv(palette::kConcreteDark);
    drawColumnPrism(0.0f, 0.0f, fence_dim::kPostHeight + 0.12f,
                    fence_dim::kPostSize * 0.56f, fence_dim::kPostSize * 0.56f, true);

    // Two angled steel Y-outrigger arms mounted on top of the pilaster.
    glColor3fv(palette::kSteelDark);
    for (const float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, fence_dim::kPostHeight + 0.08f, 0.0f);
        glRotatef(side * fence_dim::kOutriggerAngleDeg, 1.0f, 0.0f, 0.0f);
        drawColumnPrism(0.0f, 0.0f, fence_dim::kOutriggerLength, 0.028f, 0.028f, true);
        glPopMatrix();
    }
}

void drawGatePillar() {
    glColor3fv(palette::kConcrete);
    glPushMatrix();
    glTranslatef(0.0f, 0.25f, 0.0f);
    glScalef(0.76f, 0.50f, 0.76f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 2.35f, 0.0f);
    glScalef(0.56f, 3.70f, 0.56f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 4.28f, 0.0f);
    glScalef(0.64f, 0.16f, 0.64f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(0.0f, 4.44f, 0.0f);
    glScalef(0.68f, 0.16f, 0.68f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawFenceSegment(const FenceSegmentSpec& segment) {
    const float dx = segment.x1 - segment.x0;
    const float dz = segment.z1 - segment.z0;
    const float length = std::sqrt(dx * dx + dz * dz);
    if (length < 0.2f) return;

    const float yawDeg = std::atan2(-dz, dx) * (180.0f / kPi);

    glPushMatrix();
    glTranslatef(segment.x0, 0.0f, segment.z0);
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);

    // 1. Concrete footing curb running under the entire perimeter wall segment.
    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(length * 0.5f, fence_dim::kCurbHeight * 0.5f, 0.0f);
    glScalef(length, fence_dim::kCurbHeight, fence_dim::kCurbWidth);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 2. Solid reinforced concrete security wall body + darker top coping beam (saves ~10k picket vertices).
    constexpr float kWallThick = 0.34f;
    const float wallBodyH = fence_dim::kPostHeight - fence_dim::kCurbHeight - 0.16f;
    glColor3fv(palette::kTowerCabinWall);
    glPushMatrix();
    glTranslatef(length * 0.5f, fence_dim::kCurbHeight + wallBodyH * 0.5f, 0.0f);
    glScalef(length, wallBodyH, kWallThick);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    glColor3fv(palette::kConcreteDark);
    glPushMatrix();
    glTranslatef(length * 0.5f, fence_dim::kPostHeight - 0.06f, 0.0f);
    glScalef(length, 0.18f, 0.46f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 3. Reinforced concrete pilasters with Y-brackets spaced evenly along the wall.
    const int bayCount = std::max(1, static_cast<int>(std::round(length / fence_dim::kPostBaySpacing)));
    const float bayStep = length / static_cast<float>(bayCount);
    const int startIdx = segment.includeStartPost ? 0 : 1;
    const int endIdx = segment.includeEndPost ? bayCount : bayCount - 1;
    for (int i = startIdx; i <= endIdx; ++i) {
        glPushMatrix();
        glTranslatef(static_cast<float>(i) * bayStep, 0.0f, 0.0f);
        drawFencePostAssembly();
        glPopMatrix();
    }

    // 4. Taut horizontal barbed-wire tension strands carried by the Y-arms.
    const float armReachZ = fence_dim::kOutriggerLength * std::sin(fence_dim::kOutriggerAngleDeg * kPi / 180.0f);
    const float armTopY = fence_dim::kPostHeight + 0.08f +
                          fence_dim::kOutriggerLength * std::cos(fence_dim::kOutriggerAngleDeg * kPi / 180.0f);
    const float strandOffsets[3][2] = {
        {armTopY, -armReachZ},
        {armTopY - 0.16f, 0.0f},
        {armTopY, armReachZ},
    };
    glColor3fv(palette::kBarbedWire);
    for (const auto& s : strandOffsets) {
        glPushMatrix();
        glTranslatef(length * 0.5f, s[0], s[1]);
        glScalef(length, 0.024f, 0.024f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 5. Helical concertina razor-wire coil sitting on top of the perimeter wall inside the Y-cradle.
    drawConcertinaCoil(length, fence_dim::kCoilCenterY + 0.08f, fence_dim::kCoilRadius, fence_dim::kCoilPitch);

    glPopMatrix();
}

void drawPerimeterFence(const PrisonLayout& layout) {
    for (const FenceSegmentSpec& segment : layout.fenceSegments) {
        drawFenceSegment(segment);
    }

    for (const float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * layout.gateHalfClear, 0.0f, layout.fenceZ);
        drawGatePillar();
        glPopMatrix();
    }
}

}  // namespace team24
