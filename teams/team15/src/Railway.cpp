#include "Layout.h"
#include <cmath>
#include <array>
#include <utility>
#include <initializer_list>
namespace team15 {
namespace {
using V=glm::vec3;
constexpr float pi=3.14159265358979323846f;
// Orient every face away from an interior reference point.
void quad(V a,V b,V c,V d,V inside) {
    V n=glm::cross(b-a,c-a);
    if(glm::dot(n,(a+b+c+d)*.25f-inside)<0) { std::swap(b,d); n=-n; }
    n=glm::normalize(n);
    glNormal3f(n.x,n.y,n.z); glBegin(GL_QUADS);
    for(V v: {a,b,c,d}) glVertex3f(v.x,v.y,v.z);
    glEnd();
}
void canopy(float length) {
    // Extruded annular sector along X; 16 segments, 66 closed faces.
    constexpr int segments=16;
    constexpr float outer=5.5f, inner=5.25f, angle=.95f;
    auto vertex=[&](int i,float r,float x) {
        float a=-angle+2*angle*i/segments;
        return V{x,r*std::cos(a),r*std::sin(a)};
    };
    color(navy);
    for(int i=0;i<segments;++i) {
        V a=vertex(i,outer,-length/2), b=vertex(i+1,outer,-length/2);
        V c=vertex(i+1,inner,-length/2), d=vertex(i,inner,-length/2);
        V e{length,0,0};
        V mid=(a+b+c+d)*.25f+e*.5f;
        quad(a,b,b+e,a+e,mid); quad(d,d+e,c+e,c,mid);
        quad(a,d,c,b,mid); quad(a+e,b+e,c+e,d+e,mid);
        if(i==0) quad(a,a+e,d+e,d,mid);
        if(i==segments-1) quad(b,c,c+e,b+e,mid);
    }
}
void nose() {
    // Triangulate each panel so the tapered sides have defined normals.
    const std::array<V,8> v{{{-2,-1.2f,-1.5f},{-2,1.2f,-1.5f},{-2,1.2f,1.5f},{-2,-1.2f,1.5f},
        {2,-1.0f,-1.25f},{2,.65f,-1.05f},{2,.65f,1.05f},{2,-1.0f,1.25f}}};
    color(navy);
    for (auto f : {std::array<int,4>{0,1,2,3},{4,5,6,7},{0,4,5,1},{1,5,6,2},{2,6,7,3},{3,7,4,0}}) {
        for (const std::array<int,3> face : {std::array<int,3>{f[0],f[1],f[2]}, {f[0],f[2],f[3]}}) {
            const V a=v[face[0]];
            V b=v[face[1]], c=v[face[2]];
            V normal=glm::cross(b-a,c-a);
            if (glm::dot(normal,a+b+c)<0) {
                std::swap(b,c);
                normal=-normal;
            }
            normal=glm::normalize(normal);
            glNormal3f(normal.x,normal.y,normal.z);
            glBegin(GL_TRIANGLES);
            for (const V point : {a,b,c}) glVertex3f(point.x,point.y,point.z);
            glEnd();
        }
    }
}
void bench() {
    box(0,.48f,0,1.8f,.13f,.52f,wood);
    box(0,.88f,-.25f,1.8f,.48f,.12f,wood);
    for(int s:{-1,1}) {
        box(s*.7f,.23f,0,.13f,.46f,.48f,steel);
        box(s*.7f,.7f,-.24f,.1f,.65f,.1f,steel);
    }
}
void tracks(const Layout& l) {
    float len=l.w*.935f,z=l.trackZ();
    box(0,.09f,z,len,.18f,3.5f,steel);
    for(int i=0;i<static_cast<int>(len/1.1f);++i)
        box(-len/2+.65f+i*1.1f,.225f,z,.24f,.13f,2.6f,wood);
    for(int s:{-1,1}) {
        box(0,.288f,z+s*.85f,len,.024f,.16f,navy);
        box(0,.325f,z+s*.85f,len,.05f,.075f,steel);
    }
    for(int s:{-1,1}) {
        const float stopX=s*(len/2-1.0f);
        for (const float railZ : {-.85f,.85f}) {
            box(stopX,.25f,z+railZ,1.15f,.16f,.23f,steel);
            box(stopX,.68f,z+railZ,.25f,.65f,.20f,navy);
        }
        box(stopX,1.04f,z,.34f,.22f,2.08f,navy);
        box(stopX-s*.182f,1.04f,z,.035f,.12f,.47f,yellow);
        place(s*(len/2-3.2f),0,z-2.3f,s<0?90.f:-90.f); cylinder(0,0,0,.14f,3,steel);
        box(0,2.8f,0,.55f,.85f,.45f,navy);
        box(0,3.0f,.24f,.22f,.22f,.06f,Color{.8f,.12f,.12f});
        box(0,2.65f,.24f,.22f,.22f,.06f,Color{.15f,.65f,.25f}); endPlace();
    }
}
void pedestrianRamp(float top) {
    constexpr float halfWidth = 1.55f;
    constexpr float run = Layout::rampLength;
    const V a{-halfWidth,.04f,0}, b{halfWidth,.04f,0};
    const V c{-halfWidth,.04f,run}, d{halfWidth,.04f,run};
    const V e{-halfWidth,top,0}, f{halfWidth,top,0};
    const V inside{0,.12f,2};
    color(paving);
    quad(e,c,d,f,inside);
    quad(a,b,d,c,inside);
    quad(a,e,f,b,inside);
    // The sides are triangles because the approach meets the path at grade.
    for (const auto& side : {std::array<V,3>{a,c,e}, {b,f,d}}) {
        const V normal = glm::normalize(glm::cross(side[1]-side[0],side[2]-side[0]));
        glNormal3f(normal.x,normal.y,normal.z);
        glBegin(GL_TRIANGLES);
        for (const V v : side) glVertex3f(v.x,v.y,v.z);
        glEnd();
    }
    const float slope = std::atan2(top-.04f,run) * 180.0f/pi;
    for (const float x : {-halfWidth+.1f,halfWidth-.1f}) {
        for (int i=0;i<=4;++i) {
            const float z = run*i/4;
            cylinder(x,top-(top-.04f)*i/4,z,.055f,1,navy,8);
        }
        place(x,top+.95f,0);
        glRotatef(slope,1,0,0);
        box(0,0,std::hypot(run,top-.04f)/2,.11f,.11f,std::hypot(run,top-.04f),navy);
        endPlace();
    }
}
void platform(const Layout& l) {
    const float length=l.platformLength();
    const float roofLength=length-20;
    constexpr float halfDepth=Layout::halfPlatformDepth;
    place(0,0,l.platformZ());
    box(0,l.platformTop/2,0,length,l.platformTop,2*halfDepth,paving);
    box(0,.82f,-halfDepth-.004f,length,.24f,.04f,steel);
    plane(0,l.platformTop+.012f,-halfDepth+.42f,length-.2f,.15f,yellow);
    for (int i=0;i<Layout::stairCount;++i) {
        const float height=l.platformTop*(Layout::stairCount-i)/Layout::stairCount;
        const float z=halfDepth+(i+.5f)*Layout::stairDepth;
        box(0,height/2,z,6,height,Layout::stairDepth,paving);
        plane(0,height+.006f,z+.15f,5.9f,.055f,steel);
    }
    place(l.rampX(),0,halfDepth); pedestrianRamp(l.platformTop); endPlace();
    for (const float x : {-length/2+6,length/2-6}) {
        for (int i=0;i<5;++i) cylinder(x-5+i*2.5f,l.platformTop,5.16f,.055f,1,navy,8);
        for (const float h : {.45f,.99f}) box(x,l.platformTop+h,5.16f,10,.065f,.065f,navy);
    }

    // Eight repeated steel portals leave the boarding face and circulation aisle clear.
    constexpr int frameCount=8;
    for (int i=0;i<frameCount;++i) {
        const float x=(roofLength-5)*(i/(frameCount-1.f)-.5f);
        for (const float z : {-4.25f,4.25f}) {
            box(x,l.platformTop+.06f,z,.48f,.12f,.48f,navy);
            cylinder(x,l.platformTop+.12f,z,.16f,4.48f-l.platformTop-.12f,steel,10);
        }
        box(x,4.47f,0,.21f,.19f,8.95f,navy);
        box(x,4.35f,.4f,1.4f,.087f,.23f,white);
        for (float z : {-3.85f,3.85f}) {
            place(x,4.56f,z); glRotatef(z>0?34.f:-34.f,1,0,0);
            box(0,0,0,.16f,.14f,.88f,steel); endPlace();
        }
    }
    for (int i=0;i<6;++i) {
        const float x=roofLength*(i/5.f-.5f)*.82f;
        place(x,l.platformTop+.005f,2.59f,i%2?180.f:0.f); bench(); endPlace();
    }
    for (const float x : {-length/2+5,-roofLength/2+9,roofLength/2-9,length/2-5}) {
        place(x,l.platformTop,3.9f,x>0?180.f:0.f); customLamp(); endPlace();
    }
    for (const float x : {-30.f,30.f}) {
        place(x,2.95f,4.25f);
        box(0,0,0,5,.7f,.18f,navy);
        box(0,1.02f,0,.12f,1.40f,.12f,navy);
        lettering("PLATFORM 1",.075f,.10f,white);
        endPlace();
    }
    place(0,1.20f,0); canopy(roofLength); endPlace();
    for (const float z : {-4.48f,4.48f})
        box(0,4.43f,z,roofLength,.17f,.13f,steel);
    endPlace();
}
void wheel(float x,float z) {
    place(x,Layout::railTop+.5f,z); glRotatef(90,1,0,0); color(asphalt); citylab::shapes::cylinder(.5f,.16f,12); endPlace();
}
void bogie() {
    box(0,1.15f,0,3.1f,.45f,2.2f,steel);
    for(float x:{-1.f,1.f}) {
        wheel(x,-.93f); wheel(x,.77f);
        box(x,.85f,0,.16f,.16f,2.0f,steel);
    }
}
void hingedDoor() {
    // Door centered at x=0; hinge lies at its left edge.
    glPushMatrix();
    glTranslatef(-.65f,0,0); // T(p)
    glRotatef(78,0,1,0); // R
    glTranslatef(.65f,0,0); // T(-p)
    box(0,0,0,1.3f,2.0f,.12f,navy);
    box(0,.5f,.08f,.8f,.65f,.06f,glass);
    glPopMatrix();
}
void car(bool locomotive,bool openDoor) {
    float len=locomotive?18.f:22.f;
    const float end = len/2;
    const float doorX = locomotive ? end-1.05f : Layout::doorOffset;
    if (openDoor) {
        const float left = doorX-.65f;
        const float right = doorX+.65f;
        box((left-end)/2,2.65f,0,left+end,2.9f,3,ivory);
        box((right+end)/2,2.65f,0,end-right,2.9f,3,ivory);
        box(doorX,3.8f,0,1.3f,.6f,3,ivory);
        box(doorX,1.425f,0,1.3f,.45f,3,ivory);
        box(doorX,2.55f,-1.39f,1.3f,1.8f,.22f,ivory);
        box(doorX,1.19f,1.56f,1.23f,.12f,.47f,steel);
        box(doorX,1.46f,1.27f,1.23f,.13f,.29f,steel);
    } else {
        box(0,2.65f,0,len,2.9f,3,ivory);
    }
    for (const float z : {-1.51f,1.51f}) {
        const float stripeEnd = openDoor ? doorX-.65f : end;
        box((stripeEnd-end)/2,2.11f,z,stripeEnd+end,.15f,.028f,navy);
    }
    for (int i=-3;i<=3;++i) box(i*1.15f,4.38f,0,.9f,.14f,1.15f,steel);
    box(0,4.2f,0,len,.22f,3.05f,navy);
    box(0,1.55f,0,len,.35f,3.08f,navy);
    for(int s:{-1,1}) {
        for(int i=locomotive?1:0;i<(locomotive?5:7);++i) {
            place(-len/2+2.6f+i*2.45f,3.0f,s*1.54f,s==1?0:180); customWindow(1.7f,1.15f); endPlace();
        }
        place(doorX,2.65f,s*1.59f,s==1?0:180);
        if(openDoor && s==1) hingedDoor(); else box(0,0,0,1.3f,2,.12f,navy);
        endPlace();
    }
    for(int s:{-1,1}) { place(s*(len/2-3.1f),0,0); bogie(); endPlace(); }
    box(-len/2-.25f,1.25f,0,.50f,.3f,.35f,steel);
    box(len/2+.25f,1.25f,0,.50f,.3f,.35f,steel);
    if(locomotive) {
        box(-7.65f,3.05f,0,2.45f,2.10f,3.04f,navy);
        box(-7.95f,3.43f,1.55f,.91f,.73f,.072f,glass);
        box(-7.95f,3.43f,-1.55f,.91f,.73f,.072f,glass);
        place(-11,2.65f,0,180); nose(); endPlace();
        for(int s:{-1,1}) box(-13.03f,2.4f,s*.8f,.06f,.25f,.35f,white);
        box(-13.018f,2.93f,0,.034f,.49f,1.79f,asphalt);
        for (const float z : {-.44f,.44f}) box(-13.04f,2.94f,z,.02f,.38f,.76f,glass);
        box(-13.044f,1.83f,0,.055f,.20f,1.95f,yellow);
        box(-13.27f,1.42f,0,.53f,.28f,.39f,steel);
    }
}
void train(const Layout& l) {
    place(l.trainX(),0,l.trackZ());
    place(-31,0,0); car(true,false); endPlace();
    for (const float x : {Layout::openCarOffset-23,Layout::openCarOffset,Layout::openCarOffset+23}) {
        place(x,0,0); car(false,x==Layout::openCarOffset); endPlace();
    }
    endPlace();
}
}
void drawRailway(const Layout& l) {
    tracks(l); platform(l); train(l);
    // Report-only marker: local nose vertex (2,-1,-1.25) transformed to plot.
    constexpr bool showVertexMarker=false;
    if(showVertexMarker) {
        place(l.trainX()-44,1.65f,l.trackZ()+1.25f);
        color(yellow); citylab::shapes::sphere(.16f,12,8); endPlace();
    }
}
}