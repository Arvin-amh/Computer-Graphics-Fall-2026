#pragma once
// Phase 2: one articulated person, drawn in any of the poses the airport needs.
//
// Hierarchy (deepest chain: body -> hip -> knee, three levels, two joints):
//   T(feet) Ry(heading)
//     -> hip joints T(+-.11, .90, 0) Rx(hip)      -> thigh
//          -> knee joints T(0, -.45, 0) Rx(knee)  -> shin
//     -> torso, head
//     -> shoulder joints T(+-.27, 1.47, 0) Rx(arm) -> arm
//     -> suitcase pulled in the right hand (T, Rx tilt)
// Walking: hip = 28 sin(phi), phi = 2 pi * distance / stride, so the feet never
// slide; the knee bends (up to 50 deg) only while that leg swings forward.
// Sitting: hips -90 s, knees +90 s (s = 0 standing .. 1 seated, eased).
// Lying (suite beds): the whole standing body turned Rx(-90), face up.
//
// Level of detail: near people are full (228 triangle corners), people
// farther than 18 m lose knees and arms (102), farther than 45 m are a body
// and a head (54). The same person, fewer hidden details.
#include "AirportGeometry.h"
#include "Motion.h"

namespace team17 {

struct Pose {
    enum Kind { kWalk, kStand, kSit, kBrowse, kLift, kLie, kHidden };
    glm::vec3 p{0};        // feet (standing) or feet-equivalent: hips at p.y + .90
    float heading = 0;     // deg about +y; 0 faces +z
    float phase = 0;       // rad, walk cycle
    float lift = 0;        // 0..1: arm raise (kLift, kBrowse) or how far down (kSit)
    Kind kind = kHidden;
    bool suitcase = false; // pulling its suitcase
    int look = 0;          // clothing palette
};

class Walker {
public:
    static constexpr float kStride = 1.4f;      // m per full leg cycle
    static constexpr float kHipSwing = 28.0f;   // deg
    static constexpr float kKneeBend = 50.0f;   // deg, swing-phase maximum
    static constexpr float kArmSwing = 22.0f;   // deg
    static constexpr float kHip = .90f;         // hip joint height
    static constexpr float kNear = 18.0f, kFar = 45.0f;

    static int lodFor(float distance) { return distance < kNear ? 0 : distance < kFar ? 1 : 2; }

    // Open box: four sides plus, optionally, the top. Limbs, bags and heads are
    // never seen from below and their ends are covered, so hidden faces are not sent.
    static void shell(float x, float y, float z, float w, float h, float d, bool top) {
        const float x0 = x - w / 2, x1 = x + w / 2, y0 = y - h / 2, y1 = y + h / 2, z0 = z - d / 2, z1 = z + d / 2;
        glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);  glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
        glNormal3f(0, 0, -1); glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
        glNormal3f(1, 0, 0);  glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0); glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
        glNormal3f(-1, 0, 0); glVertex3f(x0, y0, z0); glVertex3f(x0, y0, z1); glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
        if (top) { glNormal3f(0, 1, 0); glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0); }
        glEnd();
    }
    static glm::vec3 bagColor(int look) {
        static const glm::vec3 palette[] = {{.72f, .20f, .18f}, {.16f, .30f, .52f}, {.20f, .22f, .24f}, {.85f, .62f, .16f},
                                            {.27f, .50f, .36f}, {.55f, .34f, .52f}, {.60f, .62f, .64f}, {.40f, .26f, .16f}};
        return palette[(look % 8 + 8) % 8];
    }
    // Suitcase lying flat (on a belt, cart or carousel) or upright on its wheels.
    static void suitcase(int look, bool lying, bool handle = true) {
        const glm::vec3 c = bagColor(look);
        color(c.x, c.y, c.z);
        if (lying) { shell(0, .12f, 0, .30f, .24f, .52f, true); if (!handle) return; color(.12f, .14f, .15f); shell(0, .26f, .12f, .10f, .04f, .16f, true); }
        else { shell(0, .36f, 0, .34f, .52f, .22f, true); color(.12f, .14f, .15f); shell(0, .79f, -.04f, .04f, .34f, .04f, false); }
    }

    static void draw(const Pose& q, int lod) {
        if (q.kind == Pose::kHidden) return;
        static const glm::vec3 shirts[] = {{.75f, .30f, .22f}, {.20f, .36f, .58f}, {.86f, .80f, .70f}, {.26f, .48f, .40f},
                                           {.55f, .42f, .62f}, {.90f, .66f, .25f}, {.32f, .34f, .38f}, {.62f, .20f, .30f}};
        static const glm::vec3 trousers[] = {{.16f, .18f, .22f}, {.30f, .32f, .40f}, {.40f, .33f, .24f}, {.22f, .26f, .34f}};
        static const glm::vec3 skins[] = {{.86f, .67f, .52f}, {.62f, .43f, .30f}, {.42f, .28f, .19f}, {.78f, .58f, .42f}};
        static const glm::vec3 hairs[] = {{.14f, .11f, .09f}, {.30f, .20f, .12f}, {.55f, .45f, .30f}, {.10f, .10f, .11f}, {.62f, .62f, .60f}};
        const int k = (q.look % 1000 + 1000) % 1000;
        const glm::vec3 shirt = shirts[k % 8], legs = trousers[(k / 8) % 4], skin = skins[(k / 3) % 4], hair = hairs[(k / 5) % 5];
        const bool sit = q.kind == Pose::kSit, walk = q.kind == Pose::kWalk;
        const float swing = walk ? kHipSwing * std::sin(q.phase) : 0.0f, down = sit ? q.lift : 0.0f;
        MatrixScope m;
        glTranslatef(q.p.x, q.p.y, q.p.z);
        glRotatef(q.heading, 0, 1, 0);
        if (q.kind == Pose::kLie) { glTranslatef(0, .13f * q.lift, 0); glRotatef(-90.0f * q.lift, 1, 0, 0); }  // lying down on its back
        if (lod == 2) {
            // Distant: one coloured body and a head.
            color(shirt.x, shirt.y, shirt.z);
            if (down > .5f) shell(0, 1.20f, 0, .42f, .62f, .26f, true); else shell(0, .80f, 0, .42f, 1.40f, .26f, true);
            color(skin.x, skin.y, skin.z); shell(0, 1.66f, .01f, .20f, .26f, .22f, true);
            if (q.suitcase) { MatrixScope bag; glTranslatef(.30f, 0, -.42f); glRotatef(25, 1, 0, 0); const glm::vec3 c = bagColor(q.look); color(c.x, c.y, c.z); shell(0, .36f, 0, .34f, .52f, .22f, true); }
            return;
        }
        for (int side : {-1, 1}) {
            MatrixScope hip;
            glTranslatef(side * .11f, kHip, 0);
            glRotatef(sit ? -90.0f * down : side * swing, 1, 0, 0);
            color(legs.x, legs.y, legs.z);
            if (lod == 1) { shell(0, -.45f, 0, .15f, .90f, .17f, false); continue; }
            shell(0, -.225f, 0, .16f, .45f, .18f, false);         // thigh
            MatrixScope knee;
            glTranslatef(0, -.45f, 0);
            // Knee bends while this leg swings forward (hip angle decreasing).
            float bend = sit ? 90.0f * down : walk ? kKneeBend * std::max(0.0f, -side * std::cos(q.phase)) : 0.0f;
            glRotatef(bend, 1, 0, 0);
            shell(0, -.225f, 0, .14f, .45f, .16f, false);         // shin
        }
        color(shirt.x, shirt.y, shirt.z); shell(0, 1.20f, 0, .42f, .62f, .24f, true);
        if (lod == 0) {
            for (int side : {-1, 1}) {
                MatrixScope shoulder;
                glTranslatef(side * .27f, 1.47f, 0);
                float a = 0;
                const bool holding = q.suitcase && side == 1;
                if (walk) a = holding ? 0.0f : -side * swing * (kArmSwing / kHipSwing);
                else if (sit) a = -35.0f * down;                       // hands on the lap
                else if (q.kind == Pose::kLift) a = -25.0f - 60.0f * q.lift;
                else if (q.kind == Pose::kBrowse && side == 1) a = -20.0f - 55.0f * q.lift;
                glRotatef(a, 1, 0, 0);
                color(shirt.x * .85f, shirt.y * .85f, shirt.z * .85f); shell(0, -.30f, 0, .11f, .60f, .13f, false);
            }
        }
        if (q.suitcase) {
            // Pulled on its wheels 0.42 m behind, tilted 25 deg so the handle top
            // (0, .96, -.04) meets the hand at (.27, .87, 0): Rx(25) lifts it to z = -.01.
            MatrixScope bag;
            glTranslatef(.30f, 0, -.42f);
            glRotatef(25, 1, 0, 0);
            suitcase(q.look, false);
        }
        color(skin.x, skin.y, skin.z); shell(0, 1.65f, .01f, .20f, .24f, .22f, false);
        color(hair.x, hair.y, hair.z); shell(0, 1.79f, -.02f, .22f, .07f, .24f, true);
    }
};

} // namespace team17
