#include "Layout.h"
namespace team15 {
class MyZone : public citylab::Zone {
    Layout layout_;
public:
    void init(citylab::Context& ctx) override {
        const auto& p=ctx.plot();
        layout_.w=p.width; layout_.d=p.depth; layout_.gate=p.gateWidth;
        // Register solid walls and the walkable platform steps in plot coordinates.
        const auto collider=[&](float x,float y,float z,float w,float h,float d) {
            ctx.addCollider({x-w/2,y,z-d/2},{x+w/2,y+h,z+d/2});
        };
        const float tz=layout_.terminalZ(), zs=Layout::terminalDepthScale;
        const auto terminalCollider=[&](float x,float z,float width,float height,float depth) {
            collider(x,.02f,tz+z*zs,width,height,depth*zs);
        };
        for (float side : {-1.f,1.f}) {
            terminalCollider(side*15,13.7f,22,3.85f,.6f);
            terminalCollider(side*15,-13.7f,22,3.85f,.6f);
            terminalCollider(side*25.7f,0,.6f,3.85f,27);
            const float wingWidth=layout_.terminalHalfWidth()-26;
            terminalCollider(side*(26+wingWidth/2),0,wingWidth,8,28);
        }
        terminalCollider(0,0,52,.30f,28);
        terminalCollider(0,-14.55f,8,.30f,1.3f);
        for (const auto& wall : layout_.boundaries())
            collider(wall.x,0,wall.z,wall.width,Layout::boundaryHeight,wall.depth);
        const float towerX=layout_.towerX(), towerZ=layout_.towerZ();
        for (float side : {-1.f,1.f}) {
            collider(towerX+side*2.52f,.02f,towerZ+3.75f,2.96f,6.7f,.5f);
            collider(towerX+side*3.75f,.02f,towerZ,.5f,6.7f,7);
        }
        collider(towerX,.02f,towerZ-3.75f,8,6.7f,.5f);
        collider(towerX,.02f,towerZ,9,.14f,9);
        collider(0,0,layout_.platformZ(),layout_.platformLength(),layout_.platformTop,11);
        for (int i=0;i<Layout::stairCount;++i) {
            const float z=layout_.platformZ()+Layout::halfPlatformDepth+(i+.5f)*Layout::stairDepth;
            const float height=Layout::platformTop*(Layout::stairCount-i)/Layout::stairCount;
            collider(0,0,z,6,height,Layout::stairDepth);
        }
        for (int i=0;i<static_cast<int>(Layout::rampLength);++i) {
            const float height=.04f+(layout_.platformTop-.04f)*(1-i/Layout::rampLength);
            collider(layout_.rampX(),0,layout_.platformZ()+6.0f+i,3.1f,height,1);
        }
        terminalCollider(0,17.15f,8.3f,.15f,.4f);
        terminalCollider(0,15.25f,8.1f,.33f,3.4f);
        // Step into the vestibule from the platform side of the train.
        const float doorX=layout_.boardingDoorX(), trackZ=layout_.trackZ();
        collider(doorX,0,trackZ+1.56f,1.23f,1.25f,.47f);
        collider(doorX,0,trackZ+1.27f,1.23f,1.525f,.29f);
        collider(doorX,0,trackZ+.49f,1.23f,1.725f,1.27f);
        ctx.log("Railway Station on " + p.id);
    }
    void draw(const citylab::Context&) const override {
        drawGround(layout_);
        drawStation(layout_);
        drawRailway(layout_);
    }
};
}
CITYLAB_REGISTER_ZONE(team15::MyZone);
