#include "Bookshelf.h"

#include "common/Drawing.h"

#include <citylab/CityLab.h>

namespace team03 {

namespace {

// ============================================================
// Bookshelf dimensions and materials
// ============================================================

constexpr float SideThickness = 0.08f;
constexpr float ShelfThickness = 0.07f;
constexpr float BackThickness = 0.04f;

constexpr int BooksPerGroup = 6;

constexpr float BookWidths[] = {0.065f, 0.080f, 0.055f, 0.090f, 0.075f, 0.070f};

constexpr float GroupSpacing = 0.12f;

constexpr Color PaperColor{0.91f, 0.88f, 0.79f};

// ============================================================
// Drawing helpers
// ============================================================

void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform{};

    transform.position = position;
    transform.scale = dimensions;

    drawing::drawBox(transform, color);
}

void drawQuad(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d, const Vec3& normal, const Color& color) {
    drawing::setColor(color);

    glNormal3f(normal.x, normal.y, normal.z);

    glBegin(GL_QUADS);

    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glVertex3f(c.x, c.y, c.z);
    glVertex3f(d.x, d.y, d.z);

    glEnd();
}

Color getBookColor(const BookshelfPalette& palette, int index) {
    const Color bookColors[] = {palette.bookColorA, palette.bookColorB, palette.bookColorC, palette.bookColorD};

    return bookColors[index % 4];
}

// ============================================================
// Optimized bookshelf book groups
// ============================================================

// Draw only the normally visible surfaces of adjacent books.
//
// The individual book spines remain visible.
// The top and both ends are shared.
//
// Bottom and rear faces are omitted because the books
// are placed inside a shelf with a bottom and a back panel.
//
// This is decorative bookshelf geometry, not a standalone
// closed custom shape.
void drawBookGroup(float left, float height, float depth, float z, int count, int colorOffset,
                   const BookshelfPalette& palette) {
    float totalWidth = 0.0f;

    for (int i = 0; i < count; ++i) {
        totalWidth += BookWidths[i];
    }

    const float right = left + totalWidth;

    const float front = z + depth / 2.0f;
    const float back = z - depth / 2.0f;

    float x = left;

    // 1. Individual colored book spines.
    for (int i = 0; i < count; ++i) {
        const float nextX = x + BookWidths[i];

        drawQuad({x, 0.0f, front}, {nextX, 0.0f, front}, {nextX, height, front}, {x, height, front}, {0.0f, 0.0f, 1.0f},
                 getBookColor(palette, colorOffset + i));

        x = nextX;
    }

    // 2. Shared top surface.
    drawQuad({left, height, front}, {right, height, front}, {right, height, back}, {left, height, back},
             {0.0f, 1.0f, 0.0f}, PaperColor);

    // 3. Left end of the book group.
    drawQuad({left, 0.0f, back}, {left, 0.0f, front}, {left, height, front}, {left, height, back}, {-1.0f, 0.0f, 0.0f},
             getBookColor(palette, colorOffset));

    // 4. Right end of the book group.
    drawQuad({right, 0.0f, front}, {right, 0.0f, back}, {right, height, back}, {right, height, front},
             {1.0f, 0.0f, 0.0f}, getBookColor(palette, colorOffset + count - 1));

    // Hidden bottom and rear faces are not submitted.
}

// ============================================================
// Book rows
// ============================================================

void drawBookRow(float left, float right, float y, float z, float maxHeight, float depth,
                 const BookshelfPalette& palette) {
    glPushMatrix();

    // Local shelf coordinate system.
    glTranslatef(0.0f, y, 0.0f);

    float x = left;
    int groupIndex = 0;

    while (x < right) {
        int count = 0;
        float groupWidth = 0.0f;

        // Determine how many books fit in the group.
        for (int i = 0; i < BooksPerGroup; ++i) {
            const float nextWidth = groupWidth + BookWidths[i];

            if (x + nextWidth > right) {
                break;
            }

            groupWidth = nextWidth;
            ++count;
        }

        if (count == 0) {
            break;
        }

        // Height variation between book groups.
        const float height = maxHeight - 0.025f * (groupIndex % 3);

        drawBookGroup(x, height, depth, z, count, groupIndex, palette);

        x += groupWidth + GroupSpacing;

        ++groupIndex;
    }

    glPopMatrix();
}

// Front-facing picture books on children's shelves.
//
// These books remain closed boxes because they are
// placed on the exposed upper surface of the shelf.
void drawDisplayedBooks(float left, float right, float y, float z, const BookshelfPalette& palette) {
    constexpr float CoverWidth = 0.22f;
    constexpr float CoverHeight = 0.30f;
    constexpr float CoverDepth = 0.045f;
    constexpr float Spacing = 0.24f;

    float x = left;
    int index = 0;

    while (x + CoverWidth <= right) {
        drawLocalBox({x + CoverWidth / 2.0f, y + CoverHeight / 2.0f, z}, {CoverWidth, CoverHeight, CoverDepth},
                     getBookColor(palette, index));

        x += CoverWidth + Spacing;
        ++index;
    }
}

// ============================================================
// Shared bookshelf structure
// ============================================================

void drawShelfBody(float width, float height, float depth, const BookshelfPalette& palette) {
    // Side panels.
    for (float side : {-1.0f, 1.0f}) {
        drawLocalBox({side * (width / 2.0f - SideThickness / 2.0f), height / 2.0f, 0.0f},
                     {SideThickness, height, depth}, palette.bodyColor);
    }

    // Back panel.
    drawLocalBox({0.0f, height / 2.0f, -depth / 2.0f + BackThickness / 2.0f},
                 {width - 2.0f * SideThickness, height, BackThickness}, palette.bodyColor);

    // Bottom board.
    drawLocalBox({0.0f, ShelfThickness / 2.0f, 0.0f}, {width, ShelfThickness, depth}, palette.shelfColor);

    // Top board.
    drawLocalBox({0.0f, height - ShelfThickness / 2.0f, 0.0f}, {width, ShelfThickness, depth}, palette.shelfColor);
}

void drawInnerShelf(float width, float depth, float y, const Color& color) {
    drawLocalBox({0.0f, y, 0.0f}, {width - 2.0f * SideThickness, ShelfThickness, depth - 0.02f}, color);
}

}  // namespace

// ============================================================
// Tall bookshelf
// ============================================================

void drawTallBookshelf(const Transform& transform, const BookshelfPalette& palette) {
    const float width = transform.scale.x;
    const float height = transform.scale.y;
    const float depth = transform.scale.z;

    glPushMatrix();

    glTranslatef(transform.position.x, transform.position.y, transform.position.z);

    drawShelfBody(width, height, depth, palette);

    constexpr int RowCount = 4;

    const float innerBottom = ShelfThickness;

    const float innerTop = height - ShelfThickness;

    const float gap = (innerTop - innerBottom) / RowCount;

    // Intermediate shelf boards.
    for (int i = 1; i < RowCount; ++i) {
        drawInnerShelf(width, depth, innerBottom + i * gap, palette.shelfColor);
    }

    const float availableHeight = gap - 0.10f;

    const float bookHeight = availableHeight < 0.32f ? availableHeight : 0.32f;

    // Books on all shelf levels.
    for (int i = 0; i < RowCount; ++i) {
        const float baseY = i == 0 ? ShelfThickness : innerBottom + i * gap + ShelfThickness / 2.0f;

        drawBookRow(-width / 2.0f + 0.14f, width / 2.0f - 0.14f, baseY, 0.06f, bookHeight, 0.18f, palette);
    }

    glPopMatrix();
}

// ============================================================
// Low children's bookshelf
// ============================================================

void drawLowBookshelf(const Transform& transform, const BookshelfPalette& palette) {
    const float width = transform.scale.x;
    const float height = transform.scale.y;
    const float depth = transform.scale.z;

    glPushMatrix();

    glTranslatef(transform.position.x, transform.position.y, transform.position.z);

    drawShelfBody(width, height, depth, palette);

    const float middleY = height * 0.52f;

    // Middle shelf board.
    drawInnerShelf(width, depth, middleY, palette.shelfColor);

    // Bottom row.
    // The existing support is drawn by Furniture.cpp.
    drawBookRow(-width / 2.0f + 0.14f, width / 2.0f - 0.14f, 0.10f, 0.07f, 0.29f, 0.17f, palette);

    // Upper row.
    drawBookRow(-width / 2.0f + 0.14f, width / 2.0f - 0.14f, middleY + ShelfThickness / 2.0f, 0.07f, 0.28f, 0.16f,
                palette);

    // Picture books on top.
    drawDisplayedBooks(-width / 2.0f + 0.28f, width / 2.0f - 0.28f, height, depth / 2.0f - 0.08f, palette);

    glPopMatrix();
}

// ============================================================
// Legacy collider helper
// ============================================================

// Kept for compatibility.
// Rotated furniture colliders are registered by Furniture.cpp.
void registerBookshelfCollider(citylab::Context& ctx, const Transform& transform, const Vec3& origin) {
    ctx.addCollider({origin.x + transform.position.x - transform.scale.x / 2.0f,

                     origin.y + transform.position.y,

                     origin.z + transform.position.z - transform.scale.z / 2.0f},
                    {origin.x + transform.position.x + transform.scale.x / 2.0f,

                     origin.y + transform.position.y + transform.scale.y,

                     origin.z + transform.position.z + transform.scale.z / 2.0f});
}

}  // namespace team03
