#pragma once

#include <citylab/CityLab.h>

namespace team06 {

using Vec = glm::vec3;

namespace palette {
inline constexpr Vec limestone{0.90f, 0.82f, 0.66f};
inline constexpr Vec porcelain{0.96f, 0.91f, 0.80f};
inline constexpr Vec sand{0.73f, 0.64f, 0.50f};
inline constexpr Vec ink{0.10f, 0.15f, 0.18f};
inline constexpr Vec teal{0.12f, 0.36f, 0.36f};
inline constexpr Vec glaze{0.28f, 0.57f, 0.55f};
inline constexpr Vec clay{0.72f, 0.31f, 0.21f};
inline constexpr Vec bronze{0.65f, 0.37f, 0.17f};
inline constexpr Vec amber{1.00f, 0.61f, 0.19f};
inline constexpr Vec olive{0.38f, 0.47f, 0.30f};
}

class MatrixFrame {
public:
    MatrixFrame() { glPushMatrix(); }
    ~MatrixFrame() { glPopMatrix(); }

    MatrixFrame(const MatrixFrame&) = delete;
    MatrixFrame& operator=(const MatrixFrame&) = delete;
};

struct Placement {
    Vec position;
    float yaw = 0.0f;
    Vec scale{1.0f};

    void apply() const;
};

void color(const Vec& rgb);
void block(const Vec& center, const Vec& size, const Vec& rgb);
void beam(const Vec& from, const Vec& to, float width, float depth, const Vec& rgb);
void surface(float x, float y, float z, float width, float depth, const Vec& rgb);
void medallion(float x, float y, float z, float radius, const Vec& rgb, int slices = 32);
void artwork(int edition);
void seat();
void bollard();
void galleryDoor();
void foldedRoof(const Vec& accent);
void paperSail(const Vec& tint);
void ribbon();
void ceramicVessel(int sides = 18, const Vec& body = palette::teal,
                   const Vec& slip = palette::glaze);

enum class Foliage { Copper, Sage };
void gardenTree(Foliage foliage, float lean);

void velvetCurtain(float width, float height);
void chevronFloor(float width, float depth);
void loungeChair();
void loungeTable();
void figureSculpture();
void uncannyTree();
void narrowingGallery();
void framedImage(GLuint texture, float width, float height);
void wallVortex();
void facetedCeiling();
void texturedBlock(const Vec& center, const Vec& size, GLuint texture, float repeats);
GLuint makeMirrorMap(citylab::Context& context, GLuint portrait);
void mirrorSculpture(GLuint texture, const Vec& camera);

struct InteriorImages {
    GLuint lynch = 0;
    GLuint wallpaper = 0;
    GLuint carpet = 0;
    GLuint ceiling = 0;
    GLuint mirror = 0;
};

}  // namespace team06
