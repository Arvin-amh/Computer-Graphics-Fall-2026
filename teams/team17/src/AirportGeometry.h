#pragma once
#include <citylab/CityLab.h>
#include <cmath>
#include <vector>

namespace team17 {
using namespace citylab;
constexpr float kPi = 3.14159265358979323846f;
struct Placement { float x, y, z, yaw; };
struct MatrixScope {
    MatrixScope() { glPushMatrix(); }
    ~MatrixScope() { glPopMatrix(); }
};
inline void color(float r,float g,float b) { glColor3f(r,g,b); }
inline void box(float x,float y,float z,float w,float h,float d) {
    MatrixScope m; glTranslatef(x,y,z); glScalef(w,h,d); shapes::box(1,1,1);
}
// Convex caps preserve the same cylinder silhouette without redundant fan triangles.
inline void closedCylinder(float radius,float height,int n=8) {
    glBegin(GL_QUAD_STRIP);for(int i=0;i<=n;++i){float a=2*kPi*i/n;glNormal3f(std::cos(a),0,-std::sin(a));
        glVertex3f(radius*std::cos(a),height,-radius*std::sin(a));glVertex3f(radius*std::cos(a),0,-radius*std::sin(a));}glEnd();
    for(int end:{0,1}){glNormal3f(0,end?1:-1,0);glBegin(GL_POLYGON);
        for(int i=0;i<n;++i){float a=(end?1:-1)*2*kPi*i/n;glVertex3f(radius*std::cos(a),end*height,-radius*std::sin(a));}glEnd();}
}
struct GlassScope {
    GlassScope(){glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);glDisable(GL_TEXTURE_2D);glDisable(GL_CULL_FACE);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_FALSE);}
    ~GlassScope(){glPopAttrib();}
};
// Flat markings are paint, not raised six-faced blocks.
inline void paint(float x,float y,float z,float w,float d){
    glNormal3f(0,1,0);glBegin(GL_QUADS);glVertex3f(x-w/2,y,z-d/2);glVertex3f(x-w/2,y,z+d/2);
    glVertex3f(x+w/2,y,z+d/2);glVertex3f(x+w/2,y,z-d/2);glEnd();
}
// Opaque facade behind window modules; keep a genuine central door opening.
inline void facadeWithDoor(float width,float height,float z,float doorHeight=2.8f) {
    constexpr float opening=4.4f;
    const float pier=(width-opening)*.5f;
    const float offset=(width+opening)*.25f;
    box(-offset,doorHeight*.5f,z,pier,doorHeight,.30f);
    box(offset,doorHeight*.5f,z,pier,doorHeight,.30f);
    box(0,(height+doorHeight)*.5f,z,width,height-doorHeight,.30f);
}
inline void face(const std::vector<glm::vec3>& vertices) {
    const auto n=glm::normalize(glm::cross(vertices[1]-vertices[0],vertices[2]-vertices[0]));
    glBegin(vertices.size()==4?GL_QUADS:GL_TRIANGLE_FAN); glNormal3f(n.x,n.y,n.z);
    for(const auto& v:vertices) glVertex3f(v.x,v.y,v.z);
    glEnd();
}
// Custom closed tapered wing prism: 2 quad caps and 4 side faces.
inline void wing() {
    const glm::vec3 a{-0.3f,0,-1.8f}, b{7.5f,0,-4}, c{7.2f,0,-2.7f}, d{0,0,1.8f};
    const glm::vec3 lift{0,0.22f,0};
    face({a,b,c,d}); face({d+lift,c+lift,b+lift,a+lift});
    face({a,a+lift,b+lift,b});face({b,b+lift,c+lift,c});
    face({c,c+lift,d+lift,d});face({d,d+lift,a+lift,a});
}
// Closed curved hangar shell: 16 roof facets + bottom + 2 end caps = 19 faces.
inline void barrelRoof(bool hollowShell=false) {
    constexpr int n=16;
    for(int i=0;i<n;++i) {
        const float a=kPi*i/n,b=kPi*(i+1)/n;
        face({{std::cos(a),std::sin(a),-1},{std::cos(b),std::sin(b),-1},
              {std::cos(b),std::sin(b),1},{std::cos(a),std::sin(a),1}});
    }
    if(hollowShell){
        // A closed thin shell: visible inner vault, outer skin, end rings and bottom rims.
        for(int i=0;i<n;++i){float a=kPi*i/n,b=kPi*(i+1)/n;
            auto p=[](float t,float z,float r){return glm::vec3(r*std::cos(t),r*std::sin(t),z);};
            face({p(a,-1,.98f),p(a,1,.98f),p(b,1,.98f),p(b,-1,.98f)});
            for(int end:{-1,1})face({p(a,float(end),1),p(b,float(end),1),p(b,float(end),.98f),p(a,float(end),.98f)});
        }
        for(int side:{-1,1})face({{float(side),0,-1},{float(side),0,1},{side*.98f,0,1},{side*.98f,0,-1}});
        return;
    }
    face({{-1,0,-1},{1,0,-1},{1,0,1},{-1,0,1}});
    std::vector<glm::vec3> front{{0,0,1}},back{{0,0,-1}};
    for(int i=0;i<=n;++i) front.push_back({std::cos(kPi*i/n),std::sin(kPi*i/n),1});
    for(int i=n;i>=0;--i) back.push_back({std::cos(kPi*i/n),std::sin(kPi*i/n),-1});
    face(front);face(back);
}
// Authored frame components reused across the terminal and CIP facades.
inline void facadeTrim(float x,float y,float w,float h){
    float l=x-w/2,r=x+w/2,b=y-h/2,t=y+h/2;
    face({{l,b,.18f},{r,b,.18f},{r,t,.18f},{l,t,.18f}});
    face({{l,b,0},{r,b,0},{r,b,.18f},{l,b,.18f}});face({{l,t,.18f},{r,t,.18f},{r,t,0},{l,t,0}});
    face({{l,b,.18f},{l,t,.18f},{l,t,0},{l,b,0}});face({{r,b,0},{r,t,0},{r,t,.18f},{r,b,.18f}});
}
inline void windowModule() {
    {GlassScope glass;glColor4f(.32f,.65f,.73f,.16f);glBegin(GL_QUADS);
        glVertex3f(-1,-.875f,.06f);glVertex3f(1,-.875f,.06f);glVertex3f(1,.875f,.06f);glVertex3f(-1,.875f,.06f);glEnd();}
    // A joined frame avoids drawing the concealed ends of five overlapping trims.
    color(.72f,.82f,.83f);
    for(auto r:std::vector<glm::vec4>{{-1.05f,-.97f,-.95f,.97f},{.95f,-.97f,1.05f,.97f},{-.95f,-.97f,.95f,-.87f},{-.95f,.87f,.95f,.97f},{-.035f,-.87f,.035f,.87f}}){
        MatrixScope leaf;glTranslatef((r.x+r.z)/2,(r.y+r.w)/2,.18f);glScalef(r.z-r.x,r.w-r.y,1);
        face({{-.5f,-.5f,0},{.5f,-.5f,0},{.5f,.5f,0},{-.5f,.5f,0}});
    }
    for(float x:{-1.05f,1.05f,-.95f,.95f,-.035f,.035f}){
        float h=std::abs(x)<.1f?.87f:std::abs(x)>1?.97f:.87f;
        face({{x,-h,0},{x,-h,.18f},{x,h,.18f},{x,h,0}});}
    for(float y:{-.97f,.97f,-.87f,.87f})face({{-1.05f,y,0},{1.05f,y,0},{1.05f,y,.18f},{-1.05f,y,.18f}});
}
inline void bollard() {
    color(.14f,.20f,.24f);closedCylinder(.14f,.65f,8);
    color(.93f,.70f,.24f);box(0,.56f,0,.25f,.08f,.25f);
    color(.70f,.76f,.76f);box(0,.04f,0,.40f,.08f,.40f);
}
inline void runwayLamp() {
    color(.30f,.36f,.39f);closedCylinder(.22f,.16f,8);
    color(.97f,.77f,.22f);box(0,.23f,0,.28f,.14f,.28f);
    color(.12f,.20f,.22f);box(0,.08f,0,.55f,.08f,.50f);
}
inline void bench() {
    color(.45f,.27f,.14f);box(0,.49f,0,1.8f,.12f,.55f);box(0,.95f,-.26f,1.8f,.60f,.10f);
    color(.15f,.23f,.27f);box(-.65f,.22f,0,.12f,.44f,.40f);box(.65f,.22f,0,.12f,.44f,.40f);
}
// Optional recursive hierarchy: depth 3, 15 branches and 8 low-poly leaf clusters.
inline void treeBranch(int depth,float length) {
    color(.35f,.23f,.15f);closedCylinder(.07f*length,length,6);
    if(depth==0) {MatrixScope m;glTranslatef(0,length,0);color(.22f,.43f,.31f);shapes::sphere(.65f*length,6,4);return;}
    for(int sign:{-1,1}) {MatrixScope m;glTranslatef(0,length,0);glRotatef(sign*29.0f,0,0,1);treeBranch(depth-1,length*.65f);}
}
// Optional surface of revolution. Profile radii/heights are explicit data.
inline void revolvedBeacon() {
    const glm::vec2 profile[]={{0,0},{.8f,0},{.8f,.25f},{.5f,.5f},{.5f,1.2f},{.75f,1.3f},{.6f,1.6f},{0,1.6f}};
    constexpr int slices=16;
    for(int j=0;j<7;++j) for(int i=0;i<slices;++i) {
        auto p=[](glm::vec2 q,float a){return glm::vec3(q.x*std::cos(a),q.y,-q.x*std::sin(a));};
        float a=2*kPi*i/slices,b=2*kPi*(i+1)/slices;
        // Triangles at zero-radius profile endpoints avoid degenerate normals.
        auto u=p(profile[j],a),v=p(profile[j],b),w=p(profile[j+1],b),t=p(profile[j+1],a);
        if(profile[j].x==0) face({u,w,t});
        else if(profile[j+1].x==0) face({u,v,w});
        else face({u,v,w,t});
    }
}
} // namespace team17
