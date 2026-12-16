#include "CustomShapes.h"

#include "common/Drawing.h"

#include <citylab/CityLab.h>

#include <algorithm>
#include <cmath>

namespace team03::customShapes {

namespace {

constexpr int PageSegments = 4;

constexpr float PageThickness = 0.12f;

constexpr float PageXs[] = {0.0f, 0.25f, 0.50f, 0.75f, 1.0f};

// More pronounced page curvature.
constexpr float PageHeights[] = {0.12f, 0.16f, 0.28f, 0.46f, 0.66f};

constexpr Color PageLineColor{0.36f, 0.32f, 0.25f};

constexpr int PageLineCount = 5;

constexpr float PageLineWidth = 0.014f;
constexpr float PageLineOffset = 0.008f;

// Calculate the outward unit normal of a face.
Vec3 calculateNormal(const Vec3& a, const Vec3& b, const Vec3& c) {
    const Vec3 u{b.x - a.x, b.y - a.y, b.z - a.z};

    const Vec3 v{c.x - a.x, c.y - a.y, c.z - a.z};

    const Vec3 n{u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x};

    const float length = std::sqrt(n.x * n.x + n.y * n.y + n.z * n.z);

    return {n.x / length, n.y / length, n.z / length};
}

void emitVertex(const Vec3& vertex) {
    glVertex3f(vertex.x, vertex.y, vertex.z);
}

// Draw a quadrilateral using CCW vertices.
void drawQuad(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d) {
    const Vec3 normal = calculateNormal(a, b, c);

    glNormal3f(normal.x, normal.y, normal.z);

    glBegin(GL_QUADS);

    emitVertex(a);
    emitVertex(b);
    emitVertex(c);
    emitVertex(d);

    glEnd();
}

// Draw a triangle using CCW vertices.
void drawTriangle(const Vec3& a, const Vec3& b, const Vec3& c) {
    const Vec3 normal = calculateNormal(a, b, c);

    glNormal3f(normal.x, normal.y, normal.z);

    glBegin(GL_TRIANGLES);

    emitVertex(a);
    emitVertex(b);
    emitVertex(c);

    glEnd();
}

// Calculate the height at a point within a page segment.
float interpolateHeight(int segment, float x) {
    const float x0 = PageXs[segment];
    const float x1 = PageXs[segment + 1];

    const float y0 = PageHeights[segment];
    const float y1 = PageHeights[segment + 1];

    const float t = (x - x0) / (x1 - x0);

    return y0 + t * (y1 - y0);
}

}  // namespace

void drawCurvedPage() {
    constexpr float frontZ = 0.5f;
    constexpr float backZ = -0.5f;

    for (int i = 0; i < PageSegments; ++i) {
        const float x0 = PageXs[i];
        const float x1 = PageXs[i + 1];

        const float y0 = PageHeights[i];
        const float y1 = PageHeights[i + 1];

        const float bottom0 = y0 - PageThickness;

        const float bottom1 = y1 - PageThickness;

        // Top surface.
        drawQuad({x0, y0, frontZ}, {x1, y1, frontZ}, {x1, y1, backZ}, {x0, y0, backZ});

        // Bottom surface.
        drawQuad({x0, bottom0, backZ}, {x1, bottom1, backZ}, {x1, bottom1, frontZ}, {x0, bottom0, frontZ});

        // Front surface.
        drawQuad({x0, bottom0, frontZ}, {x1, bottom1, frontZ}, {x1, y1, frontZ}, {x0, y0, frontZ});

        // Back surface.
        drawQuad({x1, bottom1, backZ}, {x0, bottom0, backZ}, {x0, y0, backZ}, {x1, y1, backZ});
    }

    // Close the left end.
    const float leftTop = PageHeights[0];

    const float leftBottom = leftTop - PageThickness;

    drawQuad({0.0f, leftBottom, backZ}, {0.0f, leftBottom, frontZ}, {0.0f, leftTop, frontZ}, {0.0f, leftTop, backZ});

    // Close the right end.
    const float rightTop = PageHeights[PageSegments];

    const float rightBottom = rightTop - PageThickness;

    drawQuad({1.0f, rightBottom, frontZ}, {1.0f, rightBottom, backZ}, {1.0f, rightTop, backZ},
             {1.0f, rightTop, frontZ});
}

void drawPageLines() {
    drawing::setColor(PageLineColor);

    for (int line = 0; line < PageLineCount; ++line) {
        const float z = -0.32f + line * 0.16f;

        const float lineStart = 0.16f;

        const float lineEnd = line == PageLineCount - 1 ? 0.67f : 0.84f;

        for (int segment = 0; segment < PageSegments; ++segment) {
            const float x0 = std::max(lineStart, PageXs[segment]);

            const float x1 = std::min(lineEnd, PageXs[segment + 1]);

            if (x0 >= x1) {
                continue;
            }

            const float y0 = interpolateHeight(segment, x0) + PageLineOffset;

            const float y1 = interpolateHeight(segment, x1) + PageLineOffset;

            const float halfLineWidth = PageLineWidth / 2.0f;

            // Follow the curvature of the page.
            drawQuad({x0, y0, z + halfLineWidth}, {x1, y1, z + halfLineWidth}, {x1, y1, z - halfLineWidth},
                     {x0, y0, z - halfLineWidth});
        }
    }
}

void drawRoofPrism(const Color& slopeColor, const Color& verticalColor, const Color& endColor) {
    const Vec3 a{0.0f, 0.0f, 0.5f};
    const Vec3 b{1.0f, 0.0f, 0.5f};
    const Vec3 c{1.0f, 1.0f, 0.5f};

    const Vec3 d{0.0f, 0.0f, -0.5f};
    const Vec3 e{1.0f, 0.0f, -0.5f};
    const Vec3 f{1.0f, 1.0f, -0.5f};

    // Front and back triangular faces.
    drawing::setColor(endColor);

    drawTriangle(a, b, c);
    drawTriangle(d, f, e);

    // Bottom face.
    drawQuad(d, e, b, a);

    // Vertical face.
    drawing::setColor(verticalColor);

    drawQuad(b, e, f, c);

    // Sloped upper face.
    drawing::setColor(slopeColor);

    drawQuad(a, c, f, d);
}

}  // namespace team03::customShapes
