#include "ScrantonOffice.h"

#include <fstream>

namespace team07 {
namespace {

// The offline SketchUp export stores positions in millimetres and UVs in
// 1/4096 units. The material index lists share vertices across component faces.
bool readFloor(std::istream& input, ScrantonOffice& office) {
    unsigned vertexCount{}, boxCount{};
    std::array<unsigned, ScrantonOffice::materialCount> triangles{};
    if (!(input >> vertexCount) || vertexCount > 100000) return false;
    unsigned remaining = 100000 / 3;
    for (auto& count : triangles) {
        if (!(input >> count) || count > remaining) return false;
        remaining -= count;
    }
    if (!(input >> boxCount) || boxCount > 400) return false;

    office.vertices.resize(vertexCount);
    for (auto& v : office.vertices) {
        unsigned r, g, b;
        if (!(input >> v.position.x >> v.position.y >> v.position.z
                    >> v.texCoord.x >> v.texCoord.y >> r >> g >> b)
            || r > 255 || g > 255 || b > 255) return false;
        v.position *= 0.001f;
        v.texCoord /= 4096.0f;
        v.color = {static_cast<GLubyte>(r), static_cast<GLubyte>(g), static_cast<GLubyte>(b)};
    }
    for (unsigned group = 0; group < triangles.size(); ++group) {
        auto& indices = office.faces[group];
        indices.resize(3 * triangles[group]);
        for (auto& index : indices) {
            if (!(input >> index) || index >= vertexCount) return false;
        }
    }
    for (unsigned i = 0; i < boxCount; ++i) {
        glm::vec3 lo, hi;
        if (!(input >> lo.x >> lo.y >> lo.z >> hi.x >> hi.y >> hi.z)) return false;
        office.colliders.push_back({(lo + hi) * 0.0005f, (hi - lo) * 0.001f});
    }
    return true;
}

GLuint ceramicTiles(citylab::Context& ctx) {
    constexpr int side = 192;
    std::vector<GLubyte> pixels(side * side * 4, 255);
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            const int u = x % 48, v = y % 48;
            int value = 245 + (x / 48 * 5 + y / 48 * 3) % 9;
            if (u == 0 || v == 0) value = 169;
            else if (u == 1 || v == 1) value = 213;
            const int i = (y * side + x) * 4;
            pixels[i] = pixels[i + 1] = pixels[i + 2] = static_cast<GLubyte>(value);
        }
    }
    return ctx.createTexture(side, side, pixels.data());
}

GLuint ceilingTiles(citylab::Context& ctx) {
    constexpr int side = 192;
    std::vector<GLubyte> pixels(side * side * 4);
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            const bool seam = x % 48 < 2 || y % 96 < 2;
            const bool light = x > 50 && x < 94 && y > 3 && y < 93;
            const int grain = (x * 13 + y * 7 + (x ^ y)) % 6;
            int value = seam ? 150 : 195 + grain;
            if (light) value = y % 9 == 0 ? 217 : 246;
            const int i = (y * side + x) * 4;
            pixels[i] = static_cast<GLubyte>(value);
            pixels[i + 1] = static_cast<GLubyte>(value - 1);
            pixels[i + 2] = static_cast<GLubyte>(value - (light ? 12 : 8));
            pixels[i + 3] = 255;
        }
    }
    return ctx.createTexture(side, side, pixels.data());
}

}  // namespace

ScrantonOffice loadScrantonOffice(citylab::Context& ctx) {
    ScrantonOffice office;
    std::ifstream mesh(ctx.assetPath("assets/scranton-floor.txt"));
    if (!readFloor(mesh, office)) {
        ctx.log("Could not read the Scranton office mesh.");
        return {};
    }
    citylab::TextureOptions print;
    print.repeat = false;
    office.prints = ctx.loadTexture("assets/scranton-model-prints.jpg", print);
    office.carpet = ctx.loadTexture("assets/scranton-model-carpet.jpg");
    office.wood = ctx.loadTexture("assets/scranton-model-wood.jpg");
    office.tile = ceramicTiles(ctx);
    office.ceiling = ceilingTiles(ctx);
    return office;
}

void drawScrantonOffice(const ScrantonOffice& office) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_LIGHTING);
    const std::array<GLuint, ScrantonOffice::materialCount> textures{
        0, office.prints, office.carpet, office.wood, office.tile};
    for (unsigned group = 0; group < textures.size(); ++group) {
        if (textures[group]) {
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, textures[group]);
        } else {
            glDisable(GL_TEXTURE_2D);
        }
        glBegin(GL_TRIANGLES);
        for (unsigned index : office.faces[group]) {
            const auto& v = office.vertices[index];
            glColor3ubv(v.color.data());
            glTexCoord2fv(&v.texCoord.x);
            glVertex3fv(&v.position.x);
        }
        glEnd();
    }
    // Close the open-topped stage set at its partition height. The western
    // edge stops at the tower stairwell so the next flight has headroom.
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, office.ceiling);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0);         glVertex3f(-2.75f, 2.729f, -8.0f);
    glTexCoord2f(4.46f, 0);     glVertex3f( 8.00f, 2.729f, -8.0f);
    glTexCoord2f(4.46f, 6.67f); glVertex3f( 8.00f, 2.729f,  8.0f);
    glTexCoord2f(0, 6.67f);     glVertex3f(-2.75f, 2.729f,  8.0f);
    glEnd();
    // Exposed fascia along the stair and the landing.
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.61f, 0.60f, 0.55f);
    glBegin(GL_QUADS);
    glVertex3f(-2.75f, 2.729f, -8.0f);
    glVertex3f(-2.75f, 2.729f,  8.0f);
    glVertex3f(-2.75f, 3.15f,   8.0f);
    glVertex3f(-2.75f, 3.15f,  -8.0f);
    glEnd();
    glPopAttrib();
}

void drawScrantonEntrance(const ScrantonOffice& office, float frontWall) {
    const ModelMatrix plaque;
    glTranslatef(4.70f, 1.85f, frontWall + 0.035f);
    drawBlock({{0.0f, 0.0f, 0.0f}, {2.80f, 1.71f, 0.042f}}, {0.17f, 0.18f, 0.18f});
    if (!office.prints) return;
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, office.prints);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0025f, 0.7525f); glVertex3f(-1.36f, -0.815f, 0.022f);
    glTexCoord2f(0.2475f, 0.7525f); glVertex3f( 1.36f, -0.815f, 0.022f);
    glTexCoord2f(0.2475f, 0.9975f); glVertex3f( 1.36f,  0.815f, 0.022f);
    glTexCoord2f(0.0025f, 0.9975f); glVertex3f(-1.36f,  0.815f, 0.022f);
    glEnd();
    glPopAttrib();
}

void addScrantonColliders(citylab::Context& ctx, const ScrantonOffice& office,
                         const glm::vec3& levelOrigin) {
    for (const Block& block : office.colliders) addBlockCollider(ctx, levelOrigin, block);
}

}  // namespace team07
