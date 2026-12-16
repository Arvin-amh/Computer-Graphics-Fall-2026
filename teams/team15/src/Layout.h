#pragma once
#include <citylab/CityLab.h>
#include <array>
#include <initializer_list>
#include <string_view>
namespace team15 {
struct Boundary { float x,z,width,depth; };
struct Layout {
    float w=0, d=0, gate=0;
    float x(float fraction) const { return fraction*w/2; }
    float z(float fraction) const { return fraction*d/2; }
    float terminalZ() const { return z(.12f); }
    float towerX() const { return x(.865f); }
    float towerZ() const { return z(.28f); }
    static constexpr float terminalDepthScale=.80f;
    static constexpr float boundaryHeight=2.15f;
    float terminalHalfWidth() const { return w*.3625f; }
    std::array<Boundary,5> boundaries() const {
        const float halfWidth=w/2, halfDepth=d/2;
        const float wingEnd=terminalHalfWidth()-.1f;
        const float sideWidth=halfWidth-wingEnd;
        const float sideX=halfWidth-.20f;
        const float rearZ=-halfDepth+.20f;
        const float returnLength=terminalZ()-rearZ+.24f;
        const float returnZ=terminalZ()-returnLength/2+.12f;
        return {{{-(wingEnd+sideWidth/2),terminalZ(),sideWidth,.40f},
                 {  wingEnd+sideWidth/2,terminalZ(),sideWidth,.40f},
                 {-sideX,returnZ,.40f,returnLength},
                 { sideX,returnZ,.40f,returnLength},
                 {0,rearZ,w,.40f}}};
    }
    float trackZ() const { return platformZ()-7.3f; }
    float platformZ() const { return z(-.56f); }
    float trainX() const { return x(-.12f); }
    float boardingDoorX() const { return trainX()+openCarOffset+doorOffset; }
    float rampX() const { return x(.125f); }
    float platformLength() const { return w*.825f; }
    static constexpr float halfPlatformDepth=5.5f;
    static constexpr float rampLength=12.f;
    static constexpr float openCarOffset=13.f;
    static constexpr float doorOffset=9.95f;
    static constexpr float railTop=.35f;
    static constexpr float platformTop=.95f;
    static constexpr float stairDepth=.42f;
    static constexpr int stairCount=5;
};
struct Color { float r,g,b; };
inline constexpr Color ivory{.89f,.85f,.75f}, navy{.12f,.22f,.34f}, glass{.38f,.65f,.78f}, steel{.45f,.49f,.53f}, grass{.38f,.53f,.30f}, paving{.76f,.73f,.66f}, asphalt{.24f,.27f,.29f}, yellow{.95f,.75f,.14f}, wood{.52f,.31f,.17f}, white{.95f,.95f,.92f};
inline void color(Color c) { glColor3f(c.r,c.g,c.b); }
inline void box(float x,float y,float z,float w,float h,float d,Color c) {
    glPushMatrix(); glTranslatef(x,y,z); color(c); glScalef(w,h,d); citylab::shapes::box(1,1,1); glPopMatrix();
}
inline void plane(float x,float y,float z,float w,float d,Color c) {
    glPushMatrix(); glTranslatef(x,y,z); color(c); citylab::shapes::plane(w,d); glPopMatrix();
}
inline void cylinder(float x,float y,float z,float r,float h,Color c,int n=12) {
    glPushMatrix(); glTranslatef(x,y,z); color(c); citylab::shapes::cylinder(r,h,n); glPopMatrix();
}
inline void place(float x,float y,float z,float yaw=0) { glPushMatrix(); glTranslatef(x,y,z); glRotatef(yaw,0,1,0); }
inline void endPlace() { glPopMatrix(); }
void drawGround(const Layout&);
void drawStation(const Layout&);
void drawRailway(const Layout&);
void customWindow(float w,float h);
void customLamp();
void lettering(std::string_view text,float pixel,float z,Color c);
}