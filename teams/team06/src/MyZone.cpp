#include "GalleryGeometry.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <string_view>
#include <stdexcept>

namespace team06 {
namespace {

using namespace citylab;
using namespace palette;

constexpr Placement kHall{{0.0f, 0.0f, -25.0f}};
constexpr Placement kPrintRoom{{-25.5f, 0.0f, 5.0f}};
constexpr Placement kRibbonCourt{{0.0f, 0.0f, 24.0f}};
constexpr Vec kLeftDoor{-2.0f, 0.18f, 12.2f};
constexpr Vec kRightDoor{2.0f, 0.18f, 12.2f};

constexpr float kPath = 0.036f;
constexpr float kTerrace = 0.060f;
constexpr float kFloor = 0.18f;
constexpr float kDoorSwing = 65.0f;

// Geometry uses the OpenGL stack. Only init needs the matching CPU transforms
// to register plot-local collision boxes with the city.
class Colliders {
public:
    explicit Colliders(Context* context) : context_(context) {}

    Colliders inside(const Placement& pose) const {
        Colliders child = *this;
        if (context_) {
            child.transform_ = glm::translate(transform_, pose.position);
            child.transform_ = glm::rotate(child.transform_, glm::radians(pose.yaw), Vec{0, 1, 0});
            child.transform_ = glm::scale(child.transform_, pose.scale);
        }
        return child;
    }

    void box(const Vec& center, const Vec& size) const {
        if (!context_) return;
        const Vec half = size * 0.5f;
        const Vec world = Vec(transform_ * glm::vec4(center, 1.0f));
        const Vec extent = glm::abs(Vec(transform_[0])) * half.x
            + glm::abs(Vec(transform_[1])) * half.y + glm::abs(Vec(transform_[2])) * half.z;
        context_->addCollider(world - extent, world + extent);
    }

private:
    Context* context_;
    glm::mat4 transform_{1.0f};
};

void solid(const Colliders& colliders, const Vec& center, const Vec& size, const Vec& rgb) {
    block(center, size, rgb);
    colliders.box(center, size);
}

void pavers(float x, float z, float width, float depth, int columns, int rows) {
    const float w = width / columns;
    const float d = depth / rows;
    surface(x, kPath, z, width, depth, sand * 0.84f);
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            const float shade = 0.84f + 0.029f * ((column * 7 + row * 3) % 5);
            surface(x - width * 0.5f + (column + 0.5f) * w, kPath + 0.008f,
                    z - depth * 0.5f + (row + 0.5f) * d, w - 0.042f, d - 0.042f, sand * shade);
        }
    }
}

void grounds(const PlotInfo& plot) {
    surface(0, 0, 0, plot.width, plot.depth, olive * 0.78f);
    const int columns = static_cast<int>(std::ceil(plot.width / 9.5f));
    const int rows = static_cast<int>(std::ceil(plot.depth / 9.5f));
    const float cellWidth = plot.width / columns;
    const float cellDepth = plot.depth / rows;
    for (int i = 0; i < columns; ++i) {
        for (int j = 0; j < rows; ++j) {
            const float x = (i + 0.5f) * cellWidth - plot.width * 0.5f;
            const float z = (j + 0.5f) * cellDepth - plot.depth * 0.5f;
            surface(x, 0.009f, z, cellWidth - 0.10f, cellDepth - 0.10f,
                    olive * (0.87f + 0.047f * ((i * 5 + j * 7) % 6)));
        }
    }

    // The forecourt is continuous. Cross-paths connect the two pavilions
    // and a second loop reaches the rear gardens around the hall.
    pavers(0, 13, 33.5f, 66.0f, 13, 26);
    for (const float side : {-1.0f, 1.0f}) {
        pavers(26.67f * side, 16.0f, 19.84f, 8.0f, 7, 3);
        pavers(34.5f * side, -13.325f, 4.2f, 50.65f, 2, 20);
        surface(15.6f * side, 0.054f, 13.0f, 0.13f, 65.8f, bronze);
        for (int panel = 0; panel < 13; ++panel) {
            MatrixFrame inlay;
            glTranslatef(side * 14.75f, 0.055f, 43.4f - panel * 4.6f);
            glRotatef(side * 45.0f, 0, 1, 0);
            surface(0, 0, 0, 0.74f, 0.74f, panel % 3 == 0 ? clay : teal);
            surface(0, 0.004f, 0, 0.43f, 0.43f, porcelain);
        }
    }
    pavers(0.0f, -41.0f, 73.2f, 4.7f, 30, 2);
    pavers(0.0f, -45.35f, 13.6f, 4.0f, 6, 2);

    const float front = plot.depth * 0.5f;
    surface(0, 0.052f, (front + 42.0f) * 0.5f, plot.gateWidth - 0.4f, front - 42.0f, limestone);
    for (const float side : {-1.0f, 1.0f}) {
        surface(side * (plot.gateWidth * 0.5f - 0.32f), 0.062f, (front + 41.5f) * 0.5f,
                0.12f, front - 41.5f, bronze);
    }
}

void wordmark() {
    // Letter centerlines use metres in the sign's local XY plane.
    const auto stroke = [](float x0, float y0, float x1, float y1) {
        beam({x0, y0, 0.0f}, {x1, y1, 0.0f}, 0.13f, 0.08f, porcelain);
    };
    stroke(-2.20f, -0.55f, -2.20f, 0.55f);
    stroke(-2.20f, 0.52f, -1.47f, 0.52f);
    stroke(-2.20f, 0.03f, -1.60f, 0.03f);
    stroke(-1.03f, -0.35f, -1.03f, 0.35f);
    stroke(-1.03f, 0.35f, -0.78f, 0.55f);
    stroke(-0.78f, 0.55f, -0.43f, 0.55f);
    stroke(-0.43f, 0.55f, -0.21f, 0.35f);
    stroke(-0.21f, 0.35f, -0.21f, -0.35f);
    stroke(-0.21f, -0.35f, -0.43f, -0.55f);
    stroke(-0.43f, -0.55f, -0.78f, -0.55f);
    stroke(-0.78f, -0.55f, -1.03f, -0.35f);
    stroke(0.26f, 0.55f, 0.26f, -0.52f);
    stroke(0.26f, -0.52f, 0.93f, -0.52f);
    stroke(1.41f, -0.53f, 1.41f, 0.53f);
    stroke(1.41f, 0.53f, 1.84f, 0.53f);
    stroke(1.84f, 0.53f, 2.19f, 0.23f);
    stroke(2.19f, 0.23f, 2.19f, -0.23f);
    stroke(2.19f, -0.23f, 1.84f, -0.53f);
    stroke(1.84f, -0.53f, 1.41f, -0.53f);
    MatrixFrame emblem;
    glTranslatef(2.69f, -0.34f, 0.0f);
    glRotatef(45.0f, 0, 0, 1);
    block({}, {0.28f, 0.28f, 0.08f}, amber);
}

void display(const Placement& pose, int edition) {
    MatrixFrame frame;
    pose.apply();
    artwork(edition);
}

void openDoor(const Vec& center, float hingeX, float degrees) {
    MatrixFrame leaf;
    glTranslatef(center.x, center.y, center.z);
    // The hinge is on the outer jamb in the door leaf's local coordinates.
    glTranslatef(hingeX, 0.0f, 0.0f);                // T(p)
    glRotatef(degrees, 0.0f, 1.0f, 0.0f);           // R
    glTranslatef(-hingeX, 0.0f, 0.0f);              // T(-p)
    galleryDoor();
}

void hallRoof() {
    MatrixFrame roof;
    glTranslatef(0, 8.35f, -0.65f);
    for (int bay = 0; bay < 3; ++bay) {
        // Hall -> roof assembly -> roof bay -> roof leaf and 14 clerestory mullions.
        MatrixFrame roofBay;
        glTranslatef((bay - 1) * 18.0f, 0, 0);
        {
            MatrixFrame leaf;
            glScalef(17.7f, 3.25f, 24.8f);
            foldedRoof(bay == 0 ? clay : teal);
        }
        block({8.90f, 1.42f, 0}, {0.32f, 2.74f, 24.8f}, ink);
        block({9.08f, 1.42f, 0}, {0.12f, 2.30f, 24.2f}, glaze);
        for (int mullion = 0; mullion < 14; ++mullion) {
            block({9.17f, 1.42f, (mullion - 6.5f) * 1.78f}, {0.15f, 2.48f, 0.13f}, teal);
        }
        block({8.86f, 3.09f, 0}, {0.45f, 0.19f, 25.2f}, bronze);
        block({0.0f, 0.12f, 12.48f}, {17.86f, 0.17f, 0.18f}, bronze);
    }
}

void surrealInterior(const Colliders& hall, const InteriorImages& images) {
    constexpr float floor = kFloor + 0.026f;
    const Vec charcoal{0.035f,0.028f,0.032f};
    surface(-15.8f,floor-0.002f,0,21.7f,23.5f,charcoal);
    {
        MatrixFrame carpet;
        glTranslatef(-15.8f,floor,0);
        chevronFloor(21.7f,23.5f);
    }
    {
        MatrixFrame rear;
        glTranslatef(-15.8f,kFloor,-11.78f);
        velvetCurtain(21.7f,6.65f);
    }
    {
        MatrixFrame side;
        glTranslatef(-26.48f,kFloor,0.05f);
        glRotatef(90,0,1,0);
        velvetCurtain(23.6f,8.0f);
    }
    constexpr std::array<Placement,3> chairs{{
        {{-25.0f,kFloor,-6.4f},90,Vec{1.45f}},
        {{-18.7f,kFloor,-10.15f},0,Vec{1.45f}},
        {{-15.9f,kFloor,-10.15f},0,Vec{1.45f}}
    }};
    for(const auto& pose : chairs) {
        MatrixFrame chair;
        pose.apply();
        loungeChair();
        hall.inside(pose).box({0,0.70f,0},{1.68f,1.4f,1.4f});
    }
    {
        constexpr Placement pose{{-22.1f,kFloor,-6.6f},0,Vec{1.2f}};
        MatrixFrame table;
        pose.apply();
        loungeTable();
        hall.inside(pose).box({0,0.37f,0},{1.23f,0.74f,1.03f});
    }
    solid(hall,{-11.6f,kFloor+0.29f,-10.45f},{1.9f,0.58f,1.6f},porcelain);
    {
        MatrixFrame statue;
        glTranslatef(-11.6f,kFloor+0.58f,-10.45f);
        glRotatef(-12,0,1,0);
        glScalef(1.38f,1.38f,1.38f);
        figureSculpture();
        hall.box({-11.6f,2.1f,-10.45f},{1.7f,3.8f,1.5f});
    }
    {
        MatrixFrame tree;
        glTranslatef(-18.4f,kFloor,5.6f);
        glRotatef(-12,0,1,0);
        uncannyTree();
        hall.box({-18.4f,kFloor+2.6f,5.6f},{0.7f,5.2f,0.7f});
    }
    {
        MatrixFrame opening;
        glTranslatef(-16.5f,3.9f,11.88f);
        glRotatef(180,0,1,0);
        wallVortex();
    }
    {
        MatrixFrame portrait;
        glTranslatef(0,3.4f,-12.06f);
        framedImage(images.lynch,4.1f*657.0f/1024.0f,4.1f);
    }
    {
        MatrixFrame illusion;
        glTranslatef(15.7f,floor+0.002f,8.4f);
        narrowingGallery();
    }
    facetedCeiling();
    solid(hall,{0,kFloor+0.08f,-6.0f},{3.5f,0.16f,1.25f},ink);
    hall.box({0,kFloor+2.0f,-6.0f},{3.5f,4.0f,0.65f});
    // Short overlapping boxes follow the tapered walls and low ceiling.
    for(int i=0;i<24;++i) {
        const float t=(i+0.5f)/24.0f, halfWidth=9.2f-7.2f*t;
        const float roof=5.8f-2.6f*t-1.2f*std::sin(glm::pi<float>()*t);
        hall.box({15.7f-halfWidth,3.3f,8.4f-17*t},{0.90f,6.4f,17.0f/24+0.02f});
        hall.box({15.7f+(10.95f-halfWidth)*0.5f,floor+roof+0.3f,8.4f-17*t},
                 {10.95f+halfWidth,0.60f,17.0f/24+0.02f});
    }
    hall.box({5.95f,3.4f,-1.57f},{0.35f,6.4f,21.14f});
    hall.box({5.95f,3.4f,11.64f},{0.35f,6.4f,0.48f});
    hall.box({5.95f,4.95f,10.2f},{0.35f,3.3f,2.4f});
    hall.box({6.225f,3.4f,8.32f},{0.90f,6.4f,0.18f});
    hall.box({16.55f,3.4f,-9.15f},{21.55f,6.4f,0.25f});
    hall.box({20.175f,1.65f,-8.95f},{3.6f,3.0f,0.20f});
}

void exhibitionHall(const Colliders& site, const InteriorImages& images = {}) {
    MatrixFrame hall;
    kHall.apply();
    const Colliders walls = site.inside(kHall);

    solid(walls, {0, kFloor * 0.5f, 0.85f}, {55.4f, kFloor, 29.6f}, limestone);
    solid(walls, {0, 4.2f, -12.4f}, {54.5f, 8.4f, 0.52f}, sand);
    for (const float side : {-1.0f, 1.0f}) {
        solid(walls,{side*26.95f,4.2f,-0.15f},{0.52f,8.4f,24.5f},limestone);
        if(side>0) {
            solid(walls, {15.0f, 2.27f, 12.15f}, {24.0f, 4.55f, 0.54f}, limestone);
            block({15.0f, 1.98f, 12.43f}, {22.7f, 2.9f, 0.07f}, glaze);
        } else {
            // Four solids surround the recessed opening instead of filling it.
            walls.box({-23.15f,4.2f,12.15f},{7.7f,8.4f,0.54f});
            walls.box({-8.35f,4.2f,12.15f},{10.7f,8.4f,0.54f});
            walls.box({-16.5f,0.55f,12.15f},{5.6f,1.1f,0.54f});
            walls.box({-16.5f,7.55f,12.15f},{5.6f,1.7f,0.54f});
        }

        for (int panel = 0; panel < 11; ++panel) {
            const float x = side * (6.05f + 1.81f * panel);
            if(side<0 && std::abs(x+16.5f)<3.3f) continue;
            const float y = 2.20f + 0.27f * std::sin(panel * 0.53f);
            block({x, y, 12.73f}, {0.19f, 3.8f, 0.52f}, panel % 3 == 0 ? amber : bronze);
        }
        for (int pier = 0; pier < 3; ++pier) {
            const float x = side * (5.2f + pier * 9.0f);
            solid(walls, {x, 2.62f, 14.9f}, {0.35f, 4.88f, 0.38f}, ink);
        }
    }
    // The canopy has a clear slot above the physical vortex recess.
    for(const auto& span : {glm::vec2{-27.5f,-19.4f},glm::vec2{-13.6f,27.5f}}) {
        const float middle=(span.x+span.y)*0.5f, width=span.y-span.x;
        block({middle,5.05f,13.66f},{width,0.39f,4.68f},porcelain);
        block({middle,4.89f,15.95f},{width,0.13f,0.12f},bronze);
    }
    block({13.5f,6.54f,12.16f},{27.0f,2.98f,0.65f},limestone);
    block({-1.5f,6.54f,12.16f},{3.0f,2.98f,0.65f},limestone);
    block({0, 8.14f, 12.18f}, {55.3f, 0.34f, 0.85f}, porcelain);
    for (int pane = -13; pane <= 13; ++pane) {
        if (std::abs(pane) < 3) continue;
        if(std::abs(pane*1.94f+16.5f)<3.3f) continue;
        block({pane * 1.94f, 6.60f, 12.52f}, {1.67f, 2.47f, 0.16f}, pane % 3 == 0 ? glaze : ink);
    }
    {
        MatrixFrame sign;
        glTranslatef(0, 6.56f, 12.58f);
        wordmark();
    }
    block({0, 3.55f, 12.19f}, {6.0f, 1.47f, 0.64f}, ink);
    block({0, 2.94f, 12.56f}, {6.0f, 0.095f, 0.11f}, bronze);
    openDoor(kLeftDoor, -1.0f, -kDoorSwing);
    openDoor(kRightDoor, 1.0f, kDoorSwing);

    // Narrow strips of AABBs follow each open leaf while leaving the entry clear.
    const float swing = glm::radians(kDoorSwing);
    for (const float side : {-1.0f, 1.0f}) {
        for (int i = 0; i < 6; ++i) {
            const float distance = (i + 0.5f) / 3.0f;
            walls.box({side * (3.0f - distance * std::cos(swing)), 1.48f,
                       kLeftDoor.z + distance * std::sin(swing)},
                      {0.30f, 2.60f, 0.41f});
        }
    }
    hallRoof();

    surface(0, kFloor + 0.007f, -0.1f, 52.6f, 23.65f, sand);
    surface(0, kFloor + 0.010f, -0.1f, 9.1f, 23.65f, limestone);
    for (int row = -3; row <= 3; ++row) {
        surface(0, kFloor + 0.017f, row * 3.2f, 52.5f, 0.045f, bronze);
    }
    surrealInterior(walls, images);
    for (const float side : {-1.0f, 1.0f}) {
        const Placement rest{{side * 3.2f, kFloor, -8.80f}, 180.0f, Vec{1.12f}};
        MatrixFrame bench;
        rest.apply();
        seat();
        walls.inside(rest).box({0, 0.30f, 0}, {2.72f, 0.58f, 0.72f});
    }
}

void pavilionCanopy(const Vec& accent, float skew) {
    MatrixFrame canopy;
    // Column-major Sxz: x' = x + skew*z, y' = y, z' = z.
    const GLfloat shear[16] = {1, 0, 0, 0, 0, 1, 0, 0, skew, 0, 1, 0, 0, 0, 0, 1};
    glMultMatrixf(shear);
    block({0, 4.68f, 8.47f}, {17.7f, 0.32f, 3.26f}, accent);
    block({0, 4.86f, 8.47f}, {17.7f, 0.075f, 3.26f}, porcelain);
    for (int rafter = -5; rafter <= 5; ++rafter) {
        block({rafter * 1.56f, 4.47f, 8.47f}, {0.11f, 0.13f, 3.25f}, bronze);
    }
}

// Each pair of digits is a stroke between nodes of a three-by-three grid.
std::string_view glyph(char letter) {
    switch (letter) {
        case 'P': return "06022553";
        case 'R': return "0602255348";
        case 'I': return "021768";
        case 'N': return "060828";
        case 'T': return "0217";
        case 'C': return "200668";
        case 'L': return "0668";
        case 'A': return "60022835";
        case 'Y': return "042447";
        default: return {};
    }
}

void label(const Vec& center, std::string_view word) {
    MatrixFrame sign;
    glTranslatef(center.x, center.y, center.z);
    constexpr float spacing = 0.72f;
    for (std::size_t i = 0; i < word.size(); ++i) {
        const float start = spacing * (static_cast<float>(i) - 0.5f * (word.size() - 1));
        const auto node = [start](char digit) {
            const int index = digit - '0';
            return Vec{start + (index % 3 - 1) * 0.24f, (1 - index / 3) * 0.36f, 0.0f};
        };
        const auto strokes = glyph(word[i]);
        for (std::size_t j = 0; j < strokes.size(); j += 2) {
            beam(node(strokes[j]), node(strokes[j + 1]), 0.074f, 0.06f, porcelain);
        }
    }
}

void roller(const Vec& start, float radius, float width, const Vec& tint) {
    MatrixFrame axis;
    glTranslatef(start.x, start.y, start.z);
    glRotatef(-90.0f, 0, 0, 1);
    color(tint);
    shapes::cylinder(radius, width, 12);
}

void press(const Colliders& room) {
    constexpr float z = -0.65f;
    const Vec machine{0.16f, 0.24f, 0.31f};
    solid(room, {0, 0.31f, z}, {4.55f, 0.26f, 3.60f}, sand);
    solid(room, {0, 1.05f, z}, {3.12f, 0.14f, 3.02f}, machine);
    for (const float side : {-1.0f, 1.0f}) {
        const float x = side * 1.51f;
        solid(room, {x, 0.72f, z}, {0.39f, 0.57f, 2.2f}, ink);
        solid(room, {x, 1.66f, z}, {0.31f, 1.37f, 0.79f}, machine);
        block({x, 2.39f, z}, {0.50f, 0.17f, 0.96f}, machine);
        block({x, 2.56f, z}, {0.28f, 0.20f, 0.30f}, bronze);
    }
    block({0, 1.15f, z + 0.66f}, {2.65f, 0.065f, 1.51f}, sand);
    block({0, 1.198f, z + 0.85f}, {1.26f, 0.028f, 0.90f}, porcelain);
    block({0, 1.215f, z + 0.87f}, {0.81f, 0.014f, 0.53f}, machine);
    roller({-1.49f, 1.67f, z}, 0.34f, 2.98f, bronze);
    roller({1.49f, 1.67f, z}, 0.14f, 0.73f, ink);
    room.box({2.25f, 1.67f, z}, {0.21f, 1.67f, 1.67f});
    MatrixFrame wheel;
    glTranslatef(2.25f, 1.67f, z);
    glRotatef(90.0f, 0, 0, 1);
    color(ink);
    shapes::torus(0.79f, 0.065f, 16, 5);
    for (int spoke = 0; spoke < 6; ++spoke) {
        MatrixFrame radial;
        glRotatef(60.0f * spoke + 12.0f, 0, 1, 0);
        block({0, 0, 0.40f}, {0.069f, 0.085f, 0.76f}, machine);
    }
}

void proofSheet(int edition) {
    const Vec pigment = edition % 2 == 0 ? ink : clay;
    block({}, {1.25f, 1.58f, 0.045f}, porcelain);
    for (const float x : {-0.47f, 0.47f}) {
        block({x, 0.77f, 0.032f}, {0.10f, 0.16f, 0.06f}, bronze);
    }
    if (edition % 3 == 0) {
        MatrixFrame stamp;
        glTranslatef(0.01f, 0.03f, 0.030f);
        glRotatef(90.0f, 1, 0, 0);
        color(pigment);
        shapes::disk(0.47f, 18);
        color(porcelain);
        glTranslatef(0.14f, 0.006f, -0.13f);
        shapes::disk(0.29f, 16);
    } else {
        for (int line = 0; line < 5; ++line) {
            const float y = (line - 2) * 0.20f;
            const float crest = edition % 3 == 1 ? 0.125f : -0.145f;
            beam({-0.47f, y, 0.032f}, {-0.04f, y + crest, 0.032f}, 0.062f, 0.024f, pigment);
            beam({-0.04f, y + crest, 0.032f}, {0.46f, y - crest * 0.45f, 0.032f}, 0.062f, 0.024f, pigment);
        }
    }
}

void printRoom(const Colliders& site) {
    constexpr float canopySkew = 0.23f;
    constexpr float postDepth = 9.2f;
    MatrixFrame building;
    kPrintRoom.apply();
    const Colliders room = site.inside(kPrintRoom);
    solid(room, {0, kFloor * 0.5f, 1.0f}, {18.0f, kFloor, 18.2f}, limestone);
    solid(room, {0, 2.4f, -7.1f}, {17.34f, 4.7f, 0.40f}, clay);
    for (const float side : {-1.0f, 1.0f}) {
        solid(room, {side * 8.48f, 2.4f, 0}, {0.42f, 4.7f, 14.65f}, clay);
    }
    // Place the posts in the sheared awning's frame, outside the entry lane.
    for (const float base : {-8.5f, 6.0f}) {
        solid(room, {base + canopySkew * postDepth, 2.33f, postDepth}, {0.24f, 4.30f, 0.24f}, ink);
    }

    // The side entry keeps the printing press visible through the wide front opening.
    solid(room, {-7.36f, 2.33f, 7.18f}, {2.66f, 4.30f, 0.42f}, clay);
    solid(room, {3.55f, 0.76f, 7.18f}, {10.24f, 1.16f, 0.42f}, clay);
    solid(room, {3.55f, 4.02f, 7.18f}, {10.24f, 1.02f, 0.42f}, clay);
    block({-3.84f, 3.86f, 7.36f}, {4.65f, 1.02f, 0.40f}, ink);
    label({-3.84f, 3.86f, 7.60f}, "PRINT");
    for (const float jamb : {-6.0f, -1.7f}) {
        solid(room, {jamb, 2.06f, 7.18f}, {0.22f, 3.76f, 0.54f}, sand);
    }
    block({3.55f, 1.38f, 7.24f}, {10.20f, 0.15f, 0.60f}, bronze);
    for (int mullion = 0; mullion < 7; ++mullion) {
        const float x = -1.48f + 1.68f * mullion;
        solid(room, {x, 2.44f, 7.17f}, {0.117f, 2.19f, 0.22f}, ink);
    }
    block({0, 4.62f, -0.12f}, {17.62f, 0.30f, 15.08f}, porcelain);
    for (int fin = 0; fin < 11; ++fin) {
        block({(fin - 5) * 1.48f, 4.92f + 0.045f * (fin % 3), 0.0f},
              {0.39f, 0.37f, 14.7f}, clay);
    }
    pavilionCanopy(clay, canopySkew);

    surface(0, kFloor + 0.008f, 0, 16.5f, 13.5f, Vec{0.52f, 0.48f, 0.42f});
    for (int seam = -5; seam <= 5; ++seam) {
        surface(seam * 1.49f, kFloor + 0.016f, 0, 0.027f, 13.45f, sand);
    }
    press(room);
    for (const float x : {-6.73f, 6.73f}) {
        solid(room, {x, 1.83f, -5.2f}, {0.14f, 3.3f, 0.16f}, ink);
    }
    block({0, 3.10f, -5.2f}, {13.45f, 0.081f, 0.092f}, ink);
    for (int sheet = 0; sheet < 7; ++sheet) {
        MatrixFrame paper;
        glTranslatef((sheet - 3) * 1.77f, 2.30f, -5.18f);
        glRotatef(static_cast<float>(sheet % 3 - 1) * 3.0f, 0, 0, 1);
        proofSheet(sheet);
    }

    solid(room, {-5.6f, 0.61f, -0.18f}, {0.9f, 0.87f, 2.14f}, ink);
    block({-5.6f, 1.08f, -0.18f}, {1.22f, 0.12f, 2.47f}, bronze);
    for (int proof = 0; proof < 3; ++proof) {
        MatrixFrame sample;
        glTranslatef(-5.61f, 1.20f, -0.78f + proof * 0.61f);
        glRotatef((proof - 1) * 18.0f, 0, 1, 0);
        glRotatef(-90.0f, 1, 0, 0);
        glScalef(0.50f, 0.36f, 0.50f);
        proofSheet(proof + 1);
    }
}

void backroomsWall(const Colliders& site, const InteriorImages& images,
                   const Vec& center, const Vec& size) {
    texturedBlock(center,size,images.wallpaper,0.8f);
    site.box(center,size);
    block({center.x,kFloor+0.055f,center.z},{size.x+0.025f,0.11f,size.z+0.025f},
          {0.48f,0.40f,0.20f});
}

void fluorescent(float x,float y,float z,float width,float depth) {
    block({x,y+0.035f,z},{width+0.08f,0.07f,depth+0.08f},{0.48f,0.46f,0.30f});
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    surface(x,y-0.007f,z,width,depth,{0.96f,1.0f,0.80f});
    glPopAttrib();
}

void backrooms(const Colliders& site, const InteriorImages& images) {
    constexpr float height=2.85f, wallY=kFloor+height*0.5f;
    texturedBlock({25.6f,kFloor*0.5f,17.5f},{18.4f,kFloor,43.0f},images.carpet,1.6f);
    site.box({25.6f,kFloor*0.5f,17.5f},{18.4f,kFloor,43.0f});
    texturedBlock({25.6f,3.15f,17.5f},{18.6f,0.24f,43.2f},images.ceiling,1.0f/1.1f);
    site.box({25.6f,3.15f,17.5f},{18.6f,0.24f,43.2f});
    const auto wall = [&](const Vec& center,const Vec& size) {
        backroomsWall(site,images,center,size);
    };
    wall({16.4f,wallY,17.5f},{0.24f,height,43.0f});
    wall({34.8f,wallY,17.5f},{0.24f,height,43.0f});
    wall({25.6f,wallY,-4.0f},{18.4f,height,0.24f});
    wall({19.275f,wallY,39.0f},{5.75f,height,0.24f});
    wall({29.675f,wallY,39.0f},{10.25f,height,0.24f});
    wall({23.35f,2.9f,39.0f},{2.4f,0.62f,0.24f});
    for(float x : {22.10f,24.60f})
        block({x,1.46f,39.15f},{0.10f,2.58f,0.08f},{0.72f,0.60f,0.32f});
    block({23.35f,2.81f,39.15f},{2.60f,0.12f,0.08f},{0.72f,0.60f,0.32f});
    block({23.35f,3.02f,39.65f},{4.0f,0.12f,1.5f},sand);
    pavers(24.0f,40.8f,15.0f,3.1f,6,2);

    // A deterministic spanning tree makes every maze cell reachable.
    constexpr int columns=4,rows=9,cells=columns*rows;
    std::array<unsigned char,cells> passages{};
    std::array<bool,cells> visited{};
    std::array<int,cells> stack{};
    constexpr std::array<int,4> dx{0,1,0,-1}, dz{-1,0,1,0};
    unsigned seed=6026;
    int top=0;
    stack[0]=3;
    visited[3]=true;
    while(top>=0) {
        const int cell=stack[top],x=cell%columns,z=cell/columns;
        seed=seed*1664525u+1013904223u;
        const int first=static_cast<int>((seed>>16)%4);
        bool advanced=false;
        for(int trial=0;trial<4;++trial) {
            const int d=(first+trial)%4, nx=x+dx[d], nz=z+dz[d];
            if(nx<0 || nx>=columns || nz<0 || nz>=rows) continue;
            const int next=nz*columns+nx;
            if(visited[next]) continue;
            passages[cell]|=static_cast<unsigned char>(1u<<d);
            passages[next]|=static_cast<unsigned char>(1u<<((d+2)%4));
            visited[next]=true;
            stack[++top]=next;
            advanced=true;
            break;
        }
        if(!advanced) --top;
    }
    constexpr float cellWidth=4.5f,cellDepth=42.6f/rows;
    for(int row=0;row<rows;++row) for(int column=0;column<columns;++column) {
        const int cell=row*columns+column;
        const float x=16.6f+(column+0.5f)*cellWidth;
        const float z=-3.8f+(row+0.5f)*cellDepth;
        if(column+1<columns && !(passages[cell]&(1u<<1)))
            wall({x+cellWidth*0.5f,wallY,z},{0.22f,height,cellDepth+0.22f});
        if(row+1<rows && !(passages[cell]&(1u<<2)))
            wall({x,wallY,z+cellDepth*0.5f},{cellWidth+0.22f,height,0.22f});
        if(cell!=7 && cell!=19 && cell!=30)
            fluorescent(x+(row%2 ? 0.40f : -0.35f),3.025f,z,1.20f,0.58f);
    }
}

void ribbonCourt(const Colliders& site) {
    MatrixFrame court;
    kRibbonCourt.apply();
    const Colliders plinth = site.inside(kRibbonCourt);

    medallion(0, 0.066f, 0, 12.3f, sand, 56);
    medallion(0, 0.072f, 0, 12.16f, porcelain, 56);
    medallion(0, 0.078f, 0, 11.83f, bronze, 56);
    medallion(0, 0.084f, 0, 11.74f, limestone * 0.91f, 56);
    for (int spoke = 0; spoke < 12; ++spoke) {
        MatrixFrame grout;
        glRotatef(spoke * 30.0f, 0, 1, 0);
        surface(0, 0.089f, 8.12f, 0.085f, 7.14f, bronze);
    }

    solid(plinth, {0, 0.26f, 0}, {12.3f, 0.35f, 4.95f}, ink);
    solid(plinth, {0, 0.52f, 0}, {11.8f, 0.23f, 4.48f}, limestone);
    block({0, 0.66f, 0}, {11.6f, 0.055f, 4.29f}, bronze);
    block({0, 0.37f, 2.49f}, {2.0f, 0.21f, 0.063f}, bronze);
    block({0, 0.37f, 2.53f}, {1.65f, 0.04f, 0.036f}, ink);
    for (const float side : {-1.0f, 1.0f}) {
        block({side * 1.9f, 0.96f, 0.11f}, {0.49f, 0.58f, 0.90f}, ink);
    }
    MatrixFrame sculpture;
    glTranslatef(0.0f, 0.82f, 0.0f);
    glRotatef(-12.0f, 0, 1, 0);
    ribbon();
}

void mosaicCourt(const Colliders& site) {
    constexpr Placement pose{{-25.7f, 0.0f, 30.8f}};
    constexpr float deck = 0.16f;
    surface(-18.0f, 0.049f, pose.position.z, 2.6f, 4.4f, sand);
    MatrixFrame terrace;
    pose.apply();
    const Colliders court = site.inside(pose);
    solid(court, {0, deck * 0.5f, 0}, {13.0f, deck, 15.0f}, limestone);
    surface(0, deck + 0.008f, 0, 11.25f, 12.72f, clay * 0.86f);
    surface(0, deck + 0.014f, 0, 11.03f, 12.50f, sand);
    for (int row = -4; row <= 4; ++row) {
        for (int column = -4; column <= 4; ++column) {
            const float x = column * 1.18f;
            const float z = row * 1.31f;
            surface(x, deck + 0.024f, z, 1.13f, 1.26f,
                    (row + column) % 2 == 0 ? limestone * 0.94f : porcelain);
            if (x * x + z * z < 21.0f) continue;
            MatrixFrame tile;
            glTranslatef(x, deck + 0.030f, z);
            glRotatef(45.0f, 0, 1, 0);
            surface(0, 0, 0, 0.39f, 0.39f, (row + column) % 2 == 0 ? bronze : clay);
        }
    }

    medallion(0, deck + 0.037f, 0, 4.51f, bronze, 32);
    medallion(0, deck + 0.044f, 0, 4.36f, ink, 32);
    glBegin(GL_TRIANGLES);
    glNormal3f(0, 1, 0);
    for (int ray = 0; ray < 8; ++ray) {
        const float angle = glm::radians(45.0f * ray);
        const auto point = [](float a, float radius) {
            glVertex3f(radius * std::cos(a), deck + 0.054f, -radius * std::sin(a));
        };
        color(ray % 2 == 0 ? clay : glaze);
        point(angle, 0);
        point(angle - 0.3927f, 2.15f);
        point(angle, 4.12f);
        color(ray % 2 == 0 ? amber : limestone);
        point(angle, 0);
        point(angle, 4.12f);
        point(angle + 0.3927f, 2.15f);
    }
    glEnd();
    medallion(0, deck + 0.063f, 0, 0.65f, porcelain, 8);
    medallion(0, deck + 0.071f, 0, 0.42f, bronze, 8);

    for (float z : {-6.04f, 6.04f}) {
        const Placement seatPose{{-3.72f, deck, z}, z < 0 ? 0.0f : 180.0f, Vec{1.10f}};
        MatrixFrame bench;
        seatPose.apply();
        seat();
        court.inside(seatPose).box({0, 0.30f, 0}, {2.72f, 0.58f, 0.72f});
    }
}

void outdoorExhibits(const Colliders& site) {
    constexpr std::array<Placement, 6> displays{{
        {{-12.9f, 0.06f, 35.0f}, 17, {1.17f, 1.10f, 1}},
        {{12.9f, 0.06f, 35.0f}, -17, {1.17f, 1.10f, 1}},
        {{-12.9f, 0.06f, 12.0f}, 32, {1, 1, 1}},
        {{12.9f, 0.06f, 12.0f}, -32, {1, 1, 1}},
        {{-10.2f, 0.06f, -1.0f}, 11, {1.06f, 1.0f, 1}},
        {{10.2f, 0.06f, -1.0f}, -11, {1.06f, 1.0f, 1}},
    }};
    for (std::size_t i = 0; i < displays.size(); ++i) {
        MatrixFrame frame;
        displays[i].apply();
        const Colliders stand = site.inside(displays[i]);
        solid(stand, {0, 0.53f, -0.14f}, {2.33f, 1.06f, 0.43f}, teal);
        block({0, 1.22f, -0.14f}, {2.32f, 1.71f, 0.30f}, ink);
        display({{0, 1.44f, 0.025f}, 0, Vec{0.98f}}, static_cast<int>(i % 4));
        block({0.70f, 0.49f, 0.084f}, {0.34f, 0.13f, 0.027f}, amber);
    }
}

void furniture(const PlotInfo& plot, const Colliders& site) {
    constexpr std::array<Placement, 8> seats{{
        {{-15.0f, kTerrace, 28.7f}, 70, Vec{1.0f}}, {{15.0f, kTerrace, 28.7f}, -70, Vec{1.0f}},
        {{-19.4f, kTerrace, 18.8f}, 0, Vec{1.08f}}, {{19.4f, kTerrace, 18.8f}, 0, Vec{1.08f}},
        {{-18.9f, kTerrace, -5.1f}, 14, Vec{1.12f}}, {{18.9f, kTerrace, -5.1f}, -14, Vec{1.12f}},
        {{-12.1f, kTerrace, -43.2f}, 170, Vec{1.15f}}, {{12.1f, kTerrace, -43.2f}, 190, Vec{1.15f}},
    }};
    for (const Placement& pose : seats) {
        if(pose.position.x>17.0f && pose.position.z>15.0f) continue;
        MatrixFrame frame;
        pose.apply();
        seat();
        site.inside(pose).box({0, 0.30f, 0}, {2.72f, 0.58f, 0.72f});
    }
    for (const float side : {-1.0f, 1.0f}) {
        for (int row = 0; row < 7; ++row) {
            const float z = plot.depth * 0.5f - 4.3f - row * 8.3f;
            const float x = side * (row < 2 ? 6.30f : 16.10f);
            const Placement pose{{x, 0.055f, z}, side * row * 12.0f, {1, 1.0f + 0.14f * (row % 3), 1}};
            MatrixFrame frame;
            pose.apply();
            bollard();
            site.inside(pose).box({0, 0.41f, 0}, {0.26f, 0.82f, 0.26f});
        }
    }
}

void gardens(const PlotInfo& plot, const Colliders& site) {
    const float edge = std::min(plot.width * 0.5f - 4.4f, 35.6f);
    struct TreeBed {
        float inset;
        float z;
    };
    constexpr std::array<TreeBed, 6> treeBeds{{
        {0.0f, 41.7f}, {0.0f, 22.33f}, {0.0f, -5.55f},
        {9.7f, -6.8f},  // Lawn between the hall terrace and the pavilions.
        {0.0f, -31.3f}, {10.0f, -45.8f},
    }};
    for (const float side : {-1.0f, 1.0f}) {
        for (std::size_t i = 0; i < treeBeds.size(); ++i) {
            if(side>0 && (i==0 || i==1 || i==2 || i==4)) continue;
            const float x = side * (edge - treeBeds[i].inset);
            const float z = treeBeds[i].z;
            const float skew = side * (13.0f + 24.0f * static_cast<float>(i));
            solid(site, {x, 0.24f, z}, {5.2f, 0.48f, 4.1f}, i % 2 ? limestone : clay);
            surface(x, 0.487f, z, 4.93f, 3.83f, olive * 0.75f);
            for (const float plant : {-1.15f, 1.15f}) {
                const bool taller = plant * side > 0;
                // One tree per bed leaves rendering time for the indoor installations.
                if (!taller) continue;
                const float scale = (taller ? 1.0f : 0.89f) - 0.04f * (i % 3);
                const Placement pose{{x + plant, 0.49f, z + 0.26f * plant}, skew + 41.0f * plant,
                                     Vec{scale}};
                medallion(pose.position.x, 0.489f, pose.position.z, 0.51f * scale,
                          {0.34f, 0.28f, 0.19f}, 12);
                MatrixFrame tree;
                pose.apply();
                const auto foliage = taller == (i % 2 == 0) ? Foliage::Copper : Foliage::Sage;
                gardenTree(foliage, taller ? 0.88f : -0.72f);
            }
        }
        constexpr std::array<glm::vec2, 6> beds{{
            {9.0f, 44.0f}, {19.8f, 44.9f}, {30.6f, 45.8f},
            {24.7f, 39.9f}, {29.0f, 21.25f}, {14.9f, -45.5f},
        }};
        for (const auto& bed : beds) {
            if(side>0 && bed.y>18.0f && bed.y<42.0f) continue;
            const float x = side * bed.x;
            const float z = bed.y;
            solid(site, {x, 0.18f, z}, {5.8f, 0.36f, 2.3f}, clay);
            surface(x, 0.366f, z, 5.54f, 2.03f, olive * 0.78f);
            for (int blade = 0; blade < 9; ++blade) {
                MatrixFrame grass;
                glTranslatef(x + (blade - 4) * 0.54f, 0.36f, z + (blade % 2 ? 0.32f : -0.29f));
                glRotatef(static_cast<float>(blade * 41), 0, 1, 0);
                glRotatef(17.0f, 0, 0, 1);
                color(blade % 3 == 0 ? amber : olive);
                shapes::cone(0.12f, 0.54f + 0.12f * (blade % 3), 4);
            }
        }
    }
}

GLuint makeBackroomsTexture(Context& context, int kind) {
    constexpr int size=128;
    std::array<unsigned char,size*size*4> pixels{};
    const Vec base = kind==0 ? Vec{0.69f,0.61f,0.31f}
        : kind==1 ? Vec{0.47f,0.41f,0.24f} : Vec{0.72f,0.69f,0.49f};
    for(int y=0;y<size;++y) for(int x=0;x<size;++x) {
        unsigned hash=static_cast<unsigned>(x*73856093u)^static_cast<unsigned>(y*19349663u);
        hash=(hash^(hash>>13))*1274126177u;
        float shade=0.93f+static_cast<float>(hash%101)/1000;
        if(kind==0) {
            const float diamond=std::abs((x%32)-16)/16.0f+std::abs((y%64)-32)/32.0f;
            if(std::abs(diamond-0.86f)<0.09f) shade*=0.84f;
            if(x%16<2) shade*=0.97f;
        } else if(kind==1) {
            shade+=0.06f*std::sin(x*0.14f)*std::cos(y*0.11f);
        } else if(x%64<2 || y%64<2) shade*=0.68f;
        const std::size_t index=static_cast<std::size_t>((y*size+x)*4);
        for(int channel=0;channel<3;++channel)
            pixels[index+channel]=static_cast<unsigned char>(std::clamp(base[channel]*shade,0.0f,1.0f)*255);
        pixels[index+3]=255;
    }
    return context.createTexture(size,size,pixels.data());
}

void drawSite(const PlotInfo& plot, Context* context, const InteriorImages& images = {}) {
    const Colliders colliders(context);
    grounds(plot);
    exhibitionHall(colliders, images);
    printRoom(colliders);
    backrooms(colliders, images);
    ribbonCourt(colliders);
    mosaicCourt(colliders);
    outdoorExhibits(colliders);
    furniture(plot, colliders);
    gardens(plot, colliders);
}

}  // namespace

class FoldGallery final : public Zone {
public:
    ~FoldGallery() override {
        if (scenery_) glDeleteLists(scenery_, 1);
        if (images_.lynch) glDeleteTextures(1, &images_.lynch);
        if (images_.wallpaper) glDeleteTextures(1, &images_.wallpaper);
        if (images_.carpet) glDeleteTextures(1, &images_.carpet);
        if (images_.ceiling) glDeleteTextures(1, &images_.ceiling);
        if (images_.mirror) glDeleteTextures(1, &images_.mirror);
    }

    void init(Context& context) override {
        TextureOptions options;
        options.repeat = false;
        images_.lynch = context.loadTexture("assets/david-lynch.png", options);
        images_.wallpaper = makeBackroomsTexture(context,0);
        images_.carpet = makeBackroomsTexture(context,1);
        images_.ceiling = makeBackroomsTexture(context,2);
        images_.mirror = makeMirrorMap(context,images_.lynch);
        if (!images_.lynch || !images_.wallpaper || !images_.carpet || !images_.ceiling || !images_.mirror)
            throw std::runtime_error("An interior texture could not be created or loaded");
        scenery_ = glGenLists(1);
        if (scenery_) glNewList(scenery_, GL_COMPILE);
        drawSite(context.plot(), &context, images_);
        if (scenery_) glEndList();
    }

    void draw(const Context& context) const override {
        if (scenery_) glCallList(scenery_);
        else drawSite(context.plot(), nullptr, images_);
        MatrixFrame sculpture;
        kHall.apply();
        constexpr Vec location{0,kFloor+0.16f,-6.0f};
        glTranslatef(location.x,location.y,location.z);
        mirrorSculpture(images_.mirror,context.frame().cameraPosition-kHall.position-location);
    }

private:
    GLuint scenery_ = 0;
    InteriorImages images_;
};

}  // namespace team06

CITYLAB_REGISTER_ZONE(team06::FoldGallery);
