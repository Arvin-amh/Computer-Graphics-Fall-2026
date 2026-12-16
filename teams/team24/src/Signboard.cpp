#include "Signboard.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <vector>

#include "PrisonTypes.h"

namespace team24 {
namespace {

using namespace citylab;

// 5x7 bitmap glyphs for uppercase letters, digits, hyphen, and space (row 0 = top).
struct Glyph5x7 {
    char ch;
    unsigned char rows[7];
};

constexpr Glyph5x7 kFont5x7[] = {
    {' ', {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {'-', {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00}},
    {'A', {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'B', {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}},
    {'C', {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}},
    {'D', {0x1C, 0x12, 0x11, 0x11, 0x11, 0x12, 0x1C}},
    {'E', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}},
    {'F', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10}},
    {'G', {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E}},
    {'H', {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'I', {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}},
    {'K', {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11}},
    {'L', {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F}},
    {'M', {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11}},
    {'N', {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11}},
    {'O', {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}},
    {'P', {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10}},
    {'R', {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11}},
    {'S', {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E}},
    {'T', {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}},
    {'U', {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}},
    {'V', {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04}},
    {'W', {0x11, 0x11, 0x11, 0x15, 0x15, 0x1B, 0x11}},
    {'X', {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11}},
    {'Y', {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04}},
    {'Z', {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F}},
    {'0', {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}},
    {'1', {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}},
    {'2', {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F}},
    {'3', {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E}},
    {'4', {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}},
    {'5', {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E}},
};

const Glyph5x7& lookupGlyph(char ch) {
    const char up = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    for (const Glyph5x7& g : kFont5x7) {
        if (g.ch == up) return g;
    }
    return kFont5x7[0];
}

void setPixel(std::vector<unsigned char>& rgba, int texW, int texH, int x, int yTop, const unsigned char c[3]) {
    if (x < 0 || x >= texW || yTop < 0 || yTop >= texH) return;
    // Flip Y vertically so OpenGL v = 0 maps to the bottom of the signboard.
    const int y = texH - 1 - yTop;
    const size_t idx = (static_cast<size_t>(y) * texW + static_cast<size_t>(x)) * 4u;
    rgba[idx + 0] = c[0];
    rgba[idx + 1] = c[1];
    rgba[idx + 2] = c[2];
    rgba[idx + 3] = 255;
}

}  // namespace

unsigned int createSignTexture(Context& ctx, const char* text, const unsigned char bgColor[3],
                               const unsigned char borderColor[3], const unsigned char textColor[3]) {
    constexpr int kTexW = 512;
    constexpr int kTexH = 128;
    std::vector<unsigned char> rgba(static_cast<size_t>(kTexW) * kTexH * 4u);

    for (int y = 0; y < kTexH; ++y) {
        for (int x = 0; x < kTexW; ++x) {
            const bool isBorder = (x < 6 || x >= kTexW - 6 || y < 6 || y >= kTexH - 6);
            setPixel(rgba, kTexW, kTexH, x, y, isBorder ? borderColor : bgColor);
        }
    }

    const int len = static_cast<int>(std::strlen(text));
    if (len > 0) {
        // Fit all characters cleanly within the bordered inner area with generous padding.
        const int maxUsableW = kTexW - 64;
        const int cellUnitsPerChar = 6;  // 5 glyph cols + 1 spacing col
        const int totalUnits = len * cellUnitsPerChar - 1;
        const int scale = std::clamp(std::min(maxUsableW / std::max(1, totalUnits), (kTexH - 40) / 7), 3, 11);

        const int textPixelW = totalUnits * scale;
        const int textPixelH = 7 * scale;
        const int startX = (kTexW - textPixelW) / 2;
        const int startY = (kTexH - textPixelH) / 2;
        const unsigned char shadowColor[3] = {12, 14, 18};

        for (int i = 0; i < len; ++i) {
            const Glyph5x7& glyph = lookupGlyph(text[i]);
            const int gx0 = startX + i * cellUnitsPerChar * scale;
            for (int row = 0; row < 7; ++row) {
                for (int col = 0; col < 5; ++col) {
                    if ((glyph.rows[row] & (1 << (4 - col))) == 0) continue;
                    const int px0 = gx0 + col * scale;
                    const int py0 = startY + row * scale;
                    // Subtle drop shadow + solid glyph fill.
                    for (int dy = 0; dy < scale; ++dy) {
                        for (int dx = 0; dx < scale; ++dx) {
                            setPixel(rgba, kTexW, kTexH, px0 + dx + 2, py0 + dy + 2, shadowColor);
                        }
                    }
                    for (int dy = 0; dy < scale; ++dy) {
                        for (int dx = 0; dx < scale; ++dx) {
                            setPixel(rgba, kTexW, kTexH, px0 + dx, py0 + dy, textColor);
                        }
                    }
                }
            }
        }
    }

    TextureOptions opts;
    opts.repeat = false;
    opts.mipmaps = true;
    opts.nearest = false;
    return ctx.createTexture(kTexW, kTexH, rgba.data(), opts);
}

void drawRooftopSign(unsigned int signTexture, float width, float height, float legHeight) {
    // 1. Two steel mounting posts anchoring the sign cleanly onto the roof/parapet.
    glColor3fv(palette::kSteelDark);
    const float legSpanX = width * 0.36f;
    for (const float sx : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(sx * legSpanX, (legHeight + height * 0.4f) * 0.5f, -0.02f);
        glScalef(0.16f, legHeight + height * 0.4f, 0.16f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // 2. Signboard structural steel backing box.
    const float boardCenterY = legHeight + height * 0.5f;
    glColor3fv(palette::kIronPicket);
    glPushMatrix();
    glTranslatef(0.0f, boardCenterY, 0.0f);
    glScalef(width, height, 0.14f);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    if (signTexture == 0) return;

    // 3. Textured front (+z) and back (-z) signboard faces.
    const float hw = width * 0.5f - 0.04f;
    const float hh = height * 0.5f - 0.04f;
    const float y0 = boardCenterY - hh;
    const float y1 = boardCenterY + hh;

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, signTexture);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    // Front (+z)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-hw, y0, 0.075f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(hw, y0, 0.075f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(hw, y1, 0.075f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-hw, y1, 0.075f);
    // Back (-z)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(hw, y0, -0.075f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-hw, y0, -0.075f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-hw, y1, -0.075f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(hw, y1, -0.075f);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

}  // namespace team24
