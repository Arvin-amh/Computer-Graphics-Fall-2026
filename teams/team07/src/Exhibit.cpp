#include "Exhibit.h"

#include <array>
#include <cmath>
#include <vector>

#include "CellConcrete.h"
#include "ServiceAccess.h"

namespace team07 {
namespace {

constexpr float kFront = Exhibit::halfDepth;
constexpr float kSide = Exhibit::halfWidth;
constexpr glm::vec3 kPlanScale{Exhibit::planScale, 1.0f, Exhibit::planScale};
constexpr float kRoomFloor = kFacilityFloor;
constexpr float kRoomFront = 2.0f;
constexpr float kRoomBack = kFacilityRear;
constexpr float kRoomDivider = -0.45f;
constexpr float kRoomRight = 8.74f;
constexpr float kRoomCenter = 3.82f;
constexpr float kRoomShaftZ = -1.54f;
constexpr float kModelX = -4.72f;
constexpr float kModelZ = -2.63f;
constexpr float kPitBottom = -4.72f;
constexpr float kModelBottom = -4.48f;
constexpr float kFloorPitch = 0.045f;
constexpr int kLevelCount = 333;

constexpr glm::vec3 kConcrete{0.57f, 0.54f, 0.49f};
constexpr glm::vec3 kPaleConcrete{0.71f, 0.68f, 0.60f};
constexpr glm::vec3 kFloorTone{0.43f, 0.41f, 0.37f};
constexpr glm::vec3 kShadowConcrete{0.32f, 0.33f, 0.30f};
constexpr glm::vec3 kSteel{0.24f, 0.25f, 0.24f};
constexpr glm::vec3 kDark{0.14f, 0.145f, 0.13f};
constexpr glm::vec3 kBronze{0.33f, 0.28f, 0.23f};
constexpr glm::vec3 kBedding{0.76f, 0.73f, 0.61f};
constexpr glm::vec3 kCellIron{0.105f, 0.115f, 0.113f};
constexpr glm::vec3 kShaftDark{0.033f, 0.035f, 0.031f};
constexpr float kCeilingY = 3.61f;
constexpr float kCeilingThickness = 0.22f;
constexpr float kOverheadShaftTop = 8.37f;
constexpr float kTopCell = (kFacilityCells - 1) * kFacilityStory;
constexpr float kRearDoorLeft = -0.12f;
constexpr float kRearDoorRight = 1.73f;
constexpr float kRearDoorHead = 2.20f;

struct Opening {
    float x;
    float z;
    float halfX;
    float halfZ;
};

constexpr Opening kSampleShaft{kRoomCenter, kRoomShaftZ, 1.18f, 1.30f};
constexpr Opening kModelPit{kModelX, kModelZ, 1.93f, 1.85f};
constexpr std::array<Block, 6> kWalls{{
    {{-8.87f, 2.20f, 0.0f}, {0.26f, 4.40f, 14.40f}},
    {{8.87f, 2.20f, (kFront + kRoomFront) / 2.0f}, {0.26f, 4.40f, kFront - kRoomFront}},
    {{(kRoomDivider - kSide) / 2.0f, 2.20f, -7.07f}, {kSide + kRoomDivider, 4.40f, 0.26f}},
    {{-5.26f, 2.20f, 7.07f}, {7.48f, 4.40f, 0.26f}},
    {{5.26f, 2.20f, 7.07f}, {7.48f, 4.40f, 0.26f}},
    {{0.0f, 3.52f, 7.07f}, {3.04f, 1.75f, 0.26f}},
}};

constexpr std::array<Block, 5> kCellWalls{{
    {{(kRoomDivider + kRearDoorLeft) / 2.0f, kFacilityStory / 2.0f, kRoomBack},
     {kRearDoorLeft - kRoomDivider, kFacilityStory, 0.24f}},
    {{(kRoomRight + kRearDoorRight) / 2.0f, kFacilityStory / 2.0f, kRoomBack},
     {kRoomRight - kRearDoorRight, kFacilityStory, 0.24f}},
    {{(kRearDoorLeft + kRearDoorRight) / 2.0f, (kRearDoorHead + kFacilityStory) / 2.0f, kRoomBack},
     {kRearDoorRight - kRearDoorLeft, kFacilityStory - kRearDoorHead, 0.24f}},
    {{kRoomDivider, kFacilityStory / 2.0f, (kRoomBack + kRoomFront) / 2.0f},
     {0.23f, kFacilityStory, kRoomFront - kRoomBack}},
    {{8.87f, kFacilityStory / 2.0f, (kRoomBack + kRoomFront) / 2.0f},
     {0.26f, kFacilityStory, kRoomFront - kRoomBack}},
}};

constexpr std::array<Block, 3> kCellEntrance{{
    {{1.025f, 1.86f, kRoomFront}, {2.95f, 3.72f, 0.24f}},
    {{7.0f, 1.86f, kRoomFront}, {3.72f, 3.72f, 0.24f}},
    {{kRoomCenter, 3.22f, kRoomFront}, {2.64f, 1.0f, 0.24f}},
}};

constexpr Block kUpperFront{{(kRoomRight + kRoomDivider) / 2.0f, kFacilityStory / 2.0f, kRoomFront},
                            {kRoomRight - kRoomDivider, kFacilityStory, 0.24f}};

constexpr int kAtlasSize = 256;
constexpr int kTileWidth = 16;
constexpr int kTileHeight = 9;
constexpr int kAtlasColumns = kAtlasSize / kTileWidth;
constexpr int kBeddingTile = kLevelCount + 1;
constexpr std::array<std::array<unsigned, 5>, 10> kDigits{{
    {{7, 5, 5, 5, 7}}, {{2, 6, 2, 2, 7}}, {{7, 1, 7, 4, 7}}, {{7, 1, 7, 1, 7}},
    {{5, 5, 7, 1, 1}}, {{7, 4, 7, 1, 7}}, {{7, 4, 7, 5, 7}}, {{7, 1, 2, 2, 2}},
    {{7, 5, 7, 5, 7}}, {{7, 5, 7, 1, 7}},
}};

GLuint createNumberAtlas(citylab::Context& ctx) {
    std::vector<unsigned char> pixels(kAtlasSize * kAtlasSize * 4);
    for (int number = 1; number <= kLevelCount; ++number) {
        const int left = (number % kAtlasColumns) * kTileWidth;
        const int bottom = (number / kAtlasColumns) * kTileHeight;
        const std::array<int, 3> digits{number / 100, (number / 10) % 10, number % 10};
        for (int y = 0; y < kTileHeight; ++y) {
            for (int x = 0; x < kTileWidth; ++x) {
                const int digitX = x - 2;
                const int column = digitX % 4;
                const bool ink = digitX >= 0 && digitX < 12 && column < 3 && y >= 2 && y <= 6
                    && (kDigits[digits[digitX / 4]][6 - y] & (4u >> column));
                const size_t offset = 4u * ((bottom + y) * kAtlasSize + left + x);
                pixels[offset] = ink ? 247 : 21;
                pixels[offset + 1] = ink ? 222 : 22;
                pixels[offset + 2] = ink ? 167 : 20;
                pixels[offset + 3] = 255;
            }
        }
    }
    for (int style = 0; style < 2; ++style) {
        const int tile = kBeddingTile + style;
        const int left = (tile % kAtlasColumns) * kTileWidth;
        const int bottom = (tile / kAtlasColumns) * kTileHeight;
        for (int y = 0; y < kTileHeight; ++y) {
            for (int x = 0; x < kTileWidth; ++x) {
                const bool pillow = y >= 6 && y <= 7 && x >= 2 && x < kTileWidth - 2;
                const int linen = y == 5 ? 14 : 0;
                const std::size_t offset = 4u * ((bottom + y) * kAtlasSize + left + x);
                pixels[offset] = pillow ? 226 : 152 + style * 11 + linen;
                pixels[offset + 1] = pillow ? 215 : 145 + style * 4 + linen;
                pixels[offset + 2] = pillow ? 184 : 124 + style * 7 + linen;
                pixels[offset + 3] = 255;
            }
        }
    }
    citylab::TextureOptions options;
    options.repeat = false;
    options.mipmaps = false;
    options.nearest = true;
    return ctx.createTexture(kAtlasSize, kAtlasSize, pixels.data(), options);
}

void beginNumbers(GLuint atlas) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, atlas);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
}

void endNumbers() {
    glEnd();
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glDisable(GL_TEXTURE_2D);
}

void numberQuad(int number, const glm::vec3& center, float height) {
    const float width = height * kTileWidth / kTileHeight;
    const float x = center.x - width / 2.0f;
    const float y = center.y - height / 2.0f;
    const float u = static_cast<float>((number % kAtlasColumns) * kTileWidth) / kAtlasSize;
    const float v = static_cast<float>((number / kAtlasColumns) * kTileHeight) / kAtlasSize;
    const float du = static_cast<float>(kTileWidth) / kAtlasSize;
    const float dv = static_cast<float>(kTileHeight) / kAtlasSize;

    glTexCoord2f(u, v);           glVertex3f(x, y, center.z);
    glTexCoord2f(u + du, v);      glVertex3f(x + width, y, center.z);
    glTexCoord2f(u + du, v + dv); glVertex3f(x + width, y + height, center.z);
    glTexCoord2f(u, v + dv);      glVertex3f(x, y + height, center.z);
}

void drawNumber(GLuint atlas, int number, const glm::vec3& center, float height) {
    if (atlas == 0) return;
    beginNumbers(atlas);
    numberQuad(number, center, height);
    endNumbers();
}

void drawFloor(float left, float right, float back, float front, float height, const glm::vec3& tone) {
    drawPaving({(left + right) / 2.0f, height, (back + front) / 2.0f},
               {right - left, front - back}, tone);
}

void drawFloorAround(const Opening& hole, float left, float right, float back, float front,
                     float height, const glm::vec3& tone) {
    const float holeLeft = hole.x - hole.halfX;
    const float holeRight = hole.x + hole.halfX;
    const float holeBack = hole.z - hole.halfZ;
    const float holeFront = hole.z + hole.halfZ;
    drawFloor(left, holeLeft, back, front, height, tone);
    drawFloor(holeRight, right, back, front, height, tone);
    drawFloor(holeLeft, holeRight, back, holeBack, height, tone);
    drawFloor(holeLeft, holeRight, holeFront, front, height, tone);
}

template <typename Apply>
void forShaftSlabs(const Opening& hole, float left, float right, float back, float front,
                   float y, float thickness, const Apply& apply) {
    const auto slab = [&](float x1, float x2, float z1, float z2) {
        apply(Block{{(x1 + x2) / 2.0f, y, (z1 + z2) / 2.0f}, {x2 - x1, thickness, z2 - z1}});
    };
    const float holeLeft = hole.x - hole.halfX;
    const float holeRight = hole.x + hole.halfX;
    const float holeBack = hole.z - hole.halfZ;
    const float holeFront = hole.z + hole.halfZ;
    slab(left, holeLeft, back, front);
    slab(holeRight, right, back, front);
    slab(holeLeft, holeRight, back, holeBack);
    slab(holeLeft, holeRight, holeFront, front);
}

void drawSlabAround(const Opening& hole, float left, float right, float back, float front,
                    float y, float thickness, const glm::vec3& tone) {
    forShaftSlabs(hole, left, right, back, front, y, thickness,
                  [&](const Block& block) { drawBlock(block, tone); });
}

void drawShaftWalls(const Opening& hole, float bottom, float top, const glm::vec3& tone) {
    constexpr float lining = 0.12f;
    const float wallY = (top + bottom) / 2.0f;
    const float wallHeight = top - bottom;
    for (float side : {-1.0f, 1.0f}) {
        drawBlock({{hole.x + side * (hole.halfX + lining / 2.0f), wallY, hole.z},
                   {lining, wallHeight, 2.0f * hole.halfZ}}, tone);
        drawBlock({{hole.x, wallY, hole.z + side * (hole.halfZ + lining / 2.0f)},
                   {2.0f * hole.halfX + 2.0f * lining, wallHeight, lining}}, tone);
    }
}

void drawPit(const Opening& hole, const glm::vec3& tone, float wallTop = kRoomFloor) {
    drawShaftWalls(hole, kPitBottom, wallTop, tone);
    drawFloor(hole.x - hole.halfX, hole.x + hole.halfX, hole.z - hole.halfZ,
              hole.z + hole.halfZ, kPitBottom, tone);
}

std::array<Block, 4> pitRails(const Opening& hole, bool cell = false) {
    const float railTop = cell ? 0.68f : 1.32f;
    const float railWidth = cell ? 0.052f : 0.105f;
    const float x = hole.halfX + railWidth / 2.0f;
    const float z = hole.halfZ + railWidth / 2.0f;
    return {{
        {{hole.x - x, railTop / 2.0f, hole.z}, {railWidth, railTop, 2.0f * z}},
        {{hole.x + x, railTop / 2.0f, hole.z}, {railWidth, railTop, 2.0f * z}},
        {{hole.x, railTop / 2.0f, hole.z - z}, {2.0f * x, railTop, railWidth}},
        {{hole.x, railTop / 2.0f, hole.z + z}, {2.0f * x, railTop, railWidth}},
    }};
}

void drawRails(const Opening& hole, bool cell = false) {
    for (const Block& rail : pitRails(hole, cell)) {
        const float bar = cell ? 0.026f : 0.060f;
        for (float y : {0.11f, 0.54f * rail.size.y, rail.size.y - bar / 2.0f}) {
            drawBlock({{rail.center.x, y, rail.center.z}, {rail.size.x, bar, rail.size.z}},
                      cell ? kCellIron : kBronze);
        }
        const bool alongX = rail.size.x > rail.size.z;
        for (float along : {-0.46f, 0.0f, 0.46f}) {
            drawBlock({{rail.center.x + (alongX ? along * rail.size.x : 0.0f), rail.center.y,
                        rail.center.z + (alongX ? 0.0f : along * rail.size.z)},
                       {0.043f, rail.size.y, 0.043f}}, cell ? kCellIron : kSteel);
        }
    }
}

void drawDepthLayers(float start, float direction) {
    struct Ledge {
        float distance;
        float aperture;
        float shade;
    };
    constexpr std::array<Ledge, 8> ledges{{
        {0.47f, 0.96f, 0.25f}, {1.20f, 0.80f, 0.20f}, {2.00f, 0.61f, 0.16f},
        {2.85f, 0.45f, 0.12f}, {3.54f, 0.32f, 0.092f}, {4.03f, 0.22f, 0.071f},
        {4.34f, 0.14f, 0.052f}, {4.58f, 0.08f, 0.042f},
    }};
    for (const Ledge& ledge : ledges) {
        const Opening opening{kSampleShaft.x, kSampleShaft.z,
                              kSampleShaft.halfX * ledge.aperture, kSampleShaft.halfZ * ledge.aperture};
        const float y = start + direction * ledge.distance;
        drawSlabAround(opening, opening.x - kSampleShaft.halfX, opening.x + kSampleShaft.halfX,
                       opening.z - kSampleShaft.halfZ, opening.z + kSampleShaft.halfZ,
                       y, 0.065f * ledge.aperture, {ledge.shade, ledge.shade, 0.89f * ledge.shade});
        for (float side : {-1.0f, 1.0f}) {
            drawBlock({{opening.x + side * (opening.halfX + 0.012f), y - direction * 0.055f, opening.z},
                       {0.027f, 0.017f, opening.halfZ * 0.96f}},
                      {1.47f * ledge.shade, 1.40f * ledge.shade, 1.16f * ledge.shade});
        }
    }
}

void drawBlanket(const glm::vec3& linen) {
    constexpr int folds = 6;
    const auto vertex = [&](int u, int v) {
        const float x = static_cast<float>(u) / folds;
        const float z = static_cast<float>(v) / folds;
        const float fold = std::sin(u * 1.85f + v * 0.75f) + 0.40f * std::sin(v * 2.12f - u * 0.3f);
        const float edge = u == 0 || u == folds ? 0.12f : 0.0f;
        const glm::vec3 shade = linen * (0.88f + 0.12f * fold);
        glColor3fv(&shade.x);
        glVertex3f((x - 0.5f) * (0.98f - 0.035f * z), 0.581f + 0.024f * fold - edge,
                   -0.46f + 1.44f * z + 0.055f * std::sin(5.0f * x));
    };
    glBegin(GL_QUADS);
    for (int v = 0; v < folds; ++v) {
        for (int u = 0; u < folds; ++u) {
            vertex(u, v);
            vertex(u, v + 1);
            vertex(u + 1, v + 1);
            vertex(u + 1, v);
        }
    }
    glEnd();
}

void drawBed(const glm::vec3& linen, float pillowAngle) {
    drawBlock({{0.0f, 0.36f, 0.0f}, {0.96f, 0.085f, 2.07f}}, kCellIron);
    for (float x : {-0.40f, 0.40f}) {
        for (float z : {-0.86f, 0.86f}) {
            drawBlock({{x, 0.19f, z}, {0.055f, 0.31f, 0.055f}}, kCellIron);
        }
    }
    drawBlock({{0.0f, 0.47f, 0.0f}, {0.89f, 0.15f, 1.99f}}, {0.46f, 0.45f, 0.39f});
    const ModelMatrix pillow;
    drawBlanket(linen);
    glTranslatef(0.05f, 0.57f, -0.72f);
    glRotatef(pillowAngle, 0.0f, 1.0f, 0.0f);
    drawBlock({{0.0f, 0.0f, 0.0f}, {0.63f, 0.095f, 0.39f}}, {0.58f, 0.55f, 0.47f});
}

constexpr float kBedX = 2.64f;
constexpr float kBedZ = -3.61f;
constexpr Block kBasin{{0.30f, 0.80f, -0.56f}, {0.48f, 0.16f, 0.67f}};

struct CellDressing {
    int level;
    glm::vec3 tint;
    glm::vec3 blanket;
    glm::vec3 lamp;
    float rightBedOffset;
};

constexpr std::array<CellDressing, kFacilityCells> kDressing{{
    {49, {0.93f, 0.82f, 0.65f}, {0.43f, 0.41f, 0.34f}, {0.82f, 0.66f, 0.38f}, 0.50f},
    {48, {0.91f, 0.94f, 0.86f}, {0.36f, 0.39f, 0.39f}, {0.72f, 0.79f, 0.71f}, 0.0f},
    {47, {0.80f, 0.89f, 0.97f}, {0.44f, 0.42f, 0.39f}, {0.73f, 0.83f, 0.93f}, -0.35f},
}};

void drawSampleSurfaces(GLuint concrete, const glm::vec3& tint) {
    if (concrete != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, concrete);
    }
    const auto floor = [&](float left, float right, float back, float front) {
        drawCellConcrete({left, kRoomFloor, front}, {right - left, 0.0f, 0.0f},
                         {0.0f, 0.0f, back - front}, tint);
    };
    const float shaftLeft = kSampleShaft.x - kSampleShaft.halfX;
    const float shaftRight = kSampleShaft.x + kSampleShaft.halfX;
    const float shaftBack = kSampleShaft.z - kSampleShaft.halfZ;
    const float shaftFront = kSampleShaft.z + kSampleShaft.halfZ;
    floor(kRoomDivider, shaftLeft, kRoomBack, kRoomFront);
    floor(shaftRight, kSide, kRoomBack, kRoomFront);
    floor(shaftLeft, shaftRight, kRoomBack, shaftBack);
    floor(shaftLeft, shaftRight, shaftFront, kRoomFront);
    const auto rearPanel = [&](float left, float right, float bottom) {
        drawCellConcrete({left, bottom, kRoomBack + 0.122f}, {right - left, 0.0f, 0.0f},
                         {0.0f, 3.56f - bottom, 0.0f}, tint);
    };
    rearPanel(kRoomDivider + 0.115f, kRearDoorLeft, kRoomFloor);
    rearPanel(kRearDoorRight, kRoomRight, kRoomFloor);
    rearPanel(kRearDoorLeft, kRearDoorRight, kRearDoorHead);
    drawCellConcrete({kRoomDivider + 0.116f, kRoomFloor, kRoomFront},
                     {0.0f, 0.0f, kRoomBack - kRoomFront}, {0.0f, 3.51f, 0.0f}, tint);
    drawCellConcrete({kRoomRight - 0.001f, kRoomFloor, kRoomBack},
                     {0.0f, 0.0f, kRoomFront - kRoomBack}, {0.0f, 3.51f, 0.0f}, tint);
    glDisable(GL_TEXTURE_2D);
}

void drawRoomFixtures(const CellDressing& dressing) {
    constexpr float basinX = kBasin.center.x;
    constexpr float basinZ = kBasin.center.z;
    constexpr glm::vec3 enamel{0.49f, 0.48f, 0.41f};
    drawBlock(kBasin, enamel);
    drawBlock({{basinX, 0.888f, basinZ}, {0.35f, 0.017f, 0.53f}}, kCellIron);
    drawBlock({{basinX - 0.21f, 0.98f, basinZ}, {0.032f, 0.19f, 0.036f}}, kSteel);
    drawBlock({{basinX - 0.15f, 1.067f, basinZ}, {0.14f, 0.029f, 0.032f}}, kSteel);
    drawBlock({{basinX - 0.075f, 0.40f, basinZ}, {0.084f, 0.66f, 0.084f}}, kCellIron);

    for (float x : {kRoomCenter - 2.68f, kRoomCenter + 2.83f}) {
        drawBlock({{x, 3.46f, -1.61f}, {0.21f, 0.10f, 1.54f}}, kCellIron);
        drawBlock({{x, 3.403f, -1.61f}, {0.11f, 0.015f, 1.33f}}, dressing.lamp);
        drawBlock({{x, 3.48f, -2.78f}, {0.036f, 0.039f, 0.98f}}, kSteel);
    }
    for (float x : {2.07f, 4.76f, 7.37f}) {
        for (float y : {0.84f, 2.44f}) {
            const ModelMatrix screw;
            glTranslatef(x, y, kRoomBack + 0.126f);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glColor3fv(&kCellIron.x);
            citylab::shapes::disk(0.039f, 8);
        }
    }
    drawBlock({{8.43f, 0.47f, 0.32f}, {0.60f, 0.68f, 0.46f}}, enamel);
    drawBlock({{8.34f, 0.29f, 0.70f}, {0.50f, 0.39f, 0.55f}}, enamel);
    drawBlock({{8.32f, 0.497f, 0.72f}, {0.36f, 0.022f, 0.36f}}, kCellIron);
    drawBlock({{8.64f, 1.37f, 0.32f}, {0.07f, 1.30f, 0.076f}}, kSteel);
    drawBlock({{8.64f, 2.04f, -2.22f}, {0.07f, 0.071f, 5.16f}}, kSteel);
    for (float z : {-4.3f, -2.7f, -1.0f, 0.16f}) {
        drawBlock({{8.64f, 2.04f, z}, {0.105f, 0.101f, 0.057f}}, kCellIron);
    }
    drawBlock({{7.74f, kRoomFloor + 0.012f, 0.82f}, {0.17f, 0.02f, 0.18f}}, kSteel);
    for (float z : {0.77f, 0.81f, 0.85f}) {
        drawBlock({{7.74f, kRoomFloor + 0.023f, z}, {0.11f, 0.005f, 0.011f}}, kCellIron);
    }
}

void drawFoodPlatform() {
    const float z = kRoomShaftZ - 0.28f;
    drawBlock({{kRoomCenter, -1.32f, z}, {1.47f, 0.17f, 1.26f}}, {0.25f, 0.245f, 0.205f});
    drawBlock({{kRoomCenter, -1.40f, z}, {1.39f, 0.07f, 1.18f}}, kCellIron);
    for (float side : {-1.0f, 1.0f}) {
        const ModelMatrix tray;
        glTranslatef(kRoomCenter + side * 0.25f, -1.234f, z + 0.20f * side);
        glRotatef(18.0f * side, 0.0f, 1.0f, 0.0f);
        drawBlock({{0.0f, 0.015f, 0.0f}, {0.28f, 0.03f, 0.20f}}, {0.40f, 0.39f, 0.33f});
        drawBlock({{0.04f, 0.04f, 0.02f}, {0.09f, 0.04f, 0.06f}}, {0.24f, 0.17f, 0.10f});
    }
}

void drawCellEffects(int story) {
    if (story == 1) {
        glColor3f(0.58f, 0.55f, 0.46f);
        glBegin(GL_QUADS);
        for (int group = 0; group < 3; ++group) {
            const float origin = 6.78f + 0.18f * group;
            for (int mark = 0; mark < 4; ++mark) {
                const float x = origin + 0.031f * mark;
                glVertex3f(x, 1.47f, kRoomBack + 0.127f);
                glVertex3f(x + 0.012f, 1.47f, kRoomBack + 0.127f);
                glVertex3f(x + 0.016f, 1.62f, kRoomBack + 0.127f);
                glVertex3f(x + 0.004f, 1.62f, kRoomBack + 0.127f);
            }
            glVertex3f(origin - 0.015f, 1.49f, kRoomBack + 0.127f);
            glVertex3f(origin + 0.13f, 1.57f, kRoomBack + 0.127f);
            glVertex3f(origin + 0.13f, 1.584f, kRoomBack + 0.127f);
            glVertex3f(origin - 0.015f, 1.503f, kRoomBack + 0.127f);
        }
        glEnd();
    }
    const ModelMatrix possessions;
    glTranslatef(story == 0 ? 6.52f : 7.21f, kRoomFloor + 0.017f, story == 2 ? -4.15f : -2.12f);
    glRotatef(story == 0 ? -28.0f : 10.0f, 0.0f, 1.0f, 0.0f);
    if (story == 2) {
        drawBlock({{0.0f, 0.014f, 0.0f}, {0.35f, 0.04f, 0.28f}}, {0.46f, 0.427f, 0.36f});
        drawBlock({{0.01f, 0.053f, 0.0f}, {0.32f, 0.04f, 0.26f}}, {0.40f, 0.37f, 0.31f});
        drawBlock({{0.0f, 0.092f, 0.02f}, {0.30f, 0.04f, 0.23f}}, {0.49f, 0.46f, 0.41f});
    } else {
        const glm::vec3 tin{0.41f, 0.407f, 0.36f};
        glColor3fv(&tin.x);
        citylab::shapes::cylinder(0.147f, 0.024f, 10);
        drawBlock({{0.09f, 0.028f, 0.025f}, {0.071f, 0.025f, 0.052f}}, {0.25f, 0.17f, 0.1f});
        if (story == 0) {
            glTranslatef(0.19f, 0.043f, 0.02f);
            glRotatef(77.0f, 0.0f, 0.0f, 1.0f);
        } else {
            glTranslatef(0.21f, 0.0f, -0.08f);
        }
        glColor3fv(&tin.x);
        citylab::shapes::cylinder(0.049f, 0.102f, 10);
    }
}

void drawSampleCell(GLuint atlas, GLuint concrete, int story) {
    const CellDressing& dressing = kDressing[story];
    for (const Block& wall : kCellWalls) drawBlock(wall, kShadowConcrete);
    if (story == 0) {
        for (const Block& wall : kCellEntrance) drawBlock(wall, kConcrete);
    } else {
        drawBlock(kUpperFront, kConcrete);
    }
    glPushAttrib(GL_ENABLE_BIT);
    glDisable(GL_LIGHTING);
    drawSampleSurfaces(concrete, dressing.tint);

    drawSlabAround(kSampleShaft, kRoomDivider, kSide, kRoomBack, kRoomFront,
                   kCeilingY, kCeilingThickness, {0.21f, 0.213f, 0.194f});
    drawSlabAround(kSampleShaft, kSampleShaft.x - kSampleShaft.halfX - 0.12f,
                   kSampleShaft.x + kSampleShaft.halfX + 0.12f,
                   kSampleShaft.z - kSampleShaft.halfZ - 0.12f,
                   kSampleShaft.z + kSampleShaft.halfZ + 0.12f,
                   kRoomFloor - 0.04f, 0.16f, {0.30f, 0.298f, 0.264f});
    drawRails(kSampleShaft, true);
    drawRoomFixtures(dressing);
    drawCellEffects(story);
    for (float side : {-1.0f, 1.0f}) {
        const ModelMatrix bedFrame;
        const float z = kBedZ + (side > 0.0f ? dressing.rightBedOffset : 0.0f);
        glTranslatef(kRoomCenter + side * kBedX, kRoomFloor, z);
        glRotatef(side < 0.0f ? 3.0f : -5.0f - 8.0f * dressing.rightBedOffset, 0.0f, 1.0f, 0.0f);
        drawBed(side > 0.0f ? 0.83f * dressing.blanket : dressing.blanket, side > 0.0f ? -7.0f : 9.0f);
    }
    drawBlock({{kRoomCenter, 2.13f, kRoomBack + 0.133f}, {0.67f, 0.40f, 0.023f}}, kCellIron);
    drawNumber(atlas, dressing.level, {kRoomCenter, 2.13f, kRoomBack + 0.147f}, 0.36f);
    if (story == 0) {
        drawNumber(atlas, dressing.level, {kRoomCenter, 3.18f, kRoomFront + 0.126f}, 0.39f);
    }

    for (float y : {0.72f, 2.73f}) {
        drawBlock({{(kRoomRight + kRearDoorRight) / 2.0f, y, kRoomBack + 0.123f},
                   {kRoomRight - kRearDoorRight, 0.013f, 0.009f}}, {0.203f, 0.205f, 0.19f});
        drawBlock({{kRoomDivider + 0.117f, y, (kRoomBack + kRoomFront) / 2.0f},
                   {0.009f, 0.013f, kRoomFront - kRoomBack}}, {0.203f, 0.205f, 0.19f});
    }
    for (float x : {kRearDoorLeft + 0.038f, kRearDoorRight - 0.038f}) {
        drawBlock({{x, kRearDoorHead / 2.0f, kRoomBack + 0.011f},
                   {0.065f, kRearDoorHead, 0.22f}}, kCellIron);
    }
    drawBlock({{(kRearDoorLeft + kRearDoorRight) / 2.0f, kRearDoorHead, kRoomBack},
               {kRearDoorRight - kRearDoorLeft, 0.067f, 0.245f}}, kCellIron);
    glPopAttrib();
}

void drawFacilityShaft() {
    glPushAttrib(GL_ENABLE_BIT);
    glDisable(GL_LIGHTING);
    drawPit(kSampleShaft, kShaftDark, kRoomFloor - 0.12f);
    drawDepthLayers(kRoomFloor, -1.0f);
    drawFoodPlatform();
    {
        const ModelMatrix upperShaft;
        glTranslatef(0.0f, kTopCell, 0.0f);
        drawShaftWalls(kSampleShaft, kCeilingY + kCeilingThickness / 2.0f, kOverheadShaftTop, kShaftDark);
        drawDepthLayers(kCeilingY, 1.0f);
    }
    glPopAttrib();
}

float miniatureBedZ(float x, int level) {
    return 0.45f - ((level + (x > 0.0f ? 3 : 0)) % 4) * 0.014f;
}

void drawMiniatureBedFront(float x, int level) {
    const float z = miniatureBedZ(x, level);
    const float shade = 0.79f + ((level + (x > 0.0f ? 5 : 0)) % 6) * 0.036f;
    const glm::vec3 color = kBedding * shade;
    glColor3fv(&color.x);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(x - 0.16f, 0.001f, z + 0.38f); glVertex3f(x + 0.16f, 0.001f, z + 0.38f);
    glVertex3f(x + 0.16f, 0.023f, z + 0.38f); glVertex3f(x - 0.16f, 0.023f, z + 0.38f);
    glEnd();
}

void miniatureBedTop(float x, float y, int level) {
    const float z = miniatureBedZ(x, level);
    const int tile = kBeddingTile + (level + (x > 0.0f ? 1 : 0)) % 2;
    const float u = ((tile % kAtlasColumns) * kTileWidth + 0.5f) / kAtlasSize;
    const float v = ((tile / kAtlasColumns) * kTileHeight + 0.5f) / kAtlasSize;
    const float du = static_cast<float>(kTileWidth - 1) / kAtlasSize;
    const float dv = static_cast<float>(kTileHeight - 1) / kAtlasSize;
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(u, v);            glVertex3f(x - 0.16f, y, z + 0.38f);
    glTexCoord2f(u + du, v);       glVertex3f(x + 0.16f, y, z + 0.38f);
    glTexCoord2f(u + du, v + dv);  glVertex3f(x + 0.16f, y, z - 0.38f);
    glTexCoord2f(u, v + dv);       glVertex3f(x - 0.16f, y, z - 0.38f);
}

void drawExposedSlabEdge(float left, float right, float front, const glm::vec3& tone) {
    constexpr float thickness = 0.015f;
    glColor3fv(&tone.x);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(left, -thickness, front); glVertex3f(right, -thickness, front);
    glVertex3f(right, 0.0f, front);      glVertex3f(left, 0.0f, front);
    glEnd();
}

void drawCutaway(GLuint atlas) {
    constexpr Opening shaft{0.0f, -0.06f, 0.30f, 0.44f};
    constexpr float footprint = 1.08f;
    constexpr float back = -0.86f;
    constexpr float front = 0.86f;
    constexpr float stackHeight = kLevelCount * kFloorPitch;

    const ModelMatrix model;
    glTranslatef(kModelX, kModelBottom, kModelZ);
    drawBlock({{0.0f, -0.09f, 0.0f}, {2.27f, 0.18f, 1.85f}}, kSteel);
    drawBlock({{0.0f, stackHeight / 2.0f, back - 0.04f}, {2.16f, stackHeight, 0.08f}}, kSteel);
    drawBlock({{footprint - 0.04f, stackHeight / 2.0f, front - 0.032f},
               {0.082f, stackHeight, 0.074f}}, kSteel);
    for (float x : {-1.13f, 1.13f}) {
        drawBlock({{x, stackHeight / 2.0f, back + 0.08f}, {0.10f, stackHeight, 0.24f}}, kBronze);
    }

    for (int level = 1; level <= kLevelCount; ++level) {
        const float y = static_cast<float>(kLevelCount - level) * kFloorPitch;
        const ModelMatrix floor;
        glTranslatef(0.0f, y, 0.0f);
        const glm::vec3 slabTone = level % 25 == 0 ? kBronze : kConcrete;
        drawFloorAround(shaft, -footprint, footprint, back, front, 0.0f, slabTone);
        drawExposedSlabEdge(-footprint, footprint, front, slabTone);
        drawMiniatureBedFront(-0.70f, level);
        drawMiniatureBedFront(0.70f, level);
    }
    if (atlas == 0) return;
    beginNumbers(atlas);
    for (int level = 1; level <= kLevelCount; ++level) {
        const float y = static_cast<float>(kLevelCount - level) * kFloorPitch;
        glNormal3f(0.0f, 0.0f, 1.0f);
        numberQuad(level, {footprint - 0.04f, y + 0.019f, front + 0.006f}, 0.033f);
        miniatureBedTop(-0.70f, y + 0.023f, level);
        miniatureBedTop(0.70f, y + 0.023f, level);
    }
    endNumbers();
}

void drawFacilityEntrance(GLuint atlas) {
    for (const Block& wall : kWalls) {
        drawBlock(wall, kConcrete);
    }
    constexpr Opening roofAperture{kSampleShaft.x, kSampleShaft.z,
                                   kSampleShaft.halfX + 0.06f, kSampleShaft.halfZ + 0.06f};
    drawSlabAround(roofAperture, kRoomDivider, kSide, kRoomBack, kRoomFront, 11.21f, 0.29f, kSteel);
    drawBlock({{kRoomCenter, kTopCell + kOverheadShaftTop, kRoomShaftZ},
               {2.66f, 0.20f, 2.90f}}, kSteel);
    drawBlock({{0.0f, 4.43f, 4.95f}, {18.0f, 0.28f, 4.5f}}, kSteel);
    drawBlock({{0.0f, 2.46f, 6.234f}, {0.72f, 0.34f, 0.082f}}, kSteel);
    drawNumber(atlas, 49, {0.0f, 2.46f, 6.278f}, 0.27f);
    drawBlock({{-2.89f, 2.21f, 5.59f}, {0.88f, 0.44f, 0.081f}}, kSteel);
    drawNumber(atlas, 333, {-2.89f, 2.21f, 5.635f}, 0.38f);
    for (float x : {-3.18f, -2.60f}) {
        drawBlock({{x, 3.37f, 5.59f}, {0.034f, 1.93f, 0.032f}}, kSteel);
    }
}

void addCellColliders(citylab::Context& ctx, const glm::vec3& origin, int story) {
    const auto add = [&](const Block& block) { addBlockCollider(ctx, origin, block, kPlanScale); };
    // Four walls continue through all three storeys. Keep the headers
    // separate so that each stair landing still has an opening.
    for (size_t i = 0; i < kCellWalls.size(); ++i) {
        Block wall = kCellWalls[i];
        if (i != 2) {
            if (story != 0) continue;
            wall.center.y *= kFacilityCells;
            wall.size.y *= kFacilityCells;
        }
        add(wall);
    }
    if (story == 0) {
        for (const Block& wall : kCellEntrance) add(wall);
    } else {
        add(kUpperFront);
    }
    forShaftSlabs(kSampleShaft, kRoomDivider, kSide, kRoomBack, kRoomFront, kRoomFloor - kCeilingThickness / 2.0f,
                  kCeilingThickness, add);
    for (const Block& rail : pitRails(kSampleShaft, true)) add(rail);
    add(kBasin);
    add({{8.43f, 0.40f, 0.52f}, {0.62f, 0.80f, 0.86f}});
    for (float side : {-1.0f, 1.0f}) {
        const float z = kBedZ + (side > 0.0f ? kDressing[story].rightBedOffset : 0.0f);
        add({{kRoomCenter + side * kBedX, 0.42f, z}, {1.07f, 0.76f, 2.20f}});
    }
}

}  // namespace

void Exhibit::init(citylab::Context& ctx, const glm::vec3& position, GLuint concrete) {
    position_ = position;
    numberAtlas_ = createNumberAtlas(ctx);
    concrete_ = concrete;
    for (const Block& wall : kWalls) {
        addBlockCollider(ctx, position_, wall, kPlanScale);
    }
    for (const Block& rail : pitRails(kModelPit)) {
        addBlockCollider(ctx, position_, rail, kPlanScale);
    }
    addServiceColliders(ctx, position_, kPlanScale);
    for (int story = 0; story < kFacilityCells; ++story) {
        addCellColliders(ctx, position_ + glm::vec3{0.0f, story * kFacilityStory, 0.0f}, story);
    }
}

void Exhibit::draw(bool detailed) const {
    const ModelMatrix exhibit;
    glTranslatef(position_.x, position_.y, position_.z);
    glScalef(kPlanScale.x, kPlanScale.y, kPlanScale.z);

    drawFloor(-kSide, kSide, kRoomFront, kFront, kRoomFloor, kPaleConcrete);
    drawFloor(-kSide, kSide, -kFront, kRoomBack, kRoomFloor, kFloorTone);
    drawFloorAround(kModelPit, -kSide, kRoomDivider, kRoomBack, kRoomFront, kRoomFloor, kPaleConcrete);
    drawFacilityEntrance(numberAtlas_);
    drawServiceAccess();
    if (!detailed) return;
    drawPit(kModelPit, kDark);
    drawRails(kModelPit);
    drawCutaway(numberAtlas_);
    drawFacilityShaft();
    for (int story = 0; story < kFacilityCells; ++story) {
        const ModelMatrix floor;
        glTranslatef(0.0f, story * kFacilityStory, 0.0f);
        drawSampleCell(numberAtlas_, concrete_, story);
    }
}

}  // namespace team07
