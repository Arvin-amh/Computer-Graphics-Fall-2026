#pragma once

// team11 - Auto Show (phase 1: modelling with transformations).
//
// Small things every file of the zone shares: colours, the pose of a structure
// and a few helpers that draw a box or register a collider. Everything here
// works in the LOCAL frame of whatever is being drawn; where a thing stands in
// the plot is decided by the transformations that the caller puts in front.

#include <citylab/CityLab.h>

namespace team11 {

constexpr float kPi = 3.14159265358979f;

inline float toRadians(float degrees) { return degrees * kPi / 180.0f; }
inline float toDegrees(float radians) { return radians * 180.0f / kPi; }

// ---------------------------------------------------------------------------
// Colours (the city lights every surface; glColor3f gives it its paint)
// ---------------------------------------------------------------------------
struct Rgb {
    float r, g, b;
};

inline void setColor(const Rgb& c) { glColor3f(c.r, c.g, c.b); }
inline void setColor(const Rgb& c, float alpha) { glColor4f(c.r, c.g, c.b, alpha); }
inline Rgb shade(const Rgb& c, float k) { return {c.r * k, c.g * k, c.b * k}; }

namespace palette {
constexpr Rgb kGrass{0.26f, 0.46f, 0.21f};
constexpr Rgb kGrassLight{0.30f, 0.51f, 0.24f};
constexpr Rgb kPaving{0.46f, 0.46f, 0.45f};
constexpr Rgb kPavingDark{0.38f, 0.39f, 0.41f};
constexpr Rgb kAsphalt{0.17f, 0.18f, 0.20f};
constexpr Rgb kLineWhite{0.80f, 0.80f, 0.78f};
constexpr Rgb kLineYellow{0.95f, 0.80f, 0.15f};
constexpr Rgb kCarpet{0.46f, 0.05f, 0.07f};
constexpr Rgb kConcrete{0.58f, 0.58f, 0.56f};
constexpr Rgb kConcreteDark{0.42f, 0.44f, 0.47f};
constexpr Rgb kDarkMetal{0.12f, 0.13f, 0.15f};
constexpr Rgb kSteel{0.55f, 0.57f, 0.61f};
constexpr Rgb kGlass{0.55f, 0.75f, 0.90f};
constexpr Rgb kWood{0.55f, 0.38f, 0.22f};
constexpr Rgb kHedge{0.12f, 0.32f, 0.15f};
constexpr Rgb kTrunk{0.35f, 0.24f, 0.15f};
constexpr Rgb kLeafA{0.14f, 0.40f, 0.15f};
constexpr Rgb kLeafB{0.07f, 0.30f, 0.17f};
constexpr Rgb kBlossom{0.78f, 0.42f, 0.52f};
constexpr Rgb kAccent{0.10f, 0.55f, 0.80f};  // the cyan of the show
constexpr Rgb kFloor{0.40f, 0.41f, 0.44f};
constexpr Rgb kRoofDark{0.28f, 0.29f, 0.32f};
constexpr Rgb kTire{0.08f, 0.08f, 0.09f};
constexpr Rgb kRed{0.80f, 0.08f, 0.08f};
constexpr Rgb kWhite{0.82f, 0.82f, 0.82f};
constexpr Rgb kYellow{0.82f, 0.62f, 0.08f};
}  // namespace palette

// A structure is drawn in two passes: the solid parts first, then the glass
// (blended, drawn last so the cars behind it stay visible).
enum class Pass { Opaque, Glass };

// ---------------------------------------------------------------------------
// Where a structure stands in the plot: T(position) * Ry(yaw).
// A structure is modelled in its own frame (origin on the ground, +z towards
// the front of the building); the pose is the only place that knows where it is.
// ---------------------------------------------------------------------------
struct Pose {
    glm::vec3 position{0.0f, 0.0f, 0.0f};
    float yawDegrees = 0.0f;
};

void applyPose(const Pose& pose);          // glTranslatef then glRotatef
glm::mat4 poseMatrix(const Pose& pose);    // the same transform as a matrix (used for colliders)

// ---------------------------------------------------------------------------
// Drawing helpers (local frame of the caller)
// ---------------------------------------------------------------------------
// A box of size w x h x d centred on (cx, cy, cz): a unit cube stretched by a
// non-uniform scale S(w, h, d).
void scaledBox(float cx, float cy, float cz, float w, float h, float d);
// The same box, but (cx, baseY, cz) is the middle of its bottom face.
void scaledBoxOnBase(float cx, float baseY, float cz, float w, float h, float d);

// Registers a collider for a box given in a structure's local frame: the eight
// corners are moved by `frame` into the plot and the box around them is added.
void addColliderBox(citylab::Context& ctx, const glm::mat4& frame, const glm::vec3& low, const glm::vec3& high);
// Same, for a box given directly in plot coordinates.
void addPlotCollider(citylab::Context& ctx, float x0, float y0, float z0, float x1, float y1, float z1);

}  // namespace team11
