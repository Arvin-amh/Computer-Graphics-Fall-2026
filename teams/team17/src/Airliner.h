#pragma once
#include "AirportGeometry.h"
#include <array>

namespace team17 {
// Authored regional jet. All dimensions are metres; nose points toward +z.
// Shared door coordinates drive the aircraft, boarding cuff and walking routes.
class Airliner {
public:
    static constexpr float kFloor=-.60f,kDoorZ=5.9f,kDoorX=-1.45f;
    static constexpr float kStandZ=-5.5f;
    static glm::vec3 center(int i){return {-21.9f+i*25,2.85f,kStandZ};}
    static glm::vec3 door(int i){return center(i)+glm::vec3{kDoorX,kFloor,kDoorZ};}
    static glm::vec3 turn(int i){return center(i)+glm::vec3{-3.1f,kFloor,kDoorZ};}
    static void draw(bool boarding=true){
        drawExterior(boarding);if(boarding)drawInterior();drawGlazing(boarding);
    }
    // Opaque outside of the aircraft (with the open door leaf when boarding).
    // sealed: the aircraft is moving, the main door is a flush panel in the skin
    // and the rectangular frame that meets the bridge is gone.
    static void drawExterior(bool boarding=true,bool sealed=false){
        fuselage(boarding);windows(boarding);wingsAndTail();
        for(int side:{-1,1}){
            MatrixScope m;glTranslatef(side*3.2f,-.65f,0);engine();
        }
        if(!boarding)gear(0);
        if(sealed){
            color(.80f,.84f,.83f);
            for(size_t j=0;j+1<profile.size();++j){Patch c{2,3.55f,std::max(5.0f,profile[j].x),std::min(6.8f,profile[j+1].x)};if(c.z0<c.z1)patch(c);}
        } else if(boarding)entrance();
    }
    // Landing gear, 0 deg down .. 90 deg folded into the belly. Each leg turns about
    // its hinge at the top: the main legs inwards about z, the nose leg back about x.
    static void gear(float angle){
        for(int side:{-1,1}){MatrixScope m;glTranslatef(side*1.15f,-1.05f,-1.6f);glRotatef(-side*angle,0,0,1);
            color(.41f,.47f,.48f);box(0,-.70f,0,.11f,1.4f,.11f);wheel(0,-1.43f,0);}
        MatrixScope m;glTranslatef(0,-1.2f,7.4f);glRotatef(angle,1,0,0);
        color(.41f,.47f,.48f);box(0,-.75f,0,.1f,1.1f,.1f);wheel(0,-1.28f,0);
    }
    // Cabin and flight deck: only visible from the boarding bridge or inside.
    static void drawInterior(){cabin();cockpit();}
    // Transparent cockpit and cabin glazing, drawn after everything behind it.
    static void drawGlazing(bool boarding=true){glazing(boarding);}
    // Main door leaf, hinged at its forward edge (x -1.52, z 6.85): 0 deg shut in
    // the doorway, about 172 deg folded forward against the nose. M = T(h) Ry(a) T(-h).
    static void doorLeaf(float angle){
        MatrixScope m;glTranslatef(-1.52f,0,6.85f);glRotatef(angle,0,1,0);
        color(.86f,.89f,.87f);box(.04f,.35f,-.9f,.07f,1.85f,1.76f);
        color(.32f,.40f,.41f);box(-.01f,.32f,-.75f,.025f,.06f,.3f);
    }
    // Hold door on the right side, hinged along its top edge (y -.25): it swings
    // up and out about the z axis, 0 deg shut, 100 deg open.
    static void holdDoor(float angle){
        color(.05f,.06f,.07f);box(1.235f,-.60f,3.5f,.03f,.68f,1.0f);  // dark opening behind the leaf
        MatrixScope m;glTranslatef(1.27f,-.25f,3.5f);glRotatef(angle,0,0,1);
        color(.80f,.84f,.83f);box(.02f,-.35f,0,.05f,.70f,1.04f);
    }
private:
    static constexpr std::array<glm::vec2,14> profile{{{-10.8f,.025f},{-9.5f,.32f},{-7,.65f},{-4,.95f},{0,1},{4,1},{5,1},{6.8f,1},{7.6f,.8933333f},{8,.84f},{9.2f,.60f},{9.8f,.34f},{10.1f,.18f},{10.2f,.025f}}};
    static constexpr std::array<float,14> angles{{0,.45f,.90f,1.4f,2.0f,2.35f,2.75f,3.14f,3.55f,4.0f,4.7f,5.3f,5.8f,2*kPi}};
    static float radius(float z){
        for(size_t i=1;i<profile.size();++i)if(z<=profile[i].x){auto a=profile[i-1],b=profile[i];return a.y+(b.y-a.y)*(z-a.x)/(b.x-a.x);}
        return profile.back().y;
    }
    static glm::vec3 skin(float z,float a,float offset=0){float r=radius(z);return {(1.35f*r+offset)*std::cos(a),(1.55f*r+offset)*std::sin(a),z};}
    static void vertex(glm::vec3 p){glVertex3f(p.x,p.y,p.z);}
    struct Patch{float a,b,z0,z1;};
    static std::vector<Patch> openings(bool boarding){
        std::vector<Patch> h;
        if(!boarding)return h;
        h.push_back({2,3.55f,5,6.8f});h.push_back({.45f,1.1f,7.6f,9.2f});h.push_back({2.04f,2.75f,7.6f,9.2f});h.push_back({1.1f,2.04f,8.6f,9.2f});
        for(int side:{-1,1})for(int i=0;i<10;++i){float z=-5.5f+i*.93f;
            h.push_back({side>0?.24f:kPi-.58f,side>0?.58f:kPi-.24f,z-.18f,z+.18f});}
        return h;
    }
    static void patch(Patch p,float offset=0){
        std::vector<float> nodes{p.a};for(float a:angles)if(a>p.a+.0001f&&a<p.b-.0001f)nodes.push_back(a);nodes.push_back(p.b);
        glBegin(GL_QUAD_STRIP);for(float a:nodes){auto n=glm::normalize(glm::vec3{std::cos(a)/1.35f,std::sin(a)/1.55f,.08f});glNormal3f(n.x,n.y,n.z);
            vertex(skin(p.z0,a,offset));vertex(skin(p.z1,a,offset));}glEnd();
    }
    static void fuselage(bool boarding){
        auto holes=openings(boarding);
        for(size_t j=0;j+1<profile.size();++j){
            std::vector<Patch> cells{{0,2*kPi,profile[j].x,profile[j+1].x}};
            for(auto h:holes){std::vector<Patch> next;
                for(auto c:cells){float a=std::max(c.a,h.a),b=std::min(c.b,h.b),z0=std::max(c.z0,h.z0),z1=std::min(c.z1,h.z1);
                    if(a>=b||z0>=z1){next.push_back(c);continue;}
                    if(c.a<a)next.push_back({c.a,a,c.z0,c.z1});if(b<c.b)next.push_back({b,c.b,c.z0,c.z1});
                    if(c.z0<z0)next.push_back({a,b,c.z0,z0});if(z1<c.z1)next.push_back({a,b,z1,c.z1});}
                cells=next;
            }
            color(.90f,.92f,.91f);for(auto c:cells)patch(c);
        }
        for(int side:{-1,1}){color(.02f,.28f,.34f);glBegin(GL_QUAD_STRIP);
            for(float z:{-7.0f,-4.0f,0.0f,4.0f})for(float y:{.08f,.24f}){
                float r=radius(z);float x=side*(1.35f*r*std::sqrt(1-y*y/(1.55f*1.55f*r*r))+.013f);
                glNormal3f(side,0,0);glVertex3f(x,y,z);
            }
            glEnd();
        }
    }
    static void windows(bool detailed){
        if(detailed)return;
        color(.035f,.16f,.23f);for(int side:{-1,1})for(int i=0;i<10;i+=2){float z=-5.5f+i*.93f;
            glNormal3f(side,0,0);glBegin(GL_POLYGON);for(int k=0;k<8;++k){float a=2*kPi*k/8,y=.57f+.21f*std::sin(a),q=z+.16f*std::cos(a),r=radius(q);
                glVertex3f(side*(1.35f*r*std::sqrt(std::max(0.0f,1-y*y/(1.55f*1.55f*r*r)))+.018f),y,q);}glEnd();}
    }
    static void glazing(bool boarding){
        if(!boarding)return;
        auto holes=openings(true);
        // Draw glazing after cabin fixtures. Door opening stays completely clear.
        {GlassScope glass;glColor4f(.24f,.53f,.65f,.16f);for(size_t i=1;i<holes.size();++i){auto h=holes[i];
            for(size_t j=0;j+1<profile.size();++j){auto c=h;c.z0=std::max(c.z0,profile[j].x);c.z1=std::min(c.z1,profile[j+1].x);if(c.z0<c.z1)patch(c);}
        }}
        color(.23f,.32f,.36f);patch({1.55f,1.59f,8.6f,9.2f},.006f);
        glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_LINE_BIT);glDisable(GL_LIGHTING);glLineWidth(2);color(.23f,.32f,.36f);
        for(size_t i=1;i<holes.size();++i){auto h=holes[i];glBegin(GL_LINE_LOOP);vertex(skin(h.z0,h.a,.005f));vertex(skin(h.z1,h.a,.005f));vertex(skin(h.z1,h.b,.005f));vertex(skin(h.z0,h.b,.005f));glEnd();}
        for(float a:{.9f,1.57f,2.35f}){glBegin(GL_LINE_STRIP);for(float z:{7.6f,8.0f,9.2f})vertex(skin(z,a,.005f));glEnd();}glPopAttrib();
    }
    static void foil(glm::vec3 a,glm::vec3 b,glm::vec3 c,glm::vec3 d,float thickness){
        glm::vec3 h{0,thickness,0};face({a,b,c,d});face({d+h,c+h,b+h,a+h});
        face({a,a+h,b+h,b});face({b,b+h,c+h,c});face({c,c+h,d+h,d});face({d,d+h,a+h,a});
    }
    static void wingsAndTail(){
        for(int side:{-1,1}){MatrixScope m;glScalef(float(side),1,1);
            color(.75f,.80f,.82f);{MatrixScope shorter;glScalef(.76f,1,1);foil({1,-.35f,1.3f},{8.6f,.25f,-3.7f},{8.3f,.22f,-5.3f},{1,-.35f,-2.8f},.15f);
            color(.04f,.31f,.37f);face({{8.3f,.37f,-5.3f},{8.6f,.40f,-3.7f},{8.75f,1.25f,-4.2f},{8.55f,1.18f,-5.2f}});
            }color(.76f,.82f,.83f);foil({.45f,.1f,-7.0f},{3.5f,.4f,-8.4f},{3.3f,.4f,-9.3f},{.2f,.1f,-8.8f},.10f);
            color(.25f,.36f,.40f);box(3.2f,-.35f,-.2f,.18f,.75f,1.1f);
        }
        color(.025f,.29f,.36f);
        // A swept vertical stabilizer, rather than a scaled copy of the main wing.
        const glm::vec3 a{-.08f,.65f,-6.6f},b{-.08f,3.5f,-8.0f},c{-.08f,3.35f,-9.25f},d{-.08f,.35f,-9.4f},h{.16f,0,0};
        face({a,b,c,d});face({d+h,c+h,b+h,a+h});face({a,a+h,b+h,b});face({b,b+h,c+h,c});face({c,c+h,d+h,d});

    }
    static void engine(){
        const glm::vec2 rings[]={{-1.3f,.43f},{-.65f,.69f},{.8f,.67f},{1.35f,.60f}};
        color(.73f,.79f,.80f);
        for(int j=0;j<3;++j){glBegin(GL_QUAD_STRIP);for(int i=0;i<=12;++i){float a=2*kPi*i/12;glNormal3f(std::cos(a),std::sin(a),0);
            for(int q:{j,j+1})glVertex3f(rings[q].y*std::cos(a),rings[q].y*std::sin(a),rings[q].x);
        }glEnd();}
        color(.35f,.44f,.47f);glNormal3f(0,0,1);glBegin(GL_QUAD_STRIP);
        for(int i=0;i<=12;++i){float a=2*kPi*i/12;for(float r:{.60f,.46f})glVertex3f(r*std::cos(a),r*std::sin(a),1.36f);}glEnd();
        color(.035f,.07f,.09f);glBegin(GL_TRIANGLE_FAN);glVertex3f(0,0,1.25f);
        for(int i=0;i<=12;++i){float a=2*kPi*i/12;glVertex3f(.46f*std::cos(a),.46f*std::sin(a),1.25f);}glEnd();
        color(.36f,.43f,.45f);glBegin(GL_TRIANGLES);for(int i=0;i<10;++i){float a=2*kPi*i/10;glVertex3f(.1f*std::cos(a),.1f*std::sin(a),1.28f);glVertex3f(.43f*std::cos(a),.43f*std::sin(a),1.28f);glVertex3f(.39f*std::cos(a+.21f),.39f*std::sin(a+.21f),1.28f);}glEnd();
    }
    static void wheel(float x,float y,float z){MatrixScope m;glTranslatef(x,y,z);glRotatef(90,0,0,1);color(.065f,.08f,.09f);closedCylinder(.32f,.22f,8);}
    static void entrance(){
        color(.19f,.28f,.30f);
        box(-1.45f,.40f,5,.07f,2.05f,.07f);box(-1.45f,.40f,6.8f,.07f,2.05f,.07f);box(-1.45f,1.43f,5.9f,.07f,.07f,1.87f);
        // Door reveals join the rectangular frame to the curved cut skin.
        for(float z:{5.0f,6.8f})for(int i=4;i<8;++i){auto a=skin(z,angles[i]),b=skin(z,angles[i+1]);
            glNormal3f(0,0,z<6?-1:1);glBegin(GL_QUADS);glVertex3f(-1.45f,a.y,z);vertex(a);vertex(b);glVertex3f(-1.45f,b.y,z);glEnd();
        }
        glNormal3f(0,-1,0);glBegin(GL_QUADS);glVertex3f(-1.45f,1.425f,5);vertex(skin(5,2.0f));vertex(skin(6.8f,2.0f));glVertex3f(-1.45f,1.425f,6.8f);glEnd();
        // The leaf itself moves: doorLeaf().
    }
    static void seat(float x,float z){
        color(.08f,.24f,.32f);face({{x-.20f,-.16f,z-.22f},{x+.20f,-.16f,z-.22f},{x+.20f,-.16f,z+.22f},{x-.20f,-.16f,z+.22f}});
        face({{x-.20f,-.16f,z-.22f},{x-.20f,.53f,z-.29f},{x+.20f,.53f,z-.29f},{x+.20f,-.16f,z-.22f}});
        color(.62f,.68f,.66f);box(x,-.40f,z,.07f,.40f,.30f);
    }
    static void cockpit(){
        color(.39f,.43f,.44f);box(0,-.65f,7.78f,1.1f,.10f,1.56f);
        // Partition follows the fuselage ellipse, with a real 96 cm central door.
        color(.62f,.68f,.66f);const float z=7.05f;
        for(int side:{-1,1})for(int i=0;i<4;++i){float ys[]={-.60f,0,.65f,1.05f,1.3f},a=ys[i],b=ys[i+1];
            auto edge=[&](float y){float r=radius(z);return 1.35f*r*.97f*std::sqrt(std::max(0.0f,1-y*y/(1.55f*1.55f*r*r*.97f*.97f)));};
            face({{side*.48f,a,z},{side*edge(a),a,z},{side*edge(b),b,z},{side*.48f,b,z}});
        }
        float crown=1.55f*radius(z)*.97f;glNormal3f(0,0,-1);glBegin(GL_POLYGON);
        for(int i=0;i<=8;++i){float a=std::asin(1.3f/crown)+(kPi-2*std::asin(1.3f/crown))*i/8;glVertex3f(1.35f*radius(z)*.97f*std::cos(a),crown*std::sin(a),z);}glEnd();
        color(.20f,.29f,.32f);for(int side:{-1,1})box(side*.49f,.35f,7.025f,.04f,1.9f,.05f);box(0,1.31f,7.025f,1.02f,.05f,.05f);
        {MatrixScope m;glTranslatef(-.49f,0,7.02f);glRotatef(95,0,1,0);color(.32f,.42f,.43f);box(.45f,.35f,0,.90f,1.85f,.045f);}
        for(int side:{-1,1}){seat(side*.63f,8.05f);color(.17f,.23f,.26f);box(side*.63f,.19f,8.5f,.04f,.40f,.04f);box(side*.63f,.39f,8.48f,.36f,.045f,.045f);}
        color(.12f,.18f,.21f);box(0,.20f,8.65f,1.65f,.60f,.36f);box(0,-.18f,8.15f,.25f,.60f,.85f);
        for(int i=0;i<3;++i){color(.12f,.44f,.50f);box(-.54f+i*.54f,.27f,8.46f,.43f,.28f,.015f);
            float x=-.54f+i*.54f;
            color(.30f,.51f,.66f);face({{x-.19f,.27f,8.447f},{x+.19f,.27f,8.447f},{x+.19f,.39f,8.447f},{x-.19f,.39f,8.447f}});
            color(.52f,.35f,.21f);face({{x-.19f,.15f,8.447f},{x+.19f,.15f,8.447f},{x+.19f,.27f,8.447f},{x-.19f,.27f,8.447f}});
            color(.71f,.84f,.73f);box(x,.27f,8.438f,.34f,.018f,.008f);box(x,.27f,8.433f,.014f,.13f,.008f);}
        color(.85f,.68f,.29f);for(int side:{-1,1})box(side*.07f,.17f,8.15f,.035f,.14f,.035f);
    }
    static void cabin(){
        color(.39f,.43f,.44f);box(0,-.65f,1.5f,2.2f,.10f,11);
        box(-1.275f,-.65f,5.9f,.35f,.10f,1.8f);
        // End partitions follow the curved skin, so their corners never protrude outside.
        color(.62f,.68f,.66f);
        for(float z:{-4.05f}){glNormal3f(0,0,z<0?1:-1);glBegin(GL_TRIANGLE_FAN);
            glVertex3f(0,.1f,z);glVertex3f(-1.1f,kFloor,z);
            for(int i=8;i>=0;--i){auto p=skin(z,angles[i]);glVertex3f(p.x*.95f,p.y*.95f,z);}
            glVertex3f(1.1f,kFloor,z);glVertex3f(-1.1f,kFloor,z);glEnd();
        }
        for(float z:{-2.5f,-.5f,1.5f,3.5f})for(int side:{-1,1})seat(side*.80f,z);
        color(.77f,.80f,.75f);box(.67f,-.08f,6.5f,.65f,1.05f,.65f);
    }
};
} // namespace team17
