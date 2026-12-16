#include <algorithm>
#include <array>
#include <cmath>

#include <citylab/CityLab.h>

#include "Buildings.h"
#include "Dimensions.h"
#include "Doors.h"
#include "Draw.h"
#include "Environment.h"

namespace team09 {

using namespace citylab;

namespace {
constexpr float kInteriorRange = 14.0f;

float distanceTo(const glm::vec3& eye, const Spot& centre, float halfW, float halfD) {
    const float dx = std::max(std::fabs(eye.x - centre.x) - halfW, 0.0f);
    const float dz = std::max(std::fabs(eye.z - centre.z) - halfD, 0.0f);
    return std::sqrt(dx * dx + dz * dz);
}

bool within(const glm::vec3& eye, const Spot& centre, float halfW, float halfD) {
    return std::fabs(eye.x - centre.x) < halfW && std::fabs(eye.z - centre.z) < halfD;
}
} 

class MyZone : public Zone {
public:
    void init(Context& ctx) override {
        environment_.init(ctx);  // ground, plaza, fountain, props, barrier, colliders
        layout_ = makeLayout(ctx.plot());
        exterior_ = compile([&] {
            drawTower(layout_);
            drawRestaurant(layout_);
            drawSpa(layout_);
            drawPoolArea(layout_);
        });
        for (int f = 0; f < dim::kFloors; ++f) {
            panes_[f] = compile([&] { drawTowerPanes(layout_, f); });
            floorInside_[f] = compile([&] { drawTowerFloor(layout_, f); });
            floorGlass_[f] = compile([&] {
                beginGlass();
                drawTowerGlass(layout_, f);
                endGlass();
            });
        }
        stairs_ = compile([&] { drawTowerStairs(layout_); });
        lobby_ = compile([&] { drawTowerLobby(layout_); });
        restaurantInside_ = compile([&] { drawRestaurantInterior(layout_); });
        spaInside_ = compile([&] { drawSpaInterior(layout_); });
        glass_ = compile([&] {
            beginGlass();
            drawTowerGlass(layout_, -1);
            drawRestaurantGlass(layout_);
            drawSpaGlass(layout_);
            drawPoolWater(layout_);
            endGlass();
        });
        addBuildingColliders(ctx, layout_);
        doors_.init();
        ctx.log("hello from " + ctx.teamId() + " on plot " + ctx.plot().id);
    }

    void update(const Frame& frame) override { doors_.update(layout_, frame.cameraPosition, frame.dt); }

    void draw(const Context& ctx) const override {
        const Frame& frame = ctx.frame();
        const glm::vec3& eye = frame.cameraPosition;
        const TowerSpot here = towerSpot(layout_, eye);
        setLights(frame.daylight, eye, here);
        environment_.draw(ctx);
        glCallList(exterior_);

        // Tower. Inside a floor only that floor is drawn; from the stair core
        // the floors above and below can be seen too.
        const bool nearTower = distanceTo(eye, layout_.tower, dim::kTowerHalfW, dim::kTowerHalfD) < kInteriorRange;
        int first = 0, last = -1;  // floors whose rooms are drawn (none by default)
        if (here.inside && here.floor >= 0) first = last = here.floor;
        if (here.inside && here.inStair) {
            first = std::max(here.floor - 1, 0);
            last = std::min(here.floor + 1, dim::kFloors - 1);
        }
        const int glassFloor = here.inside ? here.floor : -1;  // its windows become see-through
        for (int f = 0; f < dim::kFloors; ++f)
            if (f != glassFloor) glCallList(panes_[f]);
        if (nearTower) {
            glCallList(stairs_);
            if (!here.inside || here.floor < 0 || (here.inStair && here.floor == 0)) glCallList(lobby_);
        }
        for (int f = first; f <= last; ++f) glCallList(floorInside_[f]);

        if (distanceTo(eye, layout_.restaurant, dim::kRestHalfW, dim::kRestHalfD) < kInteriorRange)
            glCallList(restaurantInside_);
        if (distanceTo(eye, layout_.spa, dim::kSpaHalfW, dim::kSpaHalfD) < kInteriorRange) glCallList(spaInside_);
        doors_.draw(layout_, first, last);

        // Transparent glass: always last.
        if (glassFloor >= 0) glCallList(floorGlass_[glassFloor]);
        glCallList(glass_);
        if (showMarker_) drawVertexMarker(layout_);
    }

    void reset() override {
        doors_.reset();
        showMarker_ = false;
    }

    void onKey(int key) override {
        if (key == 'm') showMarker_ = !showMarker_;
    }

private:
    template <typename F>
    static GLuint compile(F&& drawIt) {
        const GLuint list = glGenLists(1);
        glNewList(list, GL_COMPILE);
        drawIt();
        glEndList();
        return list;
    }

    // One warm point light (GL_LIGHT1..4). Attenuation: 1 / (1 + linear d + quadratic d^2).
    static void pointLight(GLenum light, const glm::vec3& at, float strength, float linear, float quadratic,
                           float ambient = 0.0f) {
        const GLfloat position[4] = {at.x, at.y, at.z, 1.0f};
        const GLfloat diffuse[4] = {strength, 0.8f * strength, 0.55f * strength, 1.0f};
        const GLfloat fill[4] = {ambient, 0.85f * ambient, 0.65f * ambient, 1.0f};
        const GLfloat none[4] = {0.0f, 0.0f, 0.0f, 1.0f};
        glLightfv(light, GL_POSITION, position);
        glLightfv(light, GL_DIFFUSE, diffuse);
        glLightfv(light, GL_AMBIENT, fill);
        glLightfv(light, GL_SPECULAR, none);
        glLightf(light, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(light, GL_LINEAR_ATTENUATION, linear);
        glLightf(light, GL_QUADRATIC_ATTENUATION, quadratic);
        glEnable(light);
    }

    void setLights(float daylight, const glm::vec3& eye, const TowerSpot& here) const {
        const float night = 1.0f - daylight;
        const float indoor = 0.15f + 0.95f * night;  // by day the sun already lights the inside
        glm::vec3 lamp{layout_.tower.x, 4.0f, layout_.tower.z + dim::kTowerHalfD + 4.0f};  // under the canopy
        float ceilingY = 0.0f;
        if (here.inside) {
            ceilingY = here.floor < 0 ? dim::kLobbyHeight - dim::kSlab : dim::floorY(here.floor) + dim::kFloorHeight - dim::kSlab;
        } else if (within(eye, layout_.restaurant, dim::kRestHalfW, dim::kRestHalfD)) {
            ceilingY = dim::kRestHeight;
        } else if (within(eye, layout_.spa, dim::kSpaHalfW, dim::kSpaHalfD)) {
            ceilingY = dim::kSpaHeight;
        }
        if (ceilingY > 0.0f) {
            lamp = {eye.x, std::min(eye.y + 0.3f, ceilingY - 0.4f), eye.z};
            pointLight(GL_LIGHT1, lamp, indoor, 0.08f, 0.04f, 0.35f * night);  // warm fill at night
        } else {
            pointLight(GL_LIGHT1, lamp, 0.25f + 0.75f * night, 0.0f, 0.02f);
        }
        pointLight(GL_LIGHT2, {layout_.tower.x, 3.6f, layout_.tower.z + 1.5f}, indoor, 0.0f, 0.012f, 0.15f * night);
        pointLight(GL_LIGHT3, {layout_.restaurant.x, 2.6f, layout_.restaurant.z + 2.0f}, indoor, 0.0f, 0.02f, 0.15f * night);
        pointLight(GL_LIGHT4, {layout_.spa.x, 2.6f, layout_.spa.z + 1.0f}, indoor, 0.0f, 0.02f, 0.15f * night);
    }

    env::Environment environment_;
    HotelLayout layout_{};
    Doors doors_;
    GLuint exterior_ = 0, stairs_ = 0, lobby_ = 0, restaurantInside_ = 0, spaInside_ = 0, glass_ = 0;
    std::array<GLuint, dim::kFloors> panes_{}, floorInside_{}, floorGlass_{};
    bool showMarker_ = false;
};

}  

CITYLAB_REGISTER_ZONE(team09::MyZone);


