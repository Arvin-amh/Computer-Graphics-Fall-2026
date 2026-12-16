#include "Site.h"

#include "Parts.h"

namespace team08 {

using namespace citylab;

namespace {
// Heights of the ground layers, a few centimetres apart to avoid z-fighting.
constexpr float kPavingY = 0.01f;
constexpr float kLawnY = 0.02f;
constexpr float kPathY = 0.03f;
constexpr float kInlayY = 0.04f;
constexpr float kPlazaY = 0.05f;

constexpr float kFountainRadius = 4.2f;
constexpr float kCrossPathHalfWidth = 1.5f;

// A flat rectangle on the ground, from (x0, z0) to (x1, z1), at height y.
void groundRect(float x0, float z0, float x1, float z1, float y) {
    glPushMatrix();
    glTranslatef((x0 + x1) * 0.5f, y, (z0 + z1) * 0.5f);
    shapes::plane(x1 - x0, z1 - z0);
    glPopMatrix();
}

void drawGround(const SiteLayout& L) {
    glColor3f(0.58f, 0.57f, 0.55f);  // base paving over the whole plot
    groundRect(-L.halfWidth, -L.halfDepth, L.halfWidth, L.halfDepth, kPavingY);

    glColor3f(0.36f, 0.55f, 0.27f);  // lawns
    for (const Rect& r : L.lawns) groundRect(r.x0, r.z0, r.x1, r.z1, kLawnY);

    // The boulevard from the gate to the mall, warm stone with darker inlays.
    glColor3f(0.56f, 0.49f, 0.39f);
    groundRect(-kBoulevardHalfWidth, L.mallFrontZ, kBoulevardHalfWidth, L.halfDepth, kPathY);
    glColor3f(0.40f, 0.35f, 0.30f);
    for (float z = L.mallFrontZ + 2.0f; z < L.halfDepth; z += 4.0f) {
        groundRect(-kBoulevardHalfWidth, z - 0.15f, kBoulevardHalfWidth, z + 0.15f, kInlayY);
    }

    // The plaza in front of the mall.
    glColor3f(0.52f, 0.50f, 0.46f);
    groundRect(L.mall.x - kMallWidth * 0.5f, L.mallFrontZ, L.mall.x + kMallWidth * 0.5f, L.mallFrontZ + 13.0f,
               kPathY);

    // The path across the site: garage - boulevard - terrace.
    glColor3f(0.56f, 0.49f, 0.39f);
    groundRect(L.garage.x + kGarageWidth * 0.5f, L.crossPathZ - kCrossPathHalfWidth,
               L.foodCourt.x - kFoodCourtWidth * 0.5f, L.crossPathZ + kCrossPathHalfWidth, kPathY);

    // The round plaza around the fountain.
    glColor3f(0.55f, 0.50f, 0.43f);
    glPushMatrix();
    glTranslatef(L.fountain.x, kPlazaY, L.fountain.z);
    shapes::disk(kPlazaRadius, 48);
    glPopMatrix();

    // The driveway: asphalt with a dashed centre line.
    const float driveZ0 = L.garage.z + kGarageDepth * 0.5f;
    glColor3f(0.27f, 0.28f, 0.30f);
    groundRect(L.driveX - L.driveHalfWidth, driveZ0, L.driveX + L.driveHalfWidth, L.halfDepth, kPathY);
    glColor3f(0.95f, 0.95f, 0.90f);
    for (float z = driveZ0 + 1.0f; z < L.halfDepth - 1.0f; z += 3.0f) {
        groundRect(L.driveX - 0.08f, z, L.driveX + 0.08f, z + 1.5f, kInlayY);
    }
    // A zebra crossing where the path meets the driveway.
    for (float x = L.driveX - L.driveHalfWidth + 0.4f; x < L.driveX + L.driveHalfWidth; x += 1.0f) {
        groundRect(x, L.crossPathZ - kCrossPathHalfWidth, x + 0.5f, L.crossPathZ + kCrossPathHalfWidth, kInlayY);
    }

    // The wooden terrace in front of the food court.
    const float terraceZ0 = L.foodCourt.z + kFoodCourtDepth * 0.5f;
    glColor3f(0.62f, 0.45f, 0.30f);
    groundRect(L.foodCourt.x - kFoodCourtWidth * 0.5f, terraceZ0, L.foodCourt.x + kFoodCourtWidth * 0.5f,
               terraceZ0 + 14.5f, kPathY);
    glColor3f(0.55f, 0.39f, 0.26f);
    for (float x = L.foodCourt.x - kFoodCourtWidth * 0.5f + 0.5f; x < L.foodCourt.x + kFoodCourtWidth * 0.5f;
         x += 1.0f) {
        groundRect(x, terraceZ0, x + 0.06f, terraceZ0 + 14.5f, kInlayY);
    }
}

void drawFountain(const RevolvedDome& dome) {
    glColor3f(0.70f, 0.69f, 0.66f);  // basin rim
    shapes::cylinder(kFountainRadius, 0.6f, 32);
    glColor3f(0.22f, 0.45f, 0.65f);  // water
    glPushMatrix();
    glTranslatef(0.0f, 0.62f, 0.0f);
    shapes::disk(kFountainRadius - 0.3f, 32);
    glPopMatrix();

    glColor3f(0.70f, 0.69f, 0.66f);  // pedestal
    shapes::cylinder(0.45f, 1.8f, 16);

    // The bowl: the dome turned upside down (180 degrees about x) and flattened.
    glPushMatrix();
    glTranslatef(0.0f, 2.2f, 0.0f);
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    glScalef(1.8f / kDomeRadius, 0.6f / kDomeHeight, 1.8f / kDomeRadius);
    dome.draw();
    glPopMatrix();

    glColor3f(0.45f, 0.70f, 0.88f);  // water in the bowl and the jet
    glPushMatrix();
    glTranslatef(0.0f, 2.22f, 0.0f);
    shapes::disk(1.65f, 24);
    shapes::cylinder(0.06f, 1.2f, 8);
    glTranslatef(0.0f, 1.3f, 0.0f);
    shapes::sphere(0.25f, 8, 6);
    glPopMatrix();
}

template <typename DrawFn>
void drawEach(const std::vector<Placement>& list, DrawFn draw) {
    for (const Placement& p : list) {
        glPushMatrix();
        glTranslatef(p.x, p.y, p.z);
        glRotatef(p.yaw, 0.0f, 1.0f, 0.0f);
        glScalef(p.scale, p.scale, p.scale);
        draw();
        glPopMatrix();
    }
}
}  // namespace

void drawSite(const SiteLayout& layout, const RevolvedDome& dome) {
    drawGround(layout);

    glPushMatrix();
    glTranslatef(layout.fountain.x, layout.fountain.y, layout.fountain.z);
    drawFountain(dome);
    glPopMatrix();

    drawEach(layout.trees, drawTree);
    drawEach(layout.lamps, drawLampPost);
    drawEach(layout.benches, [] { props::bench(); });
    drawEach(layout.flowerBeds, [] { props::flowerBed(); });
}

void addSiteColliders(Context& ctx, const SiteLayout& layout) {
    const Placement& f = layout.fountain;
    ctx.addCollider({f.x - kFountainRadius, 0.0f, f.z - kFountainRadius},
                    {f.x + kFountainRadius, 0.6f, f.z + kFountainRadius});
    for (const Placement& t : layout.trees) {
        ctx.addCollider({t.x - 0.3f, 0.0f, t.z - 0.3f}, {t.x + 0.3f, 3.0f, t.z + 0.3f});
    }
    for (const Placement& l : layout.lamps) {
        ctx.addCollider({l.x - 0.2f, 0.0f, l.z - 0.2f}, {l.x + 0.2f, 5.5f, l.z + 0.2f});
    }
}

}  // namespace team08
