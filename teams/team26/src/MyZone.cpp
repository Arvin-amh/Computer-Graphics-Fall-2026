#include <citylab/CityLab.h>

#include <array>
#include <cmath>
#include <utility>
#include <vector>

#include "Furniture.h"
#include "CustomGeometry.h"
#include "Turbine.h"
#include "Structures.h"
#include "Mechanisms.h"
#include "Bonus.h"

namespace team26 {
using namespace citylab;

constexpr float kGrassY = 0.01f;
constexpr float kRoadY = 0.025f;
constexpr float kPavingY = 0.035f;
constexpr float kPoolY = 0.06f;
constexpr float kRoadWidth = 4.0f;
constexpr float kCrossRoadSpacing = 22.0f;
constexpr float kEdgeInset = 1.0f;
constexpr float kBuildingXFraction = 0.56f;
// Bonus 1: switch to false to draw the same scene without the display list (timing comparison).
constexpr bool kUseDisplayList = true;
// Night lamps look like the boulevard lamps: glowing head, additive pool on the ground, halo.
constexpr float kEntrancePoolRadius = 7.0f;
constexpr float kServicePoolRadius = 5.5f;
constexpr float kHaloSize = 1.0f;
constexpr int kGlowTextureSize = 64;
// Aviation beacons: on for kBeaconOnSeconds at the start of every kBeaconPeriodSeconds.
constexpr float kBeaconPeriodSeconds = 1.5f;
constexpr float kBeaconOnSeconds = 0.4f;
constexpr float kBeaconHaloSize = 1.8f;

const glm::vec3 kGrassColor{0.26f, 0.45f, 0.21f};
const glm::vec3 kRoadColor{0.23f, 0.29f, 0.32f};
const glm::vec3 kPavingColor{0.77f, 0.79f, 0.72f};

struct Surface {
    glm::vec3 center;
    glm::vec2 size;
    glm::vec3 color;
};

struct Placement {
    glm::vec3 position;
    float yaw = 0.0f;
    float scale = 1.0f;
};

struct BuildingSite {
    Placement root;
    glm::vec2 footprint;
};

// One lamp's light: where the head is, and how wide its pool of light on the ground is.
struct LampLight {
    glm::vec3 head;
    float poolRadius;
};

struct Rail {
    glm::vec3 center;
    glm::vec3 size;
};

void applyPlacement(const Placement& placement) {
    glTranslatef(placement.position.x, placement.position.y, placement.position.z);
    glRotatef(placement.yaw, 0.0f, 1.0f, 0.0f);
    glScalef(placement.scale, placement.scale, placement.scale);
}

void drawSurface(const Surface& surface) {
    glColor3f(surface.color.r, surface.color.g, surface.color.b);
    glPushMatrix();
    glTranslatef(surface.center.x, surface.center.y, surface.center.z);
    glScalef(surface.size.x, 1.0f, surface.size.y);
    shapes::plane(1.0f, 1.0f);
    glPopMatrix();
}

glm::mat4 placementMatrix(const Placement& placement) {
    glm::mat4 matrix = glm::translate(glm::mat4(1.0f), placement.position);
    matrix = glm::rotate(matrix, glm::radians(placement.yaw), glm::vec3(0.0f, 1.0f, 0.0f));
    return glm::scale(matrix, glm::vec3(placement.scale));
}

// Init only: transform all eight corners, including for rotated roots.
void addLocalCollider(Context& ctx, const glm::mat4& root,
                      const glm::vec3& low, const glm::vec3& high) {
    glm::vec3 minimum(1.0e6f);
    glm::vec3 maximum(-1.0e6f);
    for (float x : {low.x, high.x}) {
        for (float y : {low.y, high.y}) {
            for (float z : {low.z, high.z}) {
                const glm::vec3 point(root * glm::vec4(x, y, z, 1.0f));
                minimum = glm::min(minimum, point);
                maximum = glm::max(maximum, point);
            }
        }
    }
    ctx.addCollider(minimum, maximum);
}

class WindFarmZone : public Zone {
public:
    void init(Context& ctx) override {
        const auto& plot = ctx.plot();
        halfWidth_ = plot.width * 0.5f;
        halfDepth_ = plot.depth * 0.5f;
        gateWidth_ = plot.gateWidth;
        surfaces_.clear();
        crossRoadZ_.clear();
        buildGroundLayout();
        buildSites();
        buildFurnitureLayout();
        buildTurbineLayout();
        bladeExhibit_ = {{gateWidth_ * 0.5f + 7.0f, 0.0f, halfDepth_ * 0.62f}, 0.0f, 1.0f};
        solarRoot_ = {{gateWidth_ * 0.5f + 7.0f, kSolarRootHeight, 9.0f}, 0.0f, 1.0f};
        solarSupports_ = prepareSolarSupports();
        vertexMarker_ = glm::vec3(placementMatrix(solarRoot_) * glm::vec4(kHandCalculatedVertex, 1.0f));
        buildFeatureLayout();
        buildSiteDetails();
        glowTexture_ = createGlowTexture(ctx);
        beacons_.clear();
        for (const auto& turbine : turbines_) {
            const glm::mat4 root = placementMatrix(farmRoot_) *
                                   placementMatrix(Placement{turbine.position, turbine.yaw, 1.0f});
            beacons_.push_back(glm::vec3(root * glm::vec4(aviationBeaconLocal(turbine), 1.0f)));
        }
        registerColliders(ctx);
        // Bonus 1: everything that never changes is recorded once.
        staticList_ = glGenLists(1);
        glNewList(staticList_, GL_COMPILE);
        drawStaticScene();
        glEndList();
    }

    void draw(const Context& ctx) const override {
        const float night = glm::clamp(1.6f * (1.0f - ctx.frame().daylight), 0.0f, 1.0f);
        if (kUseDisplayList) {
            glCallList(staticList_);
        } else {
            drawStaticScene();
        }
        drawLampHeads(night);  // the parts that change with the time of day
        drawLampGlow(night, ctx.frame().cameraPosition);
        drawBeacons(static_cast<float>(ctx.frame().time), ctx.frame().cameraPosition);
    }

private:
    // All static geometry, in one place so it can be recorded in a display list.
    void drawStaticScene() const {
        drawGroundAndPaths();
        drawFurniture();
        drawLearningExhibits();
        drawFeatures();
        drawFarm();
        drawBuildings();
        drawSiteDetails();
        drawVertexMarker(vertexMarker_);
    }

    // A soft white radial gradient; alpha falls off with distance from the centre.
    static GLuint createGlowTexture(Context& ctx) {
        std::vector<unsigned char> pixels(static_cast<std::size_t>(kGlowTextureSize * kGlowTextureSize * 4));
        for (int y = 0; y < kGlowTextureSize; ++y) {
            for (int x = 0; x < kGlowTextureSize; ++x) {
                const float dx = (x + 0.5f) / kGlowTextureSize * 2.0f - 1.0f;
                const float dy = (y + 0.5f) / kGlowTextureSize * 2.0f - 1.0f;
                const float fade = glm::clamp(1.0f - std::sqrt(dx * dx + dy * dy), 0.0f, 1.0f);
                const std::size_t i = static_cast<std::size_t>((y * kGlowTextureSize + x) * 4);
                pixels[i] = pixels[i + 1] = pixels[i + 2] = 255;
                pixels[i + 3] = static_cast<unsigned char>(255.0f * fade * fade);
            }
        }
        TextureOptions options;
        options.repeat = false;
        options.mipmaps = false;
        return ctx.createTexture(kGlowTextureSize, kGlowTextureSize, pixels.data(), options);
    }

    // Additive light pools on the ground and halos around the lamp heads (no real lights).
    void drawLampGlow(float night, const glm::vec3& camera) const {
        if (night < 0.02f || glowTexture_ == 0) return;
        glDisable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, glowTexture_);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glDepthMask(GL_FALSE);
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(-3.0f, -6.0f);

        glColor4f(1.0f, 0.86f, 0.64f, 0.55f * night);
        glBegin(GL_QUADS);
        for (const LampLight& lamp : lampLights_) {
            const float r = lamp.poolRadius;
            glTexCoord2f(0, 0); glVertex3f(lamp.head.x - r, kPoolY, lamp.head.z + r);
            glTexCoord2f(1, 0); glVertex3f(lamp.head.x + r, kPoolY, lamp.head.z + r);
            glTexCoord2f(1, 1); glVertex3f(lamp.head.x + r, kPoolY, lamp.head.z - r);
            glTexCoord2f(0, 1); glVertex3f(lamp.head.x - r, kPoolY, lamp.head.z - r);
        }
        glEnd();

        glColor4f(1.0f, 0.92f, 0.78f, 0.5f * night);
        glBegin(GL_QUADS);
        for (const LampLight& lamp : lampLights_) {
            // Billboard: the quad's right axis is perpendicular to the view direction.
            glm::vec3 toCamera = camera - lamp.head;
            toCamera.y = 0.0f;
            const float length = glm::length(toCamera);
            if (length < 0.001f) continue;
            const glm::vec3 right = glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), toCamera / length) * kHaloSize;
            const glm::vec3 up(0.0f, kHaloSize, 0.0f);
            const glm::vec3 c = lamp.head;
            glTexCoord2f(0, 0); glVertex3f(c.x - right.x - up.x, c.y - up.y, c.z - right.z - up.z);
            glTexCoord2f(1, 0); glVertex3f(c.x + right.x - up.x, c.y - up.y, c.z + right.z - up.z);
            glTexCoord2f(1, 1); glVertex3f(c.x + right.x + up.x, c.y + up.y, c.z + right.z + up.z);
            glTexCoord2f(0, 1); glVertex3f(c.x - right.x + up.x, c.y + up.y, c.z - right.z + up.z);
        }
        glEnd();
    }

    // Red aviation lights on top of the turbine antennas; all blink together.
    void drawBeacons(float time, const glm::vec3& camera) const {
        const bool lit = std::fmod(time, kBeaconPeriodSeconds) < kBeaconOnSeconds;
        const GLfloat on[4] = {1.0f, 0.12f, 0.06f, 1.0f};
        const GLfloat off[4] = {0.10f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, lit ? on : off);
        glColor3f(0.55f, 0.05f, 0.05f);
        for (const glm::vec3& p : beacons_) {
            glPushMatrix();
            glTranslatef(p.x, p.y, p.z);
            shapes::sphere(turbine_detail::kBeaconRadius, 10, 6);
            glPopMatrix();
        }
        const GLfloat none[4] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, none);
        if (!lit || glowTexture_ == 0) return;

        glDisable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, glowTexture_);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glDepthMask(GL_FALSE);
        glColor4f(1.0f, 0.12f, 0.06f, 0.9f);
        glBegin(GL_QUADS);
        for (const glm::vec3& c : beacons_) {
            glm::vec3 toCamera = camera - c;
            toCamera.y = 0.0f;
            const float length = glm::length(toCamera);
            if (length < 0.001f) continue;
            const glm::vec3 right = glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), toCamera / length) * kBeaconHaloSize;
            const float up = kBeaconHaloSize;
            glTexCoord2f(0, 0); glVertex3f(c.x - right.x, c.y - up, c.z - right.z);
            glTexCoord2f(1, 0); glVertex3f(c.x + right.x, c.y - up, c.z + right.z);
            glTexCoord2f(1, 1); glVertex3f(c.x + right.x, c.y + up, c.z + right.z);
            glTexCoord2f(0, 1); glVertex3f(c.x - right.x, c.y + up, c.z - right.z);
        }
        glEnd();
    }

    void drawLampHeads(float night) const {
        for (const auto& lamp : lamps_) {
            glPushMatrix(); applyPlacement(lamp); drawLampHead(night); glPopMatrix();
        }
    }

    // A road along z from zLow to zHigh, cut into pieces between the cross roads.
    void addVerticalRoad(float x, float width, float zLow, float zHigh) {
        std::vector<std::pair<float, float>> pieces{{zLow, zHigh}};
        for (float roadZ : crossRoadZ_) {
            const float bandLow = roadZ - kRoadWidth * 0.5f;
            const float bandHigh = roadZ + kRoadWidth * 0.5f;
            std::vector<std::pair<float, float>> next;
            for (const auto& piece : pieces) {
                if (bandHigh <= piece.first || bandLow >= piece.second) {
                    next.push_back(piece);
                    continue;
                }
                if (bandLow > piece.first) next.push_back({piece.first, bandLow});
                if (bandHigh < piece.second) next.push_back({bandHigh, piece.second});
            }
            pieces = next;
        }
        for (const auto& piece : pieces) {
            surfaces_.push_back({{x, kRoadY, (piece.first + piece.second) * 0.5f},
                                 {width, piece.second - piece.first}, kRoadColor});
        }
    }

    void buildGroundLayout() {
        surfaces_.push_back({{0.0f, kGrassY, 0.0f},
                             {2.0f * halfWidth_, 2.0f * halfDepth_}, kGrassColor});
        const float roadLength = 2.0f * (halfWidth_ - kEdgeInset);
        const float firstCrossRoad = halfDepth_ - 8.0f;
        for (float z = firstCrossRoad; z >= -halfDepth_ + 3.0f; z -= kCrossRoadSpacing) {
            crossRoadZ_.push_back(z);
            surfaces_.push_back({{0.0f, kRoadY, z}, {roadLength, kRoadWidth}, kRoadColor});
        }
        // Vertical roads stop at the cross roads, so no two road pieces ever overlap
        // (overlapping coplanar surfaces flicker).
        const float sideRoadX = halfWidth_ * 0.88f;
        const float lastCrossRoad = crossRoadZ_.back();
        for (float side : {-1.0f, 1.0f}) {
            addVerticalRoad(side * sideRoadX, kRoadWidth, lastCrossRoad, firstCrossRoad);
        }
        // The entrance axis ends at the landmark's approach.
        const float axisBack = -2.0f;
        addVerticalRoad(0.0f, gateWidth_, axisBack, halfDepth_);
        surfaces_.push_back({{0.0f, kPavingY, -6.2f}, {3.0f, 8.4f}, kPavingColor});
    }

    void buildSites() {
        const float x = halfWidth_ * kBuildingXFraction;
        const float frontZ = halfDepth_ * 0.62f;
        const float serviceZ = halfDepth_ * 0.12f;
        buildings_ = {{
            {Placement{{-x, 0.0f, frontZ}}, {14.0f, 12.0f}},
            {Placement{{-x, 0.0f, serviceZ}}, {16.0f, 12.0f}},
            {Placement{{ x, 0.0f, frontZ}}, {14.0f, 10.0f}},
            {Placement{{ x, 0.0f, serviceZ}}, {14.0f, 12.0f}}
        }};
        for (const auto& site : buildings_) {
            const auto& p = site.root.position;
            surfaces_.push_back({{p.x, kPavingY, p.z}, site.footprint + glm::vec2(1.0f), kPavingColor});
            const float doorZ = p.z + site.footprint.y * 0.5f;
            float roadZ = crossRoadZ_.front();
            for (float candidate : crossRoadZ_) {
                if (candidate >= doorZ && candidate < roadZ) roadZ = candidate;
            }
            surfaces_.push_back({{p.x, kPavingY, (doorZ + roadZ) * 0.5f},
                                 {3.0f, roadZ - doorZ}, kPavingColor});
        }
    }

    void drawGroundAndPaths() const {
        for (const auto& surface : surfaces_) drawSurface(surface);
    }

    void buildFurnitureLayout() {
        trees_.clear();
        lamps_.clear();
        lampLights_.clear();
        constexpr float kTreePitch = 16.0f;
        int index = 0;
        for (float side : {-1.0f, 1.0f}) {
            for (float z = halfDepth_ - 15.0f; z > -halfDepth_ + 5.0f; z -= kTreePitch) {
                trees_.push_back({{side * (halfWidth_ - 2.0f), 0.0f, z},
                                  17.0f * index, 0.80f + 0.08f * (index % 3)});
                ++index;
            }
            for (float z : {42.0f, 20.0f, -2.0f}) {
                lamps_.push_back({{side * 6.8f, 0.0f, z + 3.0f}, -side * 90.0f,
                                  0.95f + 0.05f * (index++ % 2)});
                lampLights_.push_back({glm::vec3(placementMatrix(lamps_.back()) *
                                                 glm::vec4(kLampLightLocal, 1.0f)),
                                       kEntrancePoolRadius});
            }
            for (float z : {-24.0f, -44.0f}) {
                lamps_.push_back({{side * (halfWidth_ * 0.88f - 3.0f), 0.0f, z},
                                  side * 90.0f, 0.95f});
                lampLights_.push_back({glm::vec3(placementMatrix(lamps_.back()) *
                                                 glm::vec4(kLampLightLocal, 1.0f)),
                                       kServicePoolRadius});
            }
        }
    }

    void drawFurniture() const {
        for (const auto& tree : trees_) {
            glPushMatrix(); applyPlacement(tree); drawTree(); glPopMatrix();
        }
        for (const auto& lamp : lamps_) {
            glPushMatrix(); applyPlacement(lamp); drawLampBody(); glPopMatrix();
        }
    }

    void drawLearningExhibits() const {
        glPushMatrix();
        applyPlacement(bladeExhibit_);
        glColor3f(0.70f, 0.73f, 0.69f);
        shapes::cylinder(1.2f, 0.25f, 16);
        glTranslatef(0.0f, 0.25f, 0.0f);
        glRotatef(-12.0f, 0.0f, 0.0f, 1.0f);
        glScalef(1.8f, 4.6f, 1.0f);
        glColor3f(0.93f, 0.96f, 0.91f);
        drawBladeSection();
        glPopMatrix();

        glPushMatrix();
        applyPlacement(solarRoot_);
        drawSolarStation(solarSupports_);
        glPopMatrix();
    }

    // Bonus objects: recursive trees, energy tanks (surface of revolution), shear sculpture.
    void buildFeatureLayout() {
        groves_.clear();
        tanks_.clear();
        const float gateEdge = gateWidth_ * 0.5f;
        // Recursive trees: a symmetric rule, two per row, one scale step per tree.
        int index = 0;
        for (float z : {-12.0f, -35.0f}) {
            for (float side : {-1.0f, 1.0f}) {
                groves_.push_back({{side * 12.0f, 0.0f, z}, 47.0f * index, 0.95f + 0.07f * (index % 3)});
                ++index;
            }
        }
        // Energy tanks beside the garage on a small paved service strip.
        tankSurface_ = buildRevolvedSurface(energyTankProfile(), kTankSlices);
        constexpr std::array<float, 2> kTankZ{{4.0f, 11.5f}};
        constexpr std::array<float, 2> kTankScale{{1.0f, 0.75f}};
        const float tankX = -(gateEdge + 6.0f);
        for (std::size_t i = 0; i < kTankZ.size(); ++i) {
            tanks_.push_back({{tankX, 0.0f, kTankZ[i]}, 0.0f, kTankScale[i]});
        }
        surfaces_.push_back({{tankX, kPavingY, 9.0f}, {4.6f, 18.0f}, kPavingColor});
        // Sculpture mirrors the blade exhibit on the other side of the entrance axis.
        sculpture_ = {{-(gateEdge + 7.0f), 0.0f, halfDepth_ * 0.62f}, 0.0f, 1.0f};
    }

    void drawFeatures() const {
        for (const auto& tree : groves_) {
            glPushMatrix(); applyPlacement(tree); drawRecursiveTree(); glPopMatrix();
        }
        for (const auto& tank : tanks_) {
            glPushMatrix(); applyPlacement(tank); drawEnergyTank(tankSurface_); glPopMatrix();
        }
        glPushMatrix();
        applyPlacement(sculpture_);
        drawWindSculpture();
        glPopMatrix();
    }

    void buildTurbineLayout() {
        const float sideX = halfWidth_ * 0.62f;
        const std::array<glm::vec3, 5> positions{{
            {0.0f, 0.0f, -halfDepth_ * 0.24f},
            {-sideX, 0.0f, -halfDepth_ * 0.36f},
            {sideX, 0.0f, -halfDepth_ * 0.36f},
            {-sideX, 0.0f, -halfDepth_ * 0.74f},
            {sideX, 0.0f, -halfDepth_ * 0.74f}
        }};
        constexpr std::array<float, 5> kHeights{{24.0f, 18.0f, 20.0f, 19.0f, 21.0f}};
        constexpr std::array<float, 5> kLengths{{8.0f, 6.2f, 6.5f, 6.3f, 6.6f}};
        constexpr std::array<float, 5> kYaws{{0.0f, 8.0f, -12.0f, 10.0f, -8.0f}};
        constexpr std::array<float, 5> kRotorAngles{{12.0f, 31.0f, -18.0f, 23.0f, -9.0f}};
        constexpr float kWidthRatio = 0.72f;
        constexpr float kDepthRatio = 2.0f / 3.0f;
        for (std::size_t i = 0; i < turbines_.size(); ++i) {
            auto& turbine = turbines_[i];
            turbine.position = positions[i];
            turbine.yaw = kYaws[i];
            turbine.towerHeight = kHeights[i];
            turbine.rotorAngle = kRotorAngles[i];
            turbine.showHatch = true;
            const float length = kLengths[i] / 4.0f;
            float width = 1.3f;
            float depth = 1.0f;
            for (std::size_t segment = 0; segment < turbine.segments.size(); ++segment) {
                turbine.segments[segment] = {{width, length, depth},
                                             {0.0f, length * static_cast<float>(segment), 0.0f}};
                width *= kWidthRatio;
                depth *= kDepthRatio;
            }
            prepareTurbine(turbine);
            if (i != 0) {
                const float frontOfBase = turbine.position.z + 1.6f;  // Overlap the pedestal rim.
                float roadZ = crossRoadZ_.front();
                for (float candidate : crossRoadZ_) {
                    if (candidate >= frontOfBase && candidate < roadZ) roadZ = candidate;
                }
                surfaces_.push_back({{turbine.position.x, kPavingY, (frontOfBase + roadZ) * 0.5f},
                                     {2.0f, roadZ - frontOfBase}, kPavingColor});
            }
        }
    }

    void drawFarm() const {
        glPushMatrix();
        applyPlacement(farmRoot_);
        for (const auto& turbine : turbines_) drawTurbine(turbine);
        glPopMatrix();
    }

    void drawBuildings() const {
        using DrawStructure = void (*)();
        constexpr std::array<DrawStructure, 4> kDrawers{{
            drawControlBuilding, drawMaintenanceGarage, drawVisitorCenter, drawSubstation
        }};
        for (std::size_t i = 0; i < buildings_.size(); ++i) {
            glPushMatrix();
            applyPlacement(buildings_[i].root);
            kDrawers[i]();
            glPopMatrix();
        }
    }

    void registerColliders(Context& ctx) const {
        constexpr std::array<glm::vec3, 3> kBodyMin{{
            {-6.2f, 0.18f, -4.9f}, {-7.0f, 0.18f, -5.0f}, {-6.0f, 0.18f, -4.2f}
        }};
        constexpr std::array<glm::vec3, 3> kBodyMax{{
            {6.2f, 7.18f, 3.7f}, {7.0f, 4.48f, 4.0f}, {6.0f, 3.08f, 2.8f}
        }};
        for (std::size_t i = 0; i < buildings_.size(); ++i) {
            const auto& site = buildings_[i];
            const glm::mat4 root = placementMatrix(site.root);
            const glm::vec2 half = site.footprint * 0.5f;
            addLocalCollider(ctx, root, {-half.x, 0.0f, -half.y}, {half.x, 0.18f, half.y});
            if (i < kBodyMin.size()) addLocalCollider(ctx, root, kBodyMin[i], kBodyMax[i]);
            if (i == 0 || i == 2) {
                const float columnX = i == 0 ? 1.75f : 2.1f;
                const float columnZ = i == 0 ? 5.3f : 4.5f;
                for (float x : {-columnX, columnX}) {
                    addLocalCollider(ctx, root, {x - 0.08f, 0.18f, columnZ - 0.08f},
                                     {x + 0.08f, 2.6f, columnZ + 0.08f});
                }
            }
            if (i == 3) {
                for (float x : {-3.0f, 3.0f}) {
                    addLocalCollider(ctx, root, {x - 1.6f, 0.2f, -2.82f},
                                     {x + 1.6f, 3.46f, 1.22f});
                }
                addLocalCollider(ctx, root, {-1.0f, 0.2f, 3.2f}, {1.0f, 1.6f, 4.3f});
            }
        }
        for (const auto& turbine : turbines_) {
            const Placement turbineRoot{turbine.position, turbine.yaw, 1.0f};
            const glm::mat4 root = placementMatrix(farmRoot_) * placementMatrix(turbineRoot);
            addLocalCollider(ctx, root, {-1.8f, 0.0f, -1.8f}, {1.8f, 0.28f, 1.8f});
            addLocalCollider(ctx, root, {-1.05f, 0.28f, -1.05f}, {1.05f, turbine.towerHeight, 1.05f});
        }
        for (const auto& tank : tanks_) {
            const glm::mat4 root = placementMatrix(tank);
            addLocalCollider(ctx, root, {-kTankRadius, 0.0f, -kTankRadius}, {kTankRadius, kTankHeight, kTankRadius + 1.2f});
        }
        for (const auto& tree : groves_) {
            addLocalCollider(ctx, placementMatrix(tree), {-0.3f, 0.0f, -0.3f}, {0.3f, 2.0f, 0.3f});  // trunk only
        }
        {
            // Each sheared slab is boxed over the x range that the shear sweeps.
            const glm::mat4 root = placementMatrix(sculpture_);
            addLocalCollider(ctx, root, {-1.3f, 0.0f, -1.3f}, {1.3f, 0.3f, 1.3f});
            for (const SculptureSlab& slab : kSculptureSlabs) {
                const float top = slab.bottom + slab.height;
                const float xLow = std::min(kSculptureShear * slab.bottom, kSculptureShear * top) - slab.halfWidth;
                const float xHigh = std::max(kSculptureShear * slab.bottom, kSculptureShear * top) + slab.halfWidth;
                addLocalCollider(ctx, root, {xLow, slab.bottom, -slab.halfWidth}, {xHigh, top, slab.halfWidth});
            }
        }
    }

    void addFenceRun(const glm::vec3& start, const glm::vec3& finish) {
        constexpr float kPostSpacing = 6.0f;
        constexpr float kRailThickness = 0.065f;
        const glm::vec3 delta = finish - start;
        const int spans = static_cast<int>(std::ceil(glm::length(delta) / kPostSpacing));
        const glm::vec3 step = delta / static_cast<float>(spans);
        for (int i = 0; i <= spans; ++i) {
            const glm::vec3 position = start + step * static_cast<float>(i);
            bool duplicate = false;
            for (const auto& post : fencePosts_) {
                if (glm::length(post.position - position) < 0.1f) duplicate = true;
            }
            if (!duplicate) fencePosts_.push_back({position, 0.0f, 1.0f});
            if (i == spans) continue;
            const glm::vec3 center = position + step * 0.5f;
            const glm::vec3 size{std::abs(step.x) + kRailThickness, kRailThickness,
                                 std::abs(step.z) + kRailThickness};
            for (float y : {0.65f, 1.30f}) rails_.push_back({center + glm::vec3(0.0f, y, 0.0f), size});
        }
    }

    void buildSiteDetails() {
        fencePosts_.clear();
        rails_.clear();
        const float x = halfWidth_ - kEdgeInset;
        const float z = halfDepth_ - kEdgeInset;
        const float opening = gateWidth_ * 0.5f + 0.55f;
        addFenceRun({-x, 0.0f, z}, {-opening, 0.0f, z});
        addFenceRun({opening, 0.0f, z}, {x, 0.0f, z});
        addFenceRun({-x, 0.0f, -z}, {x, 0.0f, -z});
        addFenceRun({-x, 0.0f, -z}, {-x, 0.0f, z});
        addFenceRun({x, 0.0f, -z}, {x, 0.0f, z});
        constexpr float kMarkingY = 0.045f;
        for (float markZ = halfDepth_ - 5.0f; markZ > 0.0f; markZ -= 6.0f) {
            surfaces_.push_back({{0.0f, kMarkingY, markZ}, {0.14f, 2.2f}, kCream});
        }
    }

    void drawSiteDetails() const {
        for (const auto& post : fencePosts_) {
            glPushMatrix(); applyPlacement(post); drawFencePost(); glPopMatrix();
        }
        for (const auto& rail : rails_) furnitureBox(rail.center, rail.size, kMetal);
    }

    float halfWidth_ = 0.0f;
    float halfDepth_ = 0.0f;
    float gateWidth_ = 0.0f;
    std::vector<Surface> surfaces_;
    std::vector<float> crossRoadZ_;
    std::array<BuildingSite, 4> buildings_{};
    std::vector<Placement> trees_;
    std::vector<Placement> lamps_;
    std::vector<Placement> groves_;
    std::vector<Placement> tanks_;
    std::vector<LampLight> lampLights_;
    GLuint glowTexture_ = 0;
    std::vector<glm::vec3> beacons_;
    RevolvedSurface tankSurface_{};
    Placement sculpture_{};
    GLuint staticList_ = 0;
    Placement bladeExhibit_{};
    Placement solarRoot_{};
    SolarSupports solarSupports_{};
    glm::vec3 vertexMarker_{};
    // Change only this root to move or turn the complete turbine group.
    Placement farmRoot_{{0.0f, 0.0f, 0.0f}, 0.0f, 1.0f};
    std::array<TurbineData, 5> turbines_{};
    std::vector<Placement> fencePosts_;
    std::vector<Rail> rails_;
};
}  // namespace team26

CITYLAB_REGISTER_ZONE(team26::WindFarmZone);
