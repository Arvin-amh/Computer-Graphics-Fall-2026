#include "TerminalStructures.h"

#include "CustomShapes.h"
#include "TerminalTypes.h"

namespace team18 {
namespace {

using namespace citylab;

void drawBoxAt(float x, float yBase, float z, float w, float h, float d) {
    glPushMatrix();
    glTranslatef(x, yBase + h * 0.5f, z);
    shapes::box(w, h, d);
    glPopMatrix();
}

void drawPlaneAt(float x, float y, float z, float w, float d) {
    glPushMatrix();
    glTranslatef(x, y, z);
    shapes::plane(w, d);
    glPopMatrix();
}

void drawArrowAt(float x, float z, float yawDeg) {
    glPushMatrix();
    glTranslatef(x, kMarkingY + 0.002f, z);
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);
    drawRoadArrow(0.38f, 1.45f, 1.05f, 1.00f);
    glPopMatrix();
}

void drawRoadSignPost(float x, float z, float yawDeg, GLuint texId, const Rgb& accentColor) {
    glPushMatrix();
    glTranslatef(x, kLawnY, z);
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);

    // Concrete footing & vertical steel post
    setColor(kConcreteMid);
    drawBoxAt(0.0f, 0.0f, 0.0f, 0.48f, 0.14f, 0.48f);
    setColor(kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.14f, 0.0f);
    shapes::cylinder(0.075f, 2.55f, 10, true);
    glPopMatrix();

    // Sign backing cabinet & top accent bar
    setColor(kSteelDark);
    drawBoxAt(0.0f, 2.02f, 0.0f, 1.88f, 0.72f, 0.10f);
    setColor(accentColor);
    drawBoxAt(0.0f, 2.74f, 0.0f, 1.92f, 0.08f, 0.12f);

    // Front (+z) and back (-z) textured sign faces
    glPushMatrix();
    glTranslatef(0.0f, 2.38f, 0.056f);
    drawTexturedSignQuad(texId, 1.78f, 0.64f, 0.45f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 2.38f, -0.056f);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    drawTexturedSignQuad(texId, 1.78f, 0.64f, 0.45f);
    glPopMatrix();

    glPopMatrix();
}

void drawSwingDoorLeaf(float centerX, float hingeX, float hingeZ, float angleDeg, bool glassPass) {
    glPushMatrix();
    glTranslatef(hingeX, 0.0f, hingeZ);            // T(p): move hinge back to pivot location
    glRotatef(angleDeg, 0.0f, 1.0f, 0.0f);         // R: swing door outward around hinge edge
    glTranslatef(-hingeX, 0.0f, -hingeZ);          // T(-p): bring door hinge to origin
    if (glassPass) {
        glColor4f(kGlassTint.r, kGlassTint.g, kGlassTint.b, 0.36f);
        drawBoxAt(centerX, 0.12f, hingeZ, 2.02f, 2.60f, 0.05f);
    } else {
        setColor(kSteelDark);
        drawBoxAt(centerX, 0.04f, hingeZ, 2.10f, 0.08f, 0.08f);
        drawBoxAt(centerX, 2.72f, hingeZ, 2.10f, 0.08f, 0.08f);
        drawBoxAt(hingeX + (centerX > hingeX ? 0.04f : -0.04f), 0.04f, hingeZ, 0.08f, 2.76f, 0.08f);
        drawBoxAt(centerX + (centerX > hingeX ? 1.01f : -1.01f), 0.04f, hingeZ, 0.08f, 2.76f, 0.08f);
        setColor(kTransitOrange);
        drawBoxAt(centerX, 1.15f, hingeZ, 2.06f, 0.12f, 0.11f);
    }
    glPopMatrix();
}

// Level 2B under TerminalRoot: cantilevered 2nd story, panoramic bays, mullions, and parapet.
void drawTerminalSecondFloor() {
    glPushMatrix();
    glTranslatef(0.0f, kTerminalGroundH, 0.0f);

    // Inter-story slab overhang
    setColor(kConcreteMid);
    drawBoxAt(0.0f, 0.0f, 0.0f, 33.2f, 0.35f, 16.8f);

    // 2nd story core walls
    setColor(kConcreteLight);
    drawBoxAt(0.0f, 0.35f, 0.0f, 31.4f, kTerminalSecondH - 0.35f, 15.2f);

    // Roof fascia parapet band
    setColor(kTransitBlue);
    drawBoxAt(0.0f, kTerminalSecondH - 0.45f, 0.0f, 32.8f, 0.48f, 16.4f);

    // Level 3 leaves: 6 front panoramic upper-story windows
    setColor(kGlassTint);
    for (int i = 0; i < 6; ++i) {
        const float wx = -12.5f + 5.0f * static_cast<float>(i);
        drawBoxAt(wx, 0.85f, 7.62f, 4.0f, 2.15f, 0.08f);
    }

    // Level 3 leaves: 5 vertical architectural steel mullions between upper bays
    setColor(kSteelDark);
    for (int i = 0; i < 5; ++i) {
        const float mx = -10.0f + 5.0f * static_cast<float>(i);
        drawBoxAt(mx, 0.55f, 7.68f, 0.30f, 2.75f, 0.22f);
    }

    // Level 3 leaves: 4 rear upper-story windows facing the boarding platform
    setColor(kGlassTint);
    for (const float wx : {-11.0f, -4.0f, 4.0f, 11.0f}) {
        drawBoxAt(wx, 0.85f, -7.62f, 4.8f, 2.15f, 0.08f);
    }

    glPopMatrix();
}

// Level 2C under TerminalRoot: front entrance wave canopy & tie rods.
void drawTerminalEntranceCanopy() {
    glPushMatrix();
    glTranslatef(0.0f, kTerminalGroundH + 0.15f, 9.6f);

    // Level 3 leaf: custom closed wave canopy
    setColor(kTransitBlue);
    drawWaveCanopySegment(12.0f, 4.2f, 0.24f, 3);

    // Level 3 leaves: 2 angled steel tension tie rods (non-Y rotation)
    setColor(kSteelDark);
    for (const float rx : {-4.8f, 4.8f}) {
        glPushMatrix();
        glTranslatef(rx, 0.12f, 1.1f);
        glRotatef(-42.0f, 1.0f, 0.0f, 0.0f);
        shapes::cylinder(0.06f, 3.6f, 8, true);
        glPopMatrix();
    }

    glPopMatrix();
}

// Level 2D under TerminalRoot: rooftop mechanical penthouse & skylight ribs.
void drawTerminalRoofPenthouse() {
    glPushMatrix();
    glTranslatef(0.0f, kTerminalGroundH + kTerminalSecondH, 0.0f);

    // Main penthouse enclosure
    setColor(kConcreteMid);
    drawBoxAt(0.0f, 0.0f, -0.5f, 14.0f, 1.15f, 6.0f);

    // Level 3 leaves: 3 skylight/louver ribs atop the penthouse
    setColor(kConcreteLight);
    for (const float rx : {-4.2f, 0.0f, 4.2f}) {
        drawBoxAt(rx, 1.15f, -0.5f, 2.4f, 0.25f, 4.8f);
    }

    // Level 3 leaf: front rooftop transit fascia bar
    setColor(kTransitOrange);
    drawBoxAt(0.0f, 0.15f, 7.9f, 12.0f, 0.55f, 0.22f);

    // Level 3 leaf: rooftop water tank on right side (+11.2f) or left side (-11.2f)
    const float tankX = 11.2f;   // use -11.2f for left side
    const float tankZ = -0.5f;
    setColor(kConcreteMid);
    drawBoxAt(tankX, 0.03f, tankZ, 2.2f, 0.14f, 2.2f);  // concrete pad on roof slab (top at y = 0.17)

    glPushMatrix();
    glTranslatef(tankX, 0.17f, tankZ);
    setColor(kConcreteLight);
    drawLatheWaterTank(1.65f);
    glPopMatrix();

    glPopMatrix();
}

}  // namespace

void drawTerminalGroundShell() {
    glPushMatrix();

    // Front & rear access ramps (custom shape)
    setColor(kPlazaStone);
    glPushMatrix();
    glTranslatef(0.0f, -kTerminalPlinthY + kPlazaY, 9.6f);
    drawAccessRamp(10.0f, kTerminalPlinthY - kPlazaY, 2.2f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, -kTerminalPlinthY + kConcourseY, -9.6f);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    drawAccessRamp(10.0f, kTerminalPlinthY - kConcourseY, 2.2f);
    glPopMatrix();

    // Ground-floor perimeter walls with open front/rear portals and glazed window openings.
    setColor(kConcreteLight);
    for (const float sx : {-15.65f, 15.65f}) {
        drawBoxAt(sx, 0.0f, 0.0f, kTerminalWallT, kTerminalGroundH, 15.6f);
    }
    for (const float wz : {7.65f, -7.65f}) {
        drawBoxAt(-14.30f, 0.0f, wz, 2.40f, kTerminalGroundH, kTerminalWallT);
        drawBoxAt(14.30f, 0.0f, wz, 2.40f, kTerminalGroundH, kTerminalWallT);
        for (const float wx : {-10.50f, 10.50f}) {
            drawBoxAt(wx, 0.0f, wz, 5.20f, kTerminalWinMinY, kTerminalWallT);
            drawBoxAt(wx, kTerminalWinMaxY, wz, 5.20f, kTerminalGroundH - kTerminalWinMaxY, kTerminalWallT);
        }
        drawBoxAt(-5.10f, 0.0f, wz, 5.60f, kTerminalGroundH, kTerminalWallT);
        drawBoxAt(5.10f, 0.0f, wz, 5.60f, kTerminalGroundH, kTerminalWallT);
        drawBoxAt(0.0f, kTerminalDoorH, wz, kTerminalDoorHalfW * 2.0f, kTerminalGroundH - kTerminalDoorH,
                  kTerminalWallT);
    }

    // Level 3 leaves: 4 front facade structural pilasters
    setColor(kConcreteMid);
    for (const float px : {-14.0f, -7.0f, 7.0f, 14.0f}) {
        drawBoxAt(px, 0.0f, 7.85f, 0.90f, kTerminalGroundH, 0.45f);
    }

    // Level 3 leaves: curtain window mullions & perimeter frames (2 front, 2 rear)
    setColor(kSteelDark);
    for (const float wz : {7.66f, -7.66f}) {
        for (const float wx : {-10.5f, 10.5f}) {
            drawBoxAt(wx, kTerminalWinMinY, wz, 5.20f, 0.07f, 0.34f);
            drawBoxAt(wx, kTerminalWinMaxY - 0.07f, wz, 5.20f, 0.07f, 0.34f);
            drawBoxAt(wx, 2.65f, wz, 5.20f, 0.07f, 0.14f);
            drawBoxAt(wx, kTerminalWinMinY, wz, 0.09f, kTerminalWinMaxY - kTerminalWinMinY, 0.14f);
        }
    }

    // Level 3 leaves: open front & rear entrance portal frames
    setColor(kSteelDark);
    for (const float pz : {7.68f, -7.68f}) {
        drawBoxAt(-2.50f, 0.0f, pz, 0.40f, 3.25f, 0.44f);
        drawBoxAt(2.50f, 0.0f, pz, 0.40f, 3.25f, 0.44f);
        drawBoxAt(0.0f, kTerminalDoorH, pz, 5.40f, 0.30f, 0.44f);
    }

    // Level 3 leaves: Pivot Rotation #1 - Front & rear glass swing doors (frames & push bars).
    drawSwingDoorLeaf(-1.25f, -kTerminalDoorHalfW, 7.90f, -kTerminalDoorOpenDeg, false);
    drawSwingDoorLeaf(1.25f, kTerminalDoorHalfW, 7.90f, kTerminalDoorOpenDeg, false);
    drawSwingDoorLeaf(-1.25f, -kTerminalDoorHalfW, -7.90f, kTerminalDoorOpenDeg, false);
    drawSwingDoorLeaf(1.25f, kTerminalDoorHalfW, -7.90f, -kTerminalDoorOpenDeg, false);

    // Translucent glass pass for curtain windows and swing doors (drawn after opaque interior).
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(kGlassTint.r, kGlassTint.g, kGlassTint.b, 0.34f);
    for (const float wx : {-10.5f, 10.5f}) {
        drawBoxAt(wx, kTerminalWinMinY + 0.07f, 7.72f, 5.12f, kTerminalWinMaxY - kTerminalWinMinY - 0.14f, 0.06f);
        drawBoxAt(wx, kTerminalWinMinY + 0.07f, -7.72f, 5.12f, kTerminalWinMaxY - kTerminalWinMinY - 0.14f, 0.06f);
    }
    drawSwingDoorLeaf(-1.25f, -kTerminalDoorHalfW, 7.90f, -kTerminalDoorOpenDeg, true);
    drawSwingDoorLeaf(1.25f, kTerminalDoorHalfW, 7.90f, kTerminalDoorOpenDeg, true);
    drawSwingDoorLeaf(-1.25f, -kTerminalDoorHalfW, -7.90f, kTerminalDoorOpenDeg, true);
    drawSwingDoorLeaf(1.25f, kTerminalDoorHalfW, -7.90f, -kTerminalDoorOpenDeg, true);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    glPopMatrix();
}

void drawTerminalUpperHierarchy() {
    setColor(kConcreteMid);
    drawBoxAt(0.0f, -kTerminalPlinthY, 0.0f, kTerminalWidth + 1.2f, kTerminalPlinthY, kTerminalDepth + 1.2f);
    drawTerminalSecondFloor();
    drawTerminalEntranceCanopy();
    drawTerminalRoofPenthouse();
}

void drawGroundAndCirculation(const PlotInfo& plot) {
    // 1. Base lawn derived dynamically from ctx.plot() dimensions
    setColor(kGrassColor);
    drawPlaneAt(0.0f, kLawnY, 0.0f, plot.width, plot.depth);

    // 2. Continuous bus circulation asphalt:
    //    Rear apron -> Left exit & Right entry side lanes -> Front collector road -> Two-lane gate throat.
    setColor(kAsphaltColor);
    drawPlaneAt(0.0f, kAsphaltY, -26.5f, 72.0f, 35.0f);      // Rear apron: x -36..+36, z -44..-9
    drawPlaneAt(-30.0f, kAsphaltY, 14.0f, 12.0f, 46.0f);     // Left exit lane: x -36..-24, z -9..+37
    drawPlaneAt(30.0f, kAsphaltY, 14.0f, 12.0f, 46.0f);      // Right entry lane: x +24..+36, z -9..+37
    drawPlaneAt(0.0f, kAsphaltY, 40.75f, 72.0f, 7.5f);       // Front collector: x -36..+36, z +37..+44.5
    drawPlaneAt(0.0f, kAsphaltY, 47.25f, kGateRoadHalfW * 2.0f, 5.5f);  // Gate throat: x -3.9..+3.9, z +44.5..+50

    // 3. Lane dividers, edge lines, stop bars, crosswalks, and directional arrows
    // Double yellow divider separating Exit (-x) and Entry (+x) lanes through the gate throat
    setColor(kMarkingYellow);
    drawPlaneAt(-0.12f, kMarkingY, 47.25f, 0.10f, 5.4f);
    drawPlaneAt(0.12f, kMarkingY, 47.25f, 0.10f, 5.4f);
    // Dashed yellow turn-guide divider across the front collector T-junction (x = 0)
    for (int i = 0; i < 3; ++i) {
        drawPlaneAt(0.0f, kMarkingY, 38.2f + 2.4f * static_cast<float>(i), 0.16f, 1.3f);
    }

    setColor(kMarkingWhite);
    // Gate throat outer edge lines
    drawPlaneAt(-kGateRoadHalfW + 0.12f, kMarkingY, 47.25f, 0.14f, 5.4f);
    drawPlaneAt(kGateRoadHalfW - 0.12f, kMarkingY, 47.25f, 0.14f, 5.4f);

    // Front collector road boundary edge lines (outside gate mouth; stops at outer lane corners)
    for (const float fx : {-19.95f, 19.95f}) {
        drawPlaneAt(fx, kMarkingY, kCollectorZMax - 0.14f, 32.1f, 0.14f);
    }
    drawPlaneAt(0.0f, kMarkingY, kCollectorZMin + 0.14f, 48.0f, 0.14f);

    // Side bus lane inner & outer edge lines
    for (const float sx : {-24.15f, 24.15f}) {
        drawPlaneAt(sx, kMarkingY, 14.0f, 0.14f, 45.6f);
    }
    for (const float sx : {-35.85f, 35.85f}) {
        drawPlaneAt(sx, kMarkingY, 17.75f, 0.14f, 53.3f);
    }

    // Dashed centerlines along left & right bus lanes (z = -6 .. +34)
    for (int i = 0; i < 8; ++i) {
        const float mz = -6.0f + 5.6f * static_cast<float>(i);
        drawPlaneAt(-30.0f, kMarkingY, mz, 0.22f, 2.6f);
        drawPlaneAt(30.0f, kMarkingY, mz, 0.22f, 2.6f);
    }
    // Dashed centerlines along front collector road halves
    for (int i = 0; i < 4; ++i) {
        const float mx = 8.5f + 5.0f * static_cast<float>(i);
        drawPlaneAt(-mx, kMarkingY, 40.75f, 2.4f, 0.18f);
        drawPlaneAt(mx, kMarkingY, 40.75f, 2.4f, 0.18f);
    }
    // Horizontal maneuvering lane dividers across rear apron
    for (int i = 0; i < 9; ++i) {
        const float mx = -28.0f + 7.0f * static_cast<float>(i);
        drawPlaneAt(mx, kMarkingY, -29.5f, 3.6f, 0.24f);
    }

    // Stop bars: gate exit before South Avenue, exit collector before left crosswalk, and entry barrier
    drawPlaneAt(-1.95f, kMarkingY, 49.2f, 3.3f, 0.36f);
    drawPlaneAt(-6.25f, kMarkingY, 40.75f, 0.36f, 6.4f);
    drawPlaneAt(30.0f, kMarkingY, 16.4f, 11.0f, 0.36f);

    // Directional road arrows painted on the asphalt along entry and exit loops
    drawArrowAt(1.95f, 47.0f, 0.0f);       // Gate Entry (-z into plot)
    drawArrowAt(-1.95f, 47.0f, 180.0f);   // Gate Exit (+z to street)
    drawArrowAt(10.5f, 40.75f, -90.0f);   // Entry Collector (+x)
    drawArrowAt(20.5f, 40.75f, -90.0f);   // Entry Collector (+x)
    drawArrowAt(-20.5f, 40.75f, -90.0f);  // Exit Collector (+x toward gate)
    drawArrowAt(-10.5f, 40.75f, -90.0f);  // Exit Collector (+x toward gate)
    for (const float az : {-4.0f, 8.0f, 20.0f, 32.0f}) {
        drawArrowAt(30.0f, az, 0.0f);     // Right Entry Lane (-z toward bays)
        drawArrowAt(-30.0f, az, 180.0f);  // Left Exit Lane (+z toward street)
    }
    drawArrowAt(18.0f, -31.8f, 90.0f);    // Rear apron circulation (-x)
    drawArrowAt(-18.0f, -31.8f, 90.0f);   // Rear apron circulation (-x)

    // Pedestrian zebra crosswalks connecting gate sidewalks to arrival plaza across collector road
    for (const float cx : {-4.60f, 4.60f}) {
        for (int s = 0; s < 6; ++s) {
            drawPlaneAt(cx, kMarkingY, 37.8f + 1.15f * static_cast<float>(s), 1.35f, 0.55f);
        }
    }

    // Bus bay stall outlines (Bay 1 at x=-10, Bay 2 at x=+10)
    for (const float bx : {-10.0f, 10.0f}) {
        drawPlaneAt(bx - 2.6f, kMarkingY, -17.5f, 0.20f, 12.5f);
        drawPlaneAt(bx + 2.6f, kMarkingY, -17.5f, 0.20f, 12.5f);
        drawPlaneAt(bx, kMarkingY, -23.8f, 5.4f, 0.22f);
    }
    // Pedestrian boarding crosswalk stripes behind platform (z = -10.5)
    setColor(kMarkingYellow);
    for (int i = -6; i <= 6; ++i) {
        drawPlaneAt(2.8f * static_cast<float>(i), kMarkingY, -10.5f, 1.3f, 1.6f);
    }

    // 4. Rear Apron Median Island (20 x 7 m at z = -39.5, breaks rear apron under 20x20 m)
    setColor(kConcreteMid);
    drawBoxAt(0.0f, kAsphaltY, -39.5f, 20.0f, 0.14f, 7.0f);
    setColor(kGrassColor);
    drawBoxAt(0.0f, kAsphaltY + 0.14f, -39.5f, 18.6f, 0.04f, 5.6f);

    // 5. Arrival Plaza (z +25..+37), Gate Flanking Sidewalks, Central Path, Side Paths, and Rear Concourse
    setColor(kPlazaStone);
    drawPlaneAt(0.0f, kPlazaY, 31.0f, 48.0f, 12.0f);       // Arrival Plaza: x -24..+24, z +25..+37

    setColor(kWalkwayStone);
    const float gateSwW = kGateSidewalkOuterX - kGateRoadHalfW;
    const float gateSwX = (kGateSidewalkOuterX + kGateRoadHalfW) * 0.5f;
    drawPlaneAt(-gateSwX, kWalkwayY, 47.25f, gateSwW, 5.5f);  // Gate Left Sidewalk: x -5.25..-3.90
    drawPlaneAt(gateSwX, kWalkwayY, 47.25f, gateSwW, 5.5f);   // Gate Right Sidewalk: x +3.90..+5.25
    drawPlaneAt(0.0f, kWalkwayY, 30.0f, 11.0f, 14.0f);        // Central Plaza Walkway: x -5.5..+5.5, z +23..+37
    drawPlaneAt(-18.5f, kWalkwayY, 15.0f, 5.0f, 20.0f);       // Left side path: x -21..-16, z +5..+25
    drawPlaneAt(18.5f, kWalkwayY, 15.0f, 5.0f, 20.0f);        // Right side path: x +16..+21, z +5..+25

    setColor(kPlazaStone);
    drawPlaneAt(0.0f, kConcourseY, 4.0f, 48.0f, 6.0f);        // Rear Concourse: x -24..+24, z +1..+7

    // 6. Front landscaped planter beds flanking the gate sidewalks (outside x in [-5.5, +5.5])
    for (const float fx : {-11.5f, 11.5f}) {
        setColor(kConcreteLight);
        drawBoxAt(fx, kLawnY, 47.3f, 7.6f, 0.28f, 2.4f);
        setColor(kGrassColor);
        drawBoxAt(fx, kLawnY + 0.28f, 47.3f, 6.8f, 0.05f, 1.6f);
    }
}

void drawMainTerminalHierarchy(const InteriorTextures& interiorTextures, GLuint interiorList, GLuint groundShellList,
                               GLuint upperList, float daylight) {
    // Level 1 (Root): TerminalRoot frame in plot-local space
    glPushMatrix();
    glTranslatef(kTerminalCenterX, kTerminalPlinthY, kTerminalCenterZ);

    // Level 2A: Ground-floor interior + open shell illuminated by local interior lights
    enableInteriorLighting(daylight);
    if (interiorList != 0) {
        glCallList(interiorList);
    } else {
        drawTerminalInterior(interiorTextures);
    }
    if (groundShellList != 0) {
        glCallList(groundShellList);
    } else {
        drawTerminalGroundShell();
    }
    disableInteriorLighting();

    // Level 2B..2D: Plinth, 2nd floor, entrance canopy, and penthouse
    if (upperList != 0) {
        glCallList(upperList);
    } else {
        drawTerminalUpperHierarchy();
    }

    glPopMatrix();
}

void drawCoveredBoardingPlatform() {
    glPushMatrix();
    glTranslatef(kPlatformCenterX, 0.0f, kPlatformCenterZ);

    // 1. Raised concrete platform deck (44 x 10 m, y = 0 .. 0.25 m)
    setColor(kConcreteLight);
    drawBoxAt(0.0f, 0.0f, 0.0f, kPlatformWidth, kPlatformDeckY, kPlatformDepth);

    // 2 & 3. Safety tactile edge strips along bus side (-z) and concourse side (+z)
    setColor(kMarkingYellow);
    drawBoxAt(0.0f, kPlatformDeckY, -4.75f, kPlatformWidth - 0.4f, 0.02f, 0.40f);
    drawBoxAt(0.0f, kPlatformDeckY, 4.75f, kPlatformWidth - 0.4f, 0.02f, 0.40f);

    // 4, 5, 6. Three custom access ramps (central concourse ramp + left/right end ramps)
    setColor(kPlazaStone);
    glPushMatrix();
    glTranslatef(0.0f, kConcourseY, 6.0f);
    drawAccessRamp(12.0f, kPlatformDeckY - kConcourseY, 2.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-23.0f, kAsphaltY, 0.0f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    drawAccessRamp(4.0f, kPlatformDeckY - kAsphaltY, 2.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(23.0f, kAsphaltY, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawAccessRamp(4.0f, kPlatformDeckY - kAsphaltY, 2.0f);
    glPopMatrix();

    // 7. Longitudinal steel spine beam at canopy height
    setColor(kSteelDark);
    drawBoxAt(0.0f, 4.68f, 0.0f, kPlatformWidth - 2.0f, 0.24f, 0.45f);

    // 8. Custom handcrafted Wave Canopy Roof (45 x 10.6 m, 4 waves = 34 closed faces)
    setColor(kTransitBlue);
    glPushMatrix();
    glTranslatef(0.0f, kPlatformRoofY + 0.22f, 0.0f);
    drawWaveCanopySegment(kPlatformWidth + 1.0f, kPlatformDepth + 0.6f, 0.26f, 4);
    glPopMatrix();

    // 9 & 10. Two departure bay gate totems for Bay 1 (x = -10) and Bay 2 (x = +10)
    for (const float bx : {-10.0f, 10.0f}) {
        setColor(kSteelDark);
        drawBoxAt(bx, kPlatformDeckY, -4.1f, 0.22f, 2.4f, 0.22f);
        setColor(kTransitOrange);
        drawBoxAt(bx, kPlatformDeckY + 2.0f, -4.1f, 1.6f, 0.65f, 0.28f);
    }

    glPopMatrix();
}

void drawTicketKiosk() {
    glPushMatrix();
    glTranslatef(kKioskCenterX, kPlazaY, kKioskCenterZ);

    // 1. Stepped base pad
    setColor(kConcreteMid);
    drawBoxAt(0.0f, 0.0f, 0.0f, 6.4f, 0.16f, 5.4f);

    // 2. Main booth body
    setColor(kConcreteLight);
    drawBoxAt(0.0f, 0.16f, 0.0f, 5.6f, 2.95f, 4.6f);

    // 3 & 4. Two corner structural accent pillars
    setColor(kTransitBlue);
    drawBoxAt(-2.85f, 0.16f, 2.35f, 0.36f, 3.10f, 0.36f);
    drawBoxAt(2.85f, 0.16f, 2.35f, 0.36f, 3.10f, 0.36f);

    // 5. Service counter ledge facing +z plaza
    setColor(kWoodWarm);
    drawBoxAt(0.0f, 1.05f, 2.45f, 4.4f, 0.14f, 0.55f);

    // 6 & 7. Two glazed ticket counter windows + central divider mullion
    setColor(kGlassTint);
    drawBoxAt(-1.15f, 1.19f, 2.32f, 1.8f, 1.25f, 0.08f);
    drawBoxAt(1.15f, 1.19f, 2.32f, 1.8f, 1.25f, 0.08f);
    setColor(kSteelDark);
    drawBoxAt(0.0f, 1.19f, 2.33f, 0.18f, 1.25f, 0.12f);

    // 8. Overhanging roof slab + fascia sign header
    setColor(kSteelDark);
    drawBoxAt(0.0f, 3.11f, 0.0f, 6.6f, 0.28f, 5.6f);
    setColor(kTransitOrange);
    drawBoxAt(0.0f, 3.39f, 2.25f, 4.6f, 0.52f, 0.26f);

    // 9. Pivot Rotation #2 - Folding sun awning rotated -28 deg around top wall hinge p = (0, 2.65, 2.32).
    {
        const float px = 0.0f;
        const float py = 2.65f;
        const float pz = 2.32f;
        glPushMatrix();
        glTranslatef(px, py, pz);                  // T(p)
        glRotatef(-28.0f, 1.0f, 0.0f, 0.0f);       // R: tilt awning downward over counter
        glTranslatef(-px, -py, -pz);               // T(-p)
        setColor(kTransitOrange);
        drawBoxAt(0.0f, 2.60f, 3.10f, 4.8f, 0.10f, 1.55f);
        glPopMatrix();
    }

    glPopMatrix();
}

void drawWaitingPavilion() {
    glPushMatrix();
    glTranslatef(kWaitPavilionX, kPlazaY, kWaitPavilionZ);

    // 1. Raised pavilion floor pad
    setColor(kConcreteMid);
    drawBoxAt(0.0f, 0.0f, 0.0f, 8.2f, 0.12f, 5.2f);

    // 2..5. Four steel corner support posts
    setColor(kSteelDark);
    for (const float px : {-3.6f, 3.6f}) {
        for (const float pz : {-2.1f, 2.1f}) {
            drawBoxAt(px, 0.12f, pz, 0.22f, 3.10f, 0.22f);
        }
    }

    // 6. Rear glass windbreak & 7, 8. Two side glass windbreaks
    setColor(kGlassTint);
    drawBoxAt(0.0f, 0.25f, -2.1f, 6.9f, 2.35f, 0.08f);
    drawBoxAt(-3.6f, 0.25f, 0.0f, 0.08f, 2.35f, 3.9f);
    drawBoxAt(3.6f, 0.25f, 0.0f, 0.08f, 2.35f, 3.9f);

    // 9. Route map information board
    setColor(kTransitBlue);
    drawBoxAt(0.0f, 0.90f, -1.96f, 2.8f, 1.45f, 0.14f);

    // 10 & 11. Sloped modern canopy roof (non-Y rotation) + orange transit trim
    glPushMatrix();
    glTranslatef(0.0f, 3.25f, 0.0f);
    glRotatef(-7.0f, 1.0f, 0.0f, 0.0f);
    setColor(kConcreteLight);
    shapes::box(8.8f, 0.22f, 5.8f);
    setColor(kTransitOrange);
    drawBoxAt(0.0f, 0.11f, 2.80f, 8.8f, 0.14f, 0.22f);
    glPopMatrix();

    glPopMatrix();
}

void drawTerminalSignPylon() {
    glPushMatrix();
    glTranslatef(kLandmarkX, kPlazaY, kLandmarkZ);

    // 1 & 2. Two-tier stepped monument plinth
    setColor(kConcreteMid);
    drawBoxAt(0.0f, 0.0f, 0.0f, 3.2f, 0.30f, 1.8f);
    setColor(kConcreteLight);
    drawBoxAt(0.0f, 0.30f, 0.0f, 2.6f, 0.30f, 1.3f);

    // 3 & 4. Twin vertical steel pylon masts
    setColor(kSteelDark);
    drawBoxAt(-0.95f, 0.60f, 0.0f, 0.32f, 5.20f, 0.42f);
    drawBoxAt(0.95f, 0.60f, 0.0f, 0.32f, 5.20f, 0.42f);

    // 5. Vertical sign blade & 6. Horizontal header panel
    setColor(kTransitBlue);
    drawBoxAt(0.0f, 1.40f, 0.0f, 1.55f, 3.60f, 0.26f);
    setColor(kTransitOrange);
    drawBoxAt(0.0f, 4.35f, 0.0f, 2.80f, 0.80f, 0.36f);

    // 7 & 8. Top transit ring emblem & beacon sphere (height reaches 6.5 m)
    setColor(kTransitOrange);
    glPushMatrix();
    glTranslatef(0.0f, 5.85f, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    shapes::torus(0.55f, 0.10f, 14, 8);
    glPopMatrix();

    setColor(kLampGlow);
    glPushMatrix();
    glTranslatef(0.0f, 5.85f, 0.0f);
    glScalef(0.28f, 0.35f, 0.22f);  // non-uniform scale
    shapes::sphere(1.0f, 10, 6);
    glPopMatrix();

    glPopMatrix();
}

void drawBusLaneBoomBarrier() {
    glPushMatrix();
    glTranslatef(kBarrierX, kAsphaltY, kBarrierZ);

    // 1. Concrete control island curb
    setColor(kConcreteMid);
    drawBoxAt(-2.2f, 0.0f, 0.0f, 0.90f, 0.20f, 1.10f);

    // 2. Barrier motor housing pedestal
    setColor(kTransitOrange);
    drawBoxAt(-2.2f, 0.20f, 0.0f, 0.48f, 0.95f, 0.48f);

    // 3. Hinge cap cylinder
    setColor(kSteelDark);
    glPushMatrix();
    glTranslatef(-2.2f, 0.95f, 0.25f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    shapes::cylinder(0.12f, 0.50f, 10, true);
    glPopMatrix();

    // 4. Pivot Rotation #3 - Boom barrier arm raised +35 deg around hinge p = (-2.2, 0.95, 0.0).
    {
        const float px = -2.2f;
        const float py = 0.95f;
        const float pz = 0.0f;
        glPushMatrix();
        glTranslatef(px, py, pz);                  // T(p)
        glRotatef(35.0f, 0.0f, 0.0f, 1.0f);        // R: lift arm around Z axis
        glTranslatef(-px, -py, -pz);               // T(-p)
        for (int s = 0; s < 6; ++s) {
            setColor(s % 2 == 0 ? Rgb{0.88f, 0.20f, 0.18f} : kMarkingWhite);
            drawBoxAt(-1.8f + 0.72f * static_cast<float>(s), 0.91f, 0.0f, 0.70f, 0.08f, 0.08f);
        }
        glPopMatrix();
    }

    glPopMatrix();
}

void drawVehicleAccessSigns(const InteriorTextures& textures) {
    drawRoadSignPost(kEntrySignX, kEntrySignZ, 0.0f, textures.busEntrySign, {0.18f, 0.70f, 0.36f});
    drawRoadSignPost(kExitSignX, kExitSignZ, 0.0f, textures.busExitSign, kTransitOrange);
}

}  // namespace team18
