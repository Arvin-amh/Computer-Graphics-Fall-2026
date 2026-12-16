#include "Environment.h"

#include <algorithm>
#include <cmath>

namespace team09::env {

using namespace citylab;

namespace {

constexpr float kPi = 3.14159265f;


constexpr float kRoadHalfWidth = 4.0f;
constexpr float kSidewalkWidth = 3.0f;

constexpr float kGateToPlaza = 28.0f; 
constexpr float kPlazaRadius = 9.6f;
constexpr float kRingInner = 9.5f;  
constexpr float kRingOuter = 13.5f;
constexpr float kPlanterRadius = 7.4f;  
constexpr float kFlagRadius = 5.8f;     
constexpr int kPlanterCount = 8;
constexpr int kFlagCount = 4;
constexpr float kFlagPoleHeight = 7.0f;

constexpr float kHedgeHeight = 1.1f;
constexpr float kHedgeThickness = 0.8f;
constexpr float kHedgeGateGap = 7.5f;  

constexpr float kLampHeight = 4.2f;

constexpr float kBarrierLength = 8.0f;
constexpr float kBarrierPostHeight = 1.0f;
constexpr float kBarrierRaisedDeg = 75.0f;  

constexpr float kLoungerRowOffset = 1.9f; 

constexpr Color kLawn{0.36f, 0.52f, 0.25f};
constexpr Color kDeck{0.84f, 0.80f, 0.70f};
constexpr Color kPaving{0.78f, 0.74f, 0.66f};
constexpr Color kPlazaRingColor{0.62f, 0.58f, 0.52f};
constexpr Color kSidewalk{0.70f, 0.68f, 0.64f};
constexpr Color kAsphalt{0.22f, 0.23f, 0.25f};
constexpr Color kParkingAsphalt{0.26f, 0.27f, 0.29f};
constexpr Color kLine{0.95f, 0.95f, 0.90f};
constexpr Color kPath{0.74f, 0.66f, 0.52f};
constexpr Color kPatio{0.80f, 0.70f, 0.60f};
constexpr Color kStone{0.82f, 0.79f, 0.72f};
constexpr Color kWater{0.30f, 0.58f, 0.78f};
constexpr Color kHedgeColor{0.17f, 0.37f, 0.17f};
constexpr Color kMetal{0.24f, 0.26f, 0.29f};
constexpr Color kBulb{1.0f, 0.95f, 0.75f};
constexpr Color kSoil{0.34f, 0.24f, 0.16f};
constexpr Color kCushion{0.95f, 0.95f, 0.92f};
constexpr Color kRed{0.82f, 0.15f, 0.13f};
constexpr Color kWhite{0.96f, 0.96f, 0.94f};
constexpr Color kFlowers[3] = {{0.92f, 0.35f, 0.52f}, {0.98f, 0.80f, 0.25f}, {0.95f, 0.95f, 0.95f}};
constexpr Color kParasolColors[3] = {{0.90f, 0.35f, 0.25f}, {0.25f, 0.55f, 0.75f}, {0.95f, 0.78f, 0.30f}};
constexpr Color kFlagColors[kFlagCount] = {
    {0.80f, 0.15f, 0.15f}, {0.15f, 0.30f, 0.65f}, {0.95f, 0.80f, 0.20f}, {0.95f, 0.95f, 0.95f}};


void use(const Color& c) {
    glColor3f(c.r, c.g, c.b);
}

void block(float cx, float baseY, float cz, float w, float h, float d) {
    glPushMatrix();
    glTranslatef(cx, baseY + h * 0.5f, cz);
    glScalef(w, h, d);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void flatRect(const Rect& r, float y) {
    glPushMatrix();
    glTranslatef(r.centerX(), y, r.centerZ());
    shapes::plane(r.width(), r.depth());
    glPopMatrix();
}


void octagonalFrustum(float bottomRadius, float topRadius, float height) {
    constexpr int kSides = 8;
    const float step = 2.0f * kPi / kSides;
    const float apothem = std::cos(kPi / kSides);  
    const float shrink = (bottomRadius - topRadius) * apothem;

    glBegin(GL_QUADS);
    for (int i = 0; i < kSides; ++i) {
        const float a0 = step * i, a1 = step * (i + 1), mid = 0.5f * (a0 + a1);
        const float nx = height * std::cos(mid), ny = shrink, nz = height * std::sin(mid);
        const float len = std::sqrt(nx * nx + ny * ny + nz * nz);
        glNormal3f(nx / len, ny / len, nz / len);
        glVertex3f(bottomRadius * std::cos(a1), 0.0f, bottomRadius * std::sin(a1));
        glVertex3f(bottomRadius * std::cos(a0), 0.0f, bottomRadius * std::sin(a0));
        glVertex3f(topRadius * std::cos(a0), height, topRadius * std::sin(a0));
        glVertex3f(topRadius * std::cos(a1), height, topRadius * std::sin(a1));
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, height, 0.0f);
    for (int i = kSides; i >= 0; --i)
        glVertex3f(topRadius * std::cos(step * i), height, topRadius * std::sin(step * i));
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= kSides; ++i)
        glVertex3f(bottomRadius * std::cos(step * i), 0.0f, bottomRadius * std::sin(step * i));
    glEnd();
}

void ring(float innerRadius, float outerRadius, int slices) {
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i <= slices; ++i) {
        const float a = 2.0f * kPi * i / slices;
        glVertex3f(outerRadius * std::cos(a), 0.0f, outerRadius * std::sin(a));
        glVertex3f(innerRadius * std::cos(a), 0.0f, innerRadius * std::sin(a));
    }
    glEnd();
}

void lampPost(float glow) {
    use(kMetal);
    block(0.0f, 0.0f, 0.0f, 0.30f, 0.25f, 0.30f);                 
    shapes::cylinder(0.06f, kLampHeight, 8);                       
    block(0.0f, kLampHeight - 0.16f, 0.40f, 0.08f, 0.08f, 0.90f);  

    glPushMatrix();
    glTranslatef(0.0f, kLampHeight - 0.36f, 0.80f);
    use(kBulb);
    const GLfloat lit[4] = {glow, 0.9f * glow, 0.6f * glow, 1.0f};
    const GLfloat off[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, lit);
    shapes::sphere(0.20f, 8, 6);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, off);
    glPopMatrix();
}

void planter(const Color& flowers) {
    use(kStone);
    octagonalFrustum(0.8f, 1.0f, 0.55f);
    glPushMatrix();
    glTranslatef(0.0f, 0.56f, 0.0f);  
    use(kSoil);
    shapes::disk(0.85f, 8);
    use(flowers);
    for (int i = 0; i < 3; ++i) {
        const float a = 2.0f * kPi * i / 3.0f;
        glPushMatrix();
        glTranslatef(0.35f * std::cos(a), 0.12f, 0.35f * std::sin(a));
        shapes::sphere(0.28f, 6, 4);
        glPopMatrix();
    }
    glPopMatrix();
}


void lounger(float backrestDeg) {
    use(kMetal);
    for (const float sx : {-0.29f, 0.29f})
        for (const float z : {-0.10f, 0.80f}) block(sx, 0.0f, z, 0.06f, 0.30f, 0.06f); 
    block(0.0f, 0.30f, 0.35f, 0.70f, 0.10f, 1.10f);                                     
    use(kCushion);
    block(0.0f, 0.40f, 0.35f, 0.64f, 0.08f, 1.04f);  

    
    glPushMatrix();
    glTranslatef(0.0f, 0.44f, -0.20f);        
    glRotatef(backrestDeg, 1.0f, 0.0f, 0.0f);  
    glTranslatef(0.0f, -0.44f, 0.20f);         
    use(kCushion);
    block(0.0f, 0.40f, -0.65f, 0.64f, 0.08f, 0.90f); 
    glPopMatrix();
}

void parasol(const Color& canopy) {
    use(kMetal);
    shapes::cylinder(0.04f, 2.4f, 8);
    glPushMatrix();
    glTranslatef(0.0f, 2.0f, 0.0f);
    glScalef(1.0f, 0.7f, 1.0f);
    use(canopy);
    shapes::cone(1.2f, 0.55f, 10);
    glPopMatrix();
}

void hedge(float length) {
    use(kHedgeColor);
    block(0.0f, 0.0f, 0.0f, length, kHedgeHeight, kHedgeThickness);
}

void flagPole(const Color& flag) {
    use(kMetal);
    shapes::cylinder(0.05f, kFlagPoleHeight, 8);
    glPushMatrix();
    glTranslatef(0.0f, kFlagPoleHeight, 0.0f);
    shapes::sphere(0.10f, 6, 4);
    glPopMatrix();
    use(flag);
    block(0.60f, 6.1f, 0.0f, 1.10f, 0.70f, 0.02f);
}

void fountain() {
    use(kStone);
    octagonalFrustum(4.6f, 4.2f, 0.9f); 

    glPushMatrix();  
    glTranslatef(0.0f, 0.92f, 0.0f);
    use(kWater);
    shapes::disk(3.5f, 32);
    glPopMatrix();

    use(kStone);
    glPushMatrix();  
    glTranslatef(0.0f, 0.9f, 0.0f);
    shapes::cylinder(0.4f, 1.5f, 12);
    glPopMatrix();

    glPushMatrix();  
    glTranslatef(0.0f, 2.4f, 0.0f);
    octagonalFrustum(0.6f, 2.2f, 0.5f);
    glTranslatef(0.0f, 0.52f, 0.0f);
    use(kWater);
    shapes::disk(1.8f, 24);
    glPopMatrix();

    use(kStone);
    glPushMatrix();  
    glTranslatef(0.0f, 2.9f, 0.0f);
    shapes::cylinder(0.25f, 1.1f, 10);
    glPopMatrix();

    glPushMatrix();  
    glTranslatef(0.0f, 4.0f, 0.0f);
    octagonalFrustum(0.4f, 1.3f, 0.4f);
    glTranslatef(0.0f, 0.42f, 0.0f);
    use(kWater);
    shapes::disk(1.05f, 20);
    glPopMatrix();

    use(kStone);
    glPushMatrix();  
    glTranslatef(0.0f, 4.4f, 0.0f);
    shapes::cylinder(0.15f, 0.8f, 8);
    glTranslatef(0.0f, 1.2f, 0.0f);
    shapes::sphere(0.40f, 12, 8);
    glTranslatef(0.0f, 0.35f, 0.0f);
    shapes::cone(0.12f, 0.90f, 8);
    glPopMatrix();
}


void barrier(float raisedDeg) {
    use(kMetal);
    block(0.0f, 0.0f, 0.0f, 0.35f, kBarrierPostHeight, 0.35f);  

    const float half = kBarrierLength * 0.5f;
    glPushMatrix();
    glTranslatef(half, kBarrierPostHeight + 0.1f, 0.0f);  
    glTranslatef(-half, 0.0f, 0.0f);                      
    glRotatef(raisedDeg, 0.0f, 0.0f, 1.0f);               
    glTranslatef(half, 0.0f, 0.0f);                      

    const int stripes = 5;
    const float stripeLength = kBarrierLength / stripes;
    for (int i = 0; i < stripes; ++i) {
        use(i % 2 == 0 ? kRed : kWhite);
        block(-half + stripeLength * (i + 0.5f), -0.06f, 0.0f, stripeLength, 0.12f, 0.10f);
    }
    use(kMetal);
    block(-half - 0.30f, -0.15f, 0.0f, 0.60f, 0.30f, 0.20f);  
    glPopMatrix();
}

}


void Environment::init(Context& ctx) {
    const PlotInfo& plot = ctx.plot();
    halfWidth_ = plot.width * 0.5f;
    halfDepth_ = plot.depth * 0.5f;
    plazaZ_ = halfDepth_ - kGateToPlaza;

    patches_.clear();
    lamps_.clear();
    planters_.clear();
    flagPoles_.clear();
    loungers_.clear();
    parasols_.clear();
    hedges_.clear();
    flowerBeds_.clear();
    benches_.clear();

    planGround();
    planPlaza();
    planGarden();
    planPoolSide();
    planColliders(ctx);
}

void Environment::planGround() {
    const float hw = halfWidth_, hd = halfDepth_;

    auto framed = [this](const Rect& outer, const Rect& hole, float y, const Color& c) {
        patches_.push_back({{outer.x0, hole.x0, outer.z0, outer.z1}, y, c});
        patches_.push_back({{hole.x1, outer.x1, outer.z0, outer.z1}, y, c});
        patches_.push_back({{hole.x0, hole.x1, outer.z0, hole.z0}, y, c});
        patches_.push_back({{hole.x0, hole.x1, hole.z1, outer.z1}, y, c});
    };
    auto add = [this](const Rect& r, float y, const Color& c) { patches_.push_back({r, y, c}); };

    framed({-hw, hw, -hd, hd}, kPoolBasin, kLawnY, kLawn);

    const Rect deck{kPoolBasin.x0 - 3.0f, kPoolBasin.x1 + 2.0f, kPoolBasin.z0 - 3.0f, kPoolBasin.z1 + 3.0f};
    framed(deck, kPoolBasin, kPavingY, kDeck);

    const float ringTopZ = plazaZ_ - kRingOuter + 0.5f;
    const float ringBottomZ = plazaZ_ + kRingOuter - 0.5f;
    const float padFarZ = kTowerFootprint.z1 + 8.5f;  
    add({-kRoadHalfWidth, kRoadHalfWidth, ringBottomZ, hd}, kAsphaltY, kAsphalt);
    add({-kRoadHalfWidth, kRoadHalfWidth, padFarZ, ringTopZ}, kAsphaltY, kAsphalt);
    add({-10.0f, 10.0f, kTowerFootprint.z1 + 0.5f, padFarZ}, kAsphaltY, kAsphalt);

    const float walkNearZ = plazaZ_ + 12.5f, walkFarZ = plazaZ_ - 12.5f;
    for (const float side : {-1.0f, 1.0f}) {
        const float a = side * kRoadHalfWidth, b = side * (kRoadHalfWidth + kSidewalkWidth);
        const float x0 = std::min(a, b), x1 = std::max(a, b);
        add({x0, x1, walkNearZ, hd}, kPavingY, kSidewalk);
        add({x0, x1, padFarZ, walkFarZ}, kPavingY, kSidewalk);
    }

    const float doorX = kRestaurantFootprint.centerX();
    add({doorX - 1.5f, doorX + 1.5f, kRestaurantFootprint.z1, 12.5f}, kPavingY, kPath);
    add({doorX - 1.5f, -10.0f, 12.5f, 15.5f}, kPavingY, kPath);
    add({7.0f, deck.x0, 10.0f, 13.0f}, kPavingY, kPath);

    const Rect parking{-37.0f, -12.0f, hd - 19.0f, hd - 3.0f};
    add(parking, kAsphaltY, kParkingAsphalt);
    add({-12.0f, -kRoadHalfWidth, hd - 12.0f, hd - 8.0f}, kAsphaltY, kParkingAsphalt);  
    for (int i = 0; i <= 10; ++i) {
        const float x = parking.x0 + 2.5f * i;
        add({x - 0.06f, x + 0.06f, parking.z0, parking.z0 + 5.0f}, kMarkingY, kLine);
        add({x - 0.06f, x + 0.06f, parking.z1 - 5.0f, parking.z1}, kMarkingY, kLine);
    }

    add({22.0f, 38.0f, hd - 18.0f, hd - 4.0f}, kPavingY, kPatio);
    add({7.0f, 22.0f, hd - 12.0f, hd - 9.0f}, kPavingY, kPath);

    for (float z = ringBottomZ + 1.5f; z + 2.0f < hd - 1.0f; z += 4.0f)
        add({-0.10f, 0.10f, z, z + 2.0f}, kMarkingY, kLine);
    for (float z = padFarZ + 1.0f; z + 2.0f < ringTopZ - 1.0f; z += 4.0f)
        add({-0.10f, 0.10f, z, z + 2.0f}, kMarkingY, kLine);
}

void Environment::planPlaza() {

    for (int i = 0; i < kPlanterCount; ++i) {
        const float angle = 2.0f * kPi * i / kPlanterCount;
        planters_.push_back({kPlanterRadius * std::cos(angle), plazaZ_ + kPlanterRadius * std::sin(angle),
                             -angle * 180.0f / kPi, i % 2 == 0 ? 1.0f : 1.25f});
    }
    for (int i = 0; i < kFlagCount; ++i) {
        const float angle = kPi / 8.0f + 0.5f * kPi * i;
        flagPoles_.push_back(
            {kFlagRadius * std::cos(angle), plazaZ_ + kFlagRadius * std::sin(angle), -angle * 180.0f / kPi, 1.0f});
    }
}

void Environment::planGarden() {
    const float hw = halfWidth_, hd = halfDepth_;

    lamps_ = {
        {-7.8f, hd - 4.0f, 90.0f, 1.0f},  {7.8f, hd - 4.0f, -90.0f, 1.0f},  
        {-7.8f, hd - 13.0f, 90.0f, 1.0f}, {7.8f, hd - 13.0f, -90.0f, 1.0f},
        {-16.0f, plazaZ_, 90.0f, 1.0f},   {16.0f, plazaZ_, -90.0f, 1.0f},  
        {-7.8f, 4.0f, 90.0f, 1.0f},       {7.8f, 4.0f, -90.0f, 1.0f},      
        {-7.8f, -5.0f, 90.0f, 1.0f},      {7.8f, -5.0f, -90.0f, 1.0f},
        {22.7f, hd - 16.5f, 90.0f, 1.0f}, {37.3f, hd - 16.5f, -90.0f, 1.0f},  
    };

    const float front = hd - 1.0f, side = hw - 1.0f;
    const float frontLength = side - kHedgeGateGap;
    hedges_ = {
        {0.0f, -front, 0.0f, 2.0f * side},                           
        {-side, 0.0f, 90.0f, 2.0f * front},                          
        {side, 0.0f, 90.0f, 2.0f * front},                           
        {-(side + kHedgeGateGap) * 0.5f, front, 0.0f, frontLength}, 
        {(side + kHedgeGateGap) * 0.5f, front, 0.0f, frontLength},   
    };

    flowerBeds_ = {
        {-31.0f, -34.0f, 0.0f, 1.0f},   {-31.0f, -27.0f, 0.0f, 1.0f},    {31.0f, -34.0f, 0.0f, 1.0f},
        {31.0f, -27.0f, 0.0f, 1.0f},    {-31.0f, -44.0f, 0.0f, 1.0f},    {31.0f, -44.0f, 0.0f, 1.0f},
        {-12.0f, -45.0f, 0.0f, 1.0f},   {12.0f, -45.0f, 0.0f, 1.0f},     {-27.0f, -12.0f, 0.0f, 1.0f},
        {27.0f, -14.0f, 0.0f, 1.0f},    {-12.0f, 0.0f, 0.0f, 1.0f},      {12.0f, 0.0f, 0.0f, 1.0f},
        {-12.0f, -8.0f, 0.0f, 1.0f},    {12.0f, -8.0f, 0.0f, 1.0f},      {-34.0f, 21.0f, 0.0f, 1.0f},
        {-27.0f, 21.0f, 0.0f, 1.0f},    {-34.0f, 26.5f, 0.0f, 1.0f},     {-27.0f, 26.5f, 0.0f, 1.0f},
        {26.0f, 20.0f, 0.0f, 1.0f},     {34.0f, 20.0f, 0.0f, 1.0f},      {26.0f, 26.0f, 0.0f, 1.0f},
        {34.0f, 26.0f, 0.0f, 1.0f},     {26.0f, hd - 14.0f, 0.0f, 1.0f}, {34.0f, hd - 14.0f, 0.0f, 1.0f},
        {26.0f, hd - 7.0f, 0.0f, 1.0f}, {34.0f, hd - 7.0f, 0.0f, 1.0f},
    };

    benches_ = {
        {-17.0f, 11.4f, 0.0f, 1.0f},
        {11.0f, 8.4f, 0.0f, 1.0f},
        {30.0f, hd - 11.2f, 180.0f, 1.0f},
        {30.0f, hd - 9.8f, 0.0f, 1.0f},
    };

    barrier_ = {kRoadHalfWidth + 0.6f, hd - 9.2f, 180.0f, 1.0f};
}

void Environment::planPoolSide() {

    const float rowZ = kPoolBasin.z1 + kLoungerRowOffset;
    const float backrest[6] = {20.0f, 35.0f, 50.0f, 25.0f, 60.0f, 40.0f};
    for (int i = 0; i < 6; ++i) loungers_.push_back({kPoolBasin.x0 + 2.5f + 3.0f * i, rowZ, 180.0f, backrest[i]});
    const float parasolScale[5] = {1.0f, 1.1f, 0.95f, 1.15f, 1.0f};
    for (int i = 0; i < 5; ++i)
        parasols_.push_back({kPoolBasin.x0 + 4.0f + 3.0f * i, rowZ, 36.0f * i, parasolScale[i]});
}

void Environment::planColliders(Context& ctx) const {
    auto solid = [&ctx](float x, float z, float hx, float hz, float h) {
        ctx.addCollider({x - hx, 0.0f, z - hz}, {x + hx, h, z + hz});
    };

    solid(0.0f, plazaZ_, 4.6f, 4.6f, 7.0f);  
    for (const Spot& s : flagPoles_) solid(s.x, s.z, 0.1f, 0.1f, kFlagPoleHeight);
    for (const Spot& s : planters_) solid(s.x, s.z, 1.0f * s.scale, 1.0f * s.scale, 0.7f);
    for (const Spot& s : lamps_) solid(s.x, s.z, 0.15f, 0.15f, kLampHeight);
    for (const LoungerSpot& s : loungers_) solid(s.x, s.z, 0.4f, 1.0f, 0.5f);
    for (const Spot& s : parasols_) solid(s.x, s.z, 0.1f, 0.1f, 2.4f);
    for (const Spot& s : flowerBeds_) solid(s.x, s.z, 1.5f, 0.6f, 0.6f);
    for (const Spot& s : benches_) solid(s.x, s.z, 1.0f, 0.35f, 0.9f);
    for (const Hedge& h : hedges_) {
        const bool alongZ = h.yawDeg > 45.0f;
        solid(h.x, h.z, alongZ ? kHedgeThickness * 0.5f : h.length * 0.5f,
              alongZ ? h.length * 0.5f : kHedgeThickness * 0.5f, kHedgeHeight);
    }
    solid(barrier_.x, barrier_.z, 0.2f, 0.2f, kBarrierPostHeight);  
}


void Environment::draw(const Context& ctx) const {
    const float night = 1.0f - std::min(1.0f, std::max(0.0f, ctx.frame().daylight));
    drawGround();
    drawPlaza();
    drawLamps(night);
    drawPoolSide();
    drawGarden();
    drawBarrier();
}

void Environment::drawGround() const {
    for (const Patch& p : patches_) {
        use(p.color);
        flatRect(p.rect, p.y);
    }
}

void Environment::drawPlaza() const {
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, plazaZ_);  

    glPushMatrix();
    glTranslatef(0.0f, kPavingY, 0.0f);
    use(kPaving);
    shapes::disk(kPlazaRadius, 48);
    glPopMatrix();

    glPushMatrix();  
    glTranslatef(0.0f, kPlazaRingY, 0.0f);
    use(kPlazaRingColor);
    ring(6.1f, 6.5f, 48);
    glPopMatrix();

    glPushMatrix();  
    glTranslatef(0.0f, kAsphaltY, 0.0f);
    use(kAsphalt);
    ring(kRingInner, kRingOuter, 64);
    glPopMatrix();

    fountain();

    for (const Spot& s : flagPoles_) {
        const int index = static_cast<int>(&s - flagPoles_.data());
        glPushMatrix();
        glTranslatef(s.x, 0.0f, s.z - plazaZ_);
        glRotatef(s.yawDeg, 0.0f, 1.0f, 0.0f);
        flagPole(kFlagColors[index % kFlagCount]);
        glPopMatrix();
    }
    for (const Spot& s : planters_) {
        const int index = static_cast<int>(&s - planters_.data());
        glPushMatrix();
        glTranslatef(s.x, 0.0f, s.z - plazaZ_);
        glRotatef(s.yawDeg, 0.0f, 1.0f, 0.0f);
        glScalef(s.scale, s.scale, s.scale);
        planter(kFlowers[index % 3]);
        glPopMatrix();
    }
    glPopMatrix();
}

void Environment::drawLamps(float glow) const {
    for (const Spot& s : lamps_) {
        glPushMatrix();
        glTranslatef(s.x, 0.0f, s.z);
        glRotatef(s.yawDeg, 0.0f, 1.0f, 0.0f);
        lampPost(glow);
        glPopMatrix();
    }
}

void Environment::drawPoolSide() const {
    for (const LoungerSpot& s : loungers_) {
        glPushMatrix();
        glTranslatef(s.x, 0.0f, s.z);
        glRotatef(s.yawDeg, 0.0f, 1.0f, 0.0f);
        lounger(s.backrestDeg);
        glPopMatrix();
    }
    for (const Spot& s : parasols_) {
        const int index = static_cast<int>(&s - parasols_.data());
        glPushMatrix();
        glTranslatef(s.x, 0.0f, s.z);
        glRotatef(s.yawDeg, 0.0f, 1.0f, 0.0f);
        glScalef(s.scale, s.scale, s.scale);
        parasol(kParasolColors[index % 3]);
        glPopMatrix();
    }
}

void Environment::drawGarden() const {
    for (const Hedge& h : hedges_) {
        glPushMatrix();
        glTranslatef(h.x, 0.0f, h.z);
        glRotatef(h.yawDeg, 0.0f, 1.0f, 0.0f);
        hedge(h.length);
        glPopMatrix();
    }
    for (const Spot& s : flowerBeds_) {
        glPushMatrix();
        glTranslatef(s.x, 0.0f, s.z);
        glRotatef(s.yawDeg, 0.0f, 1.0f, 0.0f);
        props::flowerBed();
        glPopMatrix();
    }
    for (const Spot& s : benches_) {
        glPushMatrix();
        glTranslatef(s.x, 0.0f, s.z);
        glRotatef(s.yawDeg, 0.0f, 1.0f, 0.0f);
        props::bench();
        glPopMatrix();
    }
}

void Environment::drawBarrier() const {
    glPushMatrix();
    glTranslatef(barrier_.x, 0.0f, barrier_.z);
    glRotatef(barrier_.yawDeg, 0.0f, 1.0f, 0.0f);  
    barrier(kBarrierRaisedDeg);
    glPopMatrix();
}

}  
