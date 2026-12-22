#pragma once
// Phase 2: the moving ground vehicles, drawn from a pose the schedule computes.
//
// Car / taxi hierarchy (three levels, two joints):
//   T(position) Ry(heading)              body on its path
//     -> door hinge T(front edge) Ry(+-angle)   -> door panel
//     -> wheel axle T(wheel) Rx(spin)            -> tyre and hub bar
// The wheels turn by spin = s / r (s = distance driven, r = .30 m), so they
// never slip; a door swings about its front hinge, not about its centre.
//
// Baggage train: tug -> two carts, each placed on the same path at fixed
// arc-length offsets behind the tug, so the carts follow its track exactly.
// Bags on a cart are children of the cart (they turn with it).
#include "AirportGeometry.h"
#include "Walker.h"
#include "AirportServices.h"
#include <array>

namespace team17 {

struct CarPose {
    glm::vec3 p{0};
    float heading = 0, spin = 0;  // deg
    std::array<float, 4> door{};  // deg: front-left, rear-left, front-right, rear-right
    int style = 0;                // 0..3 private colours, 4 taxi
};

class Vehicles {
public:
    static constexpr float kWheelRadius = .30f;

    // lod 0 near, 1 far (body, cabin and four box wheels).
    static void car(const CarPose& c, int lod) {
        static const glm::vec3 tints[] = {{.42f, .49f, .50f}, {.24f, .35f, .40f}, {.69f, .66f, .54f}, {.47f, .34f, .28f}, {.92f, .68f, .18f}};
        const glm::vec3 k = tints[std::clamp(c.style, 0, 4)];
        MatrixScope m;
        glTranslatef(c.p.x, c.p.y, c.p.z);
        glRotatef(c.heading, 0, 1, 0);
        color(k.x, k.y, k.z);
        Walker::shell(0, .55f, 0, 1.70f, .60f, 3.9f, true);   // lower body (its underside is never seen)
        box(0, .98f, -.1f, 1.45f, .43f, 2.0f);                // cabin
        if (lod > 0) {
            color(.09f, .12f, .13f);
            for (int s : {-1, 1}) for (float z : {-1.2f, 1.25f}) Walker::shell(s * .86f, .30f, z, .10f, .56f, .56f, false);
            return;
        }
        color(.08f, .23f, .28f);
        face({{-.70f, .90f, 1.01f}, {.70f, .90f, 1.01f}, {.63f, 1.17f, .70f}, {-.63f, 1.17f, .70f}});   // windscreen
        face({{.70f, .90f, -1.11f}, {-.70f, .90f, -1.11f}, {-.63f, 1.17f, -.80f}, {.63f, 1.17f, -.80f}}); // rear window
        if (c.style == 4) {
            color(.95f, .92f, .70f); box(0, 1.27f, -.1f, .62f, .18f, .26f);    // TAXI roof light
            color(.10f, .10f, .10f); for (int s : {-1, 1}) box(s * .855f, .62f, 0, .02f, .10f, 3.0f); // chequer stripe
        }
        color(.95f, .94f, .80f); for (int s : {-1, 1}) box(s * .58f, .62f, 1.96f, .35f, .15f, .025f);
        // Doors: side windows on hinged panels. Index 0/1 left (+x side), 2/3 right.
        for (int i = 0; i < 4; ++i) {
            const int side = i < 2 ? 1 : -1;
            const float front = i % 2 == 0 ? .95f : -.05f;   // hinge z of this door
            MatrixScope hinge;
            glTranslatef(side * .86f, 0, front);
            glRotatef(-side * c.door[i], 0, 1, 0);          // opens outward about the front edge
            color(k.x * .92f, k.y * .92f, k.z * .92f);
            box(0, .58f, -.48f, .04f, .52f, .96f);
            color(.08f, .23f, .28f);
            face({{side * .02f, .90f, -.92f}, {side * .02f, .90f, -.04f}, {side * .02f, 1.15f, -.12f}, {side * .02f, 1.15f, -.86f}});
        }
        for (int s : {-1, 1}) for (float z : {-1.2f, 1.25f}) {
            MatrixScope axle;
            glTranslatef(s * .85f, kWheelRadius, z);
            glRotatef(c.spin, 1, 0, 0);
            MatrixScope tyre;
            glRotatef(90, 0, 0, 1);
            glTranslatef(0, -.05f, 0);
            color(.09f, .12f, .13f); closedCylinder(kWheelRadius, .10f, 6);
            color(.72f, .72f, .70f); box(0, .05f - s * .055f, 0, .36f, .012f, .07f);  // hub bar shows the spin
        }
    }

    // Towbarless push-back tug. Origin: the nose wheel it carries between its two
    // arms; the body stands ahead of the wheel (+z), low enough for the nose.
    static void noseTug() {
        color(.90f, .72f, .16f);
        Walker::shell(0, .45f, 1.25f, 1.5f, .46f, 1.4f, true);
        for (int s : {-1, 1}) Walker::shell(s * .50f, .24f, .05f, .22f, .24f, 1.1f, true);
        color(.12f, .24f, .30f); Walker::shell(.38f, .86f, 1.45f, .6f, .38f, .7f, true);
        color(.09f, .10f, .11f);
        for (int s : {-1, 1}) for (float z : {.85f, 1.65f}) Walker::shell(s * .76f, .26f, z, .12f, .5f, .5f, false);
    }
    // Baggage tug: 3.3 m long, towbar at z = -1.75.
    static void tug(float spin, int lod, int driverLook) {
        color(.87f, .68f, .20f); box(0, .62f, 0, 1.6f, .42f, 3.0f);
        color(.20f, .30f, .32f); box(0, 2.12f, -.30f, 1.5f, .07f, 1.5f);     // canopy roof above the driver's head
        for (int sx : {-1, 1}) for (float z : {-.95f, .35f}) { color(.25f, .32f, .33f); box(sx * .70f, 1.47f, z, .06f, 1.24f, .06f); }
        color(.30f, .34f, .34f); box(0, .95f, -.75f, .6f, .25f, .55f);       // seat
        color(.94f, .83f, .46f); for (int s : {-1, 1}) box(s * .55f, .70f, 1.51f, .28f, .14f, .04f);
        wheelSet(spin, .82f, .95f, -.95f, .32f, lod);
        if (lod == 0) {
            Pose d; d.kind = Pose::kSit; d.lift = 1; d.look = driverLook;
            d.p = {0, 1.08f - Walker::kHip, -.78f};
            Walker::draw(d, 1);
        }
        color(.30f, .30f, .30f); box(0, .45f, -1.65f, .10f, .10f, .30f);     // tow hitch
    }
    // Baggage cart, 2.4 m long; deck top at y = .73.
    static void cart(float spin, int lod) {
        color(.26f, .39f, .41f); box(0, .62f, 0, 1.55f, .22f, 2.4f);
        if (lod == 0) {
            color(.35f, .43f, .42f); box(0, .60f, 1.62f, .10f, .10f, .85f);  // drawbar
            for (int s : {-1, 1}) { color(.40f, .48f, .47f); box(s * .74f, .95f, 0, .05f, .45f, 2.4f); }
            box(0, .95f, -1.18f, 1.55f, .45f, .05f);
        }
        wheelSet(spin, .78f, .75f, -.75f, .22f, lod);
    }
    // Slots for lying bags on the deck (cart frame): two columns, four rows.
    static glm::vec3 cartSlot(int k) {
        const int col = k % 2, row = (k / 2) % 4, layer = k / 8;
        return {col ? .36f : -.36f, .73f + layer * .24f, -.87f + row * .58f};
    }

    // Belt loader beside the aircraft hold (static, compiled with the site).
    // Low end at (x0, y0), high end at (x1, y1) along x; width .75 m at z = 0.
    static void beltLoader(float x0, float y0, float x1, float y1) {
        const float len = std::hypot(x1 - x0, y1 - y0), ang = std::atan2(y1 - y0, x1 - x0) * 180.0f / kPi;
        color(.87f, .68f, .20f); box((x0 + x1) / 2 + .8f, .45f, 0, std::abs(x1 - x0) * .7f, .35f, 1.5f);   // chassis
        color(.20f, .26f, .28f); box(x0 + .1f, .75f, 0, .8f, .8f, 1.3f);                                  // driver step
        {
            MatrixScope b;
            glTranslatef((x0 + x1) / 2, (y0 + y1) / 2 - .08f, 0);
            glRotatef(ang, 0, 0, 1);
            color(.10f, .13f, .14f); box(0, 0, 0, len, .10f, .72f);
            color(.55f, .60f, .60f); for (int s : {-1, 1}) box(0, .10f, s * .40f, len, .14f, .05f);
        }
        color(.42f, .46f, .46f); box((x0 + x1) / 2 + .3f, ((y0 + y1) / 2 + .45f) / 2, 0, .12f, (y0 + y1) / 2 - .45f, .12f);
        for (float wx : {(x0 + x1) / 2 + 1.7f, (x0 + x1) / 2 - .1f})   // axles across the chassis (along z)
            for (int s : {-1, 1}) { MatrixScope w; glTranslatef(wx, .39f, s * .8f); glRotatef(s * 90.0f, 1, 0, 0); color(.08f, .12f, .14f); closedCylinder(.38f, .23f, 6); }
    }

private:
    static void wheelSet(float spin, float halfWidth, float front, float back, float r, int lod) {
        for (int s : {-1, 1}) for (float z : {front, back}) {
            MatrixScope axle;
            glTranslatef(s * halfWidth, r, z);
            color(.08f, .10f, .11f);
            if (lod > 0) { Walker::shell(0, 0, 0, .16f, 2 * r, 2 * r, false); continue; }
            glRotatef(spin * kWheelRadius / r, 1, 0, 0);
            MatrixScope tyre;
            glRotatef(90, 0, 0, 1);
            glTranslatef(0, -.08f, 0);
            closedCylinder(r, .16f, 6);
            color(.75f, .75f, .72f); box(0, .08f - s * .085f, 0, r * 1.1f, .012f, .06f);
        }
    }
};

} // namespace team17
