#include "Facilities.h"

#include <array>
#include <citylab/Shapes.h>

#include "Geometry.h"

namespace team12 {
namespace {

constexpr float officeHeight = 3.35f;
constexpr glm::vec3 windowGlass{0.20f, 0.34f, 0.42f};
constexpr glm::vec3 glassHighlight{0.38f, 0.54f, 0.60f};
constexpr std::array<float, 2> billboardPostOffsets{-1.75f, 1.75f};
constexpr glm::vec3 billboardPostSize{0.19f, 2.64f, 0.24f};

struct ShopBox {
    glm::vec3 center;
    glm::vec3 size;
    glm::vec3 color;
};

constexpr std::array<ShopBox, 6> shopObstacles{{
    {{0, 1.95f, -4.85f}, {16, 3.70f, 0.30f}, palette::facadeWhite},
    {{-7.85f, 1.95f, 0}, {0.30f, 3.70f, 9.40f}, palette::facadeWhite},
    {{7.85f, 1.95f, 0}, {0.30f, 3.70f, 9.40f}, palette::facadeWhite},
    {{-4.65f, 1.95f, 4.42f}, {6.70f, 3.70f, 0.25f}, palette::steel},
    {{4.65f, 1.95f, 4.42f}, {6.70f, 3.70f, 0.25f}, palette::steel},
    {{0, 0.65f, -2.95f}, {5.4f, 1.10f, 0.90f}, palette::facadeRed},
}};

void drawSignFace(glm::vec3 position, glm::vec2 size, float yawDegrees, GLuint texture) {
    if (texture == 0) return;

    const ScopedMatrix sign;
    glTranslatef(position.x, position.y, position.z);
    glRotatef(yawDegrees, 0.0f, 1.0f, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glBindTexture(GL_TEXTURE_2D, texture);
    glColor3f(1.0f, 1.0f, 1.0f);
    citylab::shapes::plane(size.x, size.y);
    glPopAttrib();
}

void drawTicketOffice(const Footprint& office, GLuint sign) {
    const ScopedMatrix booth;
    glTranslatef(office.center.x, 0.0f, office.center.y);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);  // Windows face the gate path.
    const float scale = office.size.x / ticketOfficeSize.x;
    glScalef(scale, scale, scale);

    drawBox({0,0.09f,0}, {5.2f,0.18f,3.4f}, palette::concrete);
    drawBox({0,1.58f,-1.59f}, {5.2f,2.80f,0.22f}, palette::facadeWhite);
    for (const float x : {-2.49f, 2.49f}) {
        drawBox({x,1.58f,-0.01f}, {0.22f,2.80f,2.94f}, palette::facadeWhite);
    }

    // Break the storefront wall at the two recessed sales windows.
    drawBox({0,0.58f,1.58f}, {5.2f,0.80f,0.24f}, palette::facadeRed);
    drawBox({0,2.55f,1.58f}, {5.2f,0.86f,0.24f}, palette::facadeRed);
    for (const float x : {-2.43f, 0.0f, 2.43f}) {
        drawBox({x,1.55f,1.58f}, {0.34f,1.14f,0.24f}, palette::facadeRed);
    }
    for (const float x : {-1.215f, 1.215f}) {
        drawBox({x,1.55f,1.53f}, {2.09f,1.14f,0.14f}, palette::steel);
        drawBox({x,1.57f,1.61f}, {1.91f,0.96f,0.04f}, windowGlass);
        drawBox({x,1.93f,1.634f}, {1.87f,0.05f,0.01f}, glassHighlight);
        drawBox({x,1.14f,1.641f}, {0.58f,0.13f,0.018f}, palette::steel);
        drawBox({x,0.99f,1.69f}, {2.13f,0.12f,0.42f}, palette::facadeWhite);
    }

    drawBox({0,1.29f,-1.72f}, {1.17f,2.22f,0.10f}, palette::steel);
    drawBox({0,1.26f,-1.78f}, {1.00f,2.10f,0.04f}, palette::facadeRed);
    drawBox({0.36f,1.12f,-1.82f}, {0.14f,0.05f,0.07f}, palette::facadeWhite);

    drawBox({0,3.05f,0.30f}, {5.55f,0.16f,4.27f}, palette::steel);
    drawBox({0,3.24f,0.30f}, {5.55f,0.22f,4.27f}, palette::facadeRed);
    constexpr glm::vec2 signSize{2.25f, 0.5625f};
    drawSignFace({0,2.68f,1.705f}, signSize, 0.0f, sign);
    drawSignFace({2.605f,2.60f,0}, signSize, 90.0f, sign);
}

void drawEntranceBillboard(const Footprint& billboard, GLuint texture) {
    constexpr float panelY = 3.62f;
    constexpr float panelWidth = 5.4f;
    constexpr float imageAspect = 893.0f / 531.0f;
    constexpr glm::vec2 panelSize{panelWidth, panelWidth / imageAspect};

    const ScopedMatrix frame;
    glTranslatef(billboard.center.x, 0.0f, billboard.center.y);
    const float scale = billboard.size.x / entranceBillboardSize.x;
    glScalef(scale, scale, scale);
    for (const float x : billboardPostOffsets) {
        drawBox({x,0.11f,0}, {0.58f,0.22f,entranceBillboardSize.y}, palette::concrete);
        drawBox({x,0.22f + billboardPostSize.y * 0.5f,0}, billboardPostSize, palette::steel);
    }
    drawBox({0,panelY,0}, {entranceBillboardSize.x,panelSize.y + 0.20f,0.22f}, palette::steel);
    drawBox({0,panelY,0.11f}, {panelSize.x,panelSize.y,0.02f}, palette::facadeRed);
    drawSignFace({0,panelY,0.122f}, panelSize, 0.0f, texture);
}

void drawJersey(float x, float y, glm::vec3 fabric, glm::vec3 trim) {
    const ScopedMatrix jersey;
    glTranslatef(x, y, 4.73f);
    glNormal3f(0, 0, 1);
    glColor3f(fabric.r, fabric.g, fabric.b);
    glBegin(GL_QUADS);
    glVertex3f(-0.35f, -0.56f, 0); glVertex3f(0.35f, -0.56f, 0);
    glVertex3f(0.35f, 0.56f, 0); glVertex3f(-0.35f, 0.56f, 0);
    glVertex3f(-0.66f, 0.15f, 0); glVertex3f(-0.35f, 0.24f, 0);
    glVertex3f(-0.35f, 0.56f, 0); glVertex3f(-0.74f, 0.39f, 0);
    glVertex3f(0.35f, 0.24f, 0); glVertex3f(0.66f, 0.15f, 0);
    glVertex3f(0.74f, 0.39f, 0); glVertex3f(0.35f, 0.56f, 0);
    glEnd();
    drawBox({0, 0.13f, 0.012f}, {0.70f, 0.09f, 0.015f}, trim);
    drawBox({-0.18f, 0.34f, 0.012f}, {0.10f, 0.10f, 0.015f}, trim);
    glColor3f(palette::steel.r, palette::steel.g, palette::steel.b);
    glBegin(GL_TRIANGLES);
    glVertex3f(0, 0.40f, 0.02f);
    glVertex3f(0.15f, 0.56f, 0.02f);
    glVertex3f(-0.15f, 0.56f, 0.02f);
    glEnd();
}

void drawFanShop(const Footprint& shop, GLuint sign) {
    const ScopedMatrix storefront;
    glTranslatef(shop.center.x, 0, shop.center.y);
    const float scale = shop.size.x / fanShopSize.x;
    glScalef(scale, scale, scale);

    drawBox({0, 0.06f, 0}, {16, 0.12f, 10}, palette::concrete);
    for (const auto& box : shopObstacles) drawBox(box.center, box.size, box.color);
    drawBox({0, 3.95f, 0}, {16.4f, 0.30f, 10.4f}, palette::steel);
    drawBox({0, 4.15f, 0}, {16.4f, 0.12f, 10.4f}, palette::facadeWhite);
    drawBox({0, 3.50f, 4.92f}, {16, 0.78f, 0.42f}, palette::facadeRed);
    drawSignFace({0, 3.52f, 5.14f}, {4.8f, 0.62f}, 0, sign);
    drawBox({0, 3.03f, 5.14f}, {16.4f, 0.16f, 0.84f}, palette::facadeWhite);

    for (const float x : {-4.65f, 4.65f}) {
        drawBox({x, 0.54f, 4.87f}, {6.70f, 0.85f, 0.26f}, palette::facadeRed);
        drawBox({x, 1.08f, 4.75f}, {6.70f, 0.12f, 0.50f}, palette::facadeWhite);
    }
    for (const float x : {-7.88f, -1.42f, 1.42f, 7.88f}) {
        drawBox({x, 2.03f, 4.88f}, {0.24f, 1.85f, 0.25f}, palette::facadeWhite);
    }
    drawJersey(-6.55f, 2.02f, palette::facadeRed, palette::facadeWhite);
    drawJersey(-4.65f, 2.02f, palette::facadeWhite, palette::facadeRed);
    drawJersey(-2.75f, 2.02f, windowGlass, palette::facadeWhite);

    drawBox({4.65f, 2.64f, 4.73f}, {4.10f, 0.33f, 0.06f}, palette::facadeRed);
    for (const float x : {2.82f, 3.05f, 6.25f, 6.48f}) {
        drawBox({x, 2.64f, 4.77f}, {0.10f, 0.33f, 0.025f}, palette::facadeWhite);
    }
    drawBox({4.65f, 1.63f, 4.73f}, {4.45f, 0.09f, 0.43f}, palette::facadeWhite);
    for (const float x : {3.15f, 4.65f}) {
        drawBox({x, 1.82f, 4.74f}, {0.56f, 0.28f, 0.29f}, palette::facadeRed);
        drawBox({x, 1.71f, 4.90f}, {0.68f, 0.06f, 0.20f}, palette::steel);
    }
    {
        const ScopedMatrix ball;
        glTranslatef(6.15f, 1.92f, 4.72f);
        glColor3f(0.90f, 0.89f, 0.86f);
        citylab::shapes::sphere(0.24f, 10, 6);
    }
    drawBox({0, 1.24f, -2.95f}, {5.6f, 0.10f, 1.05f}, palette::facadeWhite);
}

void drawParking(const Footprint& parking) {
    constexpr glm::vec3 asphalt{0.27f, 0.29f, 0.32f};
    constexpr float stallWidth = 3.0f;
    constexpr float stallDepth = 5.0f;
    constexpr int stallsPerRow = 6;
    const float scale = parking.size.x / 24.0f;
    drawPad(parking, 0.12f, asphalt);
    for (const float side : {-1.0f, 1.0f}) {
        const float rowZ = parking.center.y + side * (parking.size.y * 0.5f - 3.0f * scale);
        for (int line = 0; line <= stallsPerRow; ++line) {
            const float x = parking.center.x + (line - stallsPerRow * 0.5f) * stallWidth * scale;
            drawPad({{x, rowZ}, glm::vec2{0.14f, stallDepth} * scale}, 0.14f, palette::facadeWhite);
        }
        drawPad({{parking.center.x, rowZ + side * stallDepth * 0.5f * scale},
                 glm::vec2{stallsPerRow * stallWidth, 0.14f} * scale}, 0.15f, palette::facadeWhite);
    }
}

}  // namespace

StadiumFacilities makeFacilities(const StadiumLayout& layout, citylab::Context& ctx) {
    const auto& office = layout.ticketOffice;
    const auto half = office.size * 0.5f;
    const float scale = office.size.x / ticketOfficeSize.x;
    ctx.addCollider({office.center.x - half.x, 0.0f, office.center.y - half.y},
                    {office.center.x + half.x, officeHeight * scale, office.center.y + half.y});
    const auto& billboard = layout.entranceBillboard;
    const float billboardScale = billboard.size.x / entranceBillboardSize.x;
    const auto postHalf = billboardPostSize * (0.5f * billboardScale);
    for (const float x : billboardPostOffsets) {
        const float postX = billboard.center.x + x * billboardScale;
        ctx.addCollider({postX - postHalf.x, 0.0f, billboard.center.y - postHalf.z},
                        {postX + postHalf.x, (0.22f + billboardPostSize.y) * billboardScale,
                         billboard.center.y + postHalf.z});
    }
    const auto& shop = layout.fanShop;
    const float shopScale = shop.size.x / fanShopSize.x;
    const glm::vec3 shopOrigin{shop.center.x, 0, shop.center.y};
    for (const auto& box : shopObstacles) {
        ctx.addCollider(shopOrigin + (box.center - box.size * 0.5f) * shopScale,
                        shopOrigin + (box.center + box.size * 0.5f) * shopScale);
    }
    const citylab::TextureOptions signOptions{false, true, false};
    return {ctx.loadTexture("assets/ticket-office-sign.png", signOptions),
            ctx.loadTexture("assets/shahr-farsh-billboard.png", signOptions),
            ctx.loadTexture("assets/fan-shop-sign.png", signOptions)};
}

void drawFacilities(const StadiumLayout& layout, const StadiumFacilities& facilities) {
    drawParking(layout.parking);
    drawFanShop(layout.fanShop, facilities.fanShopSign);
    drawTicketOffice(layout.ticketOffice, facilities.ticketOfficeSign);
    drawEntranceBillboard(layout.entranceBillboard, facilities.entranceBillboardImage);
}

}  // namespace team12
