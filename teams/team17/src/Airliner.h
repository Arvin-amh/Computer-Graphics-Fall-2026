#pragma once
#include "AirportGeometry.h"
#include <array>

namespace team17 {
// Authored regional jet. All dimensions are metres; nose points toward +z.
// Shared door coordinates drive the aircraft, boarding cuff and walking routes.
class Airliner {
public:
    static constexpr float kFloor=-.60f,kDoorZ=5.9f,kDoorX=-1.45f;
    static glm::vec3 center(int i){return {-21.9f+i*25,2.85f,-13};}
    static glm::vec3 door(int i){return center(i)+glm::vec3{kDoorX,kFloor,kDoorZ};}
    static glm::vec3 turn(int i){return center(i)+glm::vec3{-3.1f,kFloor,kDoorZ};}
    static void draw(bool boarding=true){
        fuselage(boarding);windows(boarding);wingsAndTail();
        for(int side:{-1,1}){
            MatrixScope m;glTranslatef(side*3.2f,-.65f,0);engine();
        }
        landingGear();
        if(boarding){entrance();cabin();}
    }
private:
    static constexpr std::array<glm::vec2,13> profile{{{-10.8f,.025f},{-9.5f,.32f},{-7,.65f},{-4,.95f},{0,1},{4,1},{5,1},{6.8f,1},{8,.84f},{9.2f,.60f},{9.8f,.34f},{10.1f,.18f},{10.2f,.025f}}};
    static constexpr std::array<float,14> angles{{0,.45f,.90f,1.4f,2.0f,2.35f,2.75f,3.14f,3.55f,4.0f,4.7f,5.3f,5.8f,2*kPi}};
    static float radius(float z){
        for(size_t i=1;i<profile.size();++i)if(z<=profile[i].x){auto a=profile[i-1],b=profile[i];return a.y+(b.y-a.y)*(z-a.x)/(b.x-a.x);}
        return profile.back().y;
    }
    static glm::vec3 skin(float z,float a,float offset=0){float r=radius(z);return {(1.35f*r+offset)*std::cos(a),(1.55f*r+offset)*std::sin(a),z};}
    static void vertex(glm::vec3 p){glVertex3f(p.x,p.y,p.z);}
    static void fuselage(bool boarding){
        for(size_t j=0;j+1<profile.size();++j){
            float slope=(profile[j+1].y-profile[j].y)/(profile[j+1].x-profile[j].x);
            auto strip=[&](int first,int last){glBegin(GL_QUAD_STRIP);
                for(int k=first;k<=last;++k){float a=angles[k];auto n=glm::normalize(glm::vec3{std::cos(a)/1.35f,std::sin(a)/1.55f,-slope});
                    if(std::sin(a)<-.35f)color(.66f,.72f,.74f);else color(.90f,.92f,.91f);
                    glNormal3f(n.x,n.y,n.z);vertex(skin(profile[j].x,a));vertex(skin(profile[j+1].x,a));
                }glEnd();};
            // Remove actual shell faces at the port-side forward passenger door.
            if(boarding && profile[j].x==5){strip(0,4);strip(8,13);}else strip(0,13);
        }
        // Thin airline stripe follows the same curved surface as the fuselage.
        for(int side:{-1,1}){color(.02f,.28f,.34f);glBegin(GL_QUAD_STRIP);
            for(float z:{-7.0f,-4.0f,0.0f,4.0f})for(float y:{.08f,.24f}){
                float r=radius(z);float x=side*(1.35f*r*std::sqrt(1-y*y/(1.55f*1.55f*r*r))+.013f);
                glNormal3f(side,0,0);glVertex3f(x,y,z);
            }glEnd();}
    }
    static void windows(bool detailed){
        color(.035f,.16f,.23f);
        for(int side:{-1,1})for(int i=0;i<10;i+=(detailed?1:2)){float z=-5.5f+i*.93f;
            glNormal3f(side,0,0);glBegin(GL_TRIANGLE_FAN);
            auto p=[&](float y,float q){float r=radius(q),x=side*(1.35f*r*std::sqrt(std::max(0.0f,1-y*y/(1.55f*1.55f*r*r)))+.018f);glVertex3f(x,y,q);};
            p(.57f,z);for(int k=0;k<=8;++k){float a=2*kPi*k/8;p(.57f+.21f*std::sin(a),z+.16f*std::cos(a));}glEnd();
        }
        // Cockpit glazing wraps around the tapered nose instead of a box canopy.
        for(int side:{-1,1})for(int i=0;i<2;++i){float a=.45f+i*.32f,b=a+.29f;
            if(side<0){a=kPi-a;b=kPi-b;}
            glNormal3f(side,.4f,.5f);glBegin(GL_QUADS);vertex(skin(8.10f,a,.018f));vertex(skin(9.12f,a,.018f));vertex(skin(9.12f,b,.018f));vertex(skin(8.10f,b,.018f));glEnd();
        }
    }
    static void foil(glm::vec3 a,glm::vec3 b,glm::vec3 c,glm::vec3 d,float thickness){
        glm::vec3 h{0,thickness,0};face({a,b,c,d});face({d+h,c+h,b+h,a+h});
        face({a,a+h,b+h,b});face({b,b+h,c+h,c});face({c,c+h,d+h,d});face({d,d+h,a+h,a});
    }
    static void wingsAndTail(){
        for(int side:{-1,1}){MatrixScope m;glScalef(float(side),1,1);
            color(.75f,.80f,.82f);foil({1,-.35f,1.3f},{8.6f,.25f,-3.7f},{8.3f,.22f,-5.3f},{1,-.35f,-2.8f},.15f);
            color(.04f,.31f,.37f);face({{8.3f,.37f,-5.3f},{8.6f,.40f,-3.7f},{8.75f,1.25f,-4.2f},{8.55f,1.18f,-5.2f}});
            color(.76f,.82f,.83f);foil({.45f,.1f,-7.0f},{3.5f,.4f,-8.4f},{3.3f,.4f,-9.3f},{.2f,.1f,-8.8f},.10f);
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
    static void wheel(float x,float y,float z){MatrixScope m;glTranslatef(x,y,z);glRotatef(90,0,0,1);color(.065f,.08f,.09f);shapes::cylinder(.32f,.22f,8);}
    static void landingGear(){
        for(int side:{-1,1}){color(.41f,.47f,.48f);box(side*1.15f,-1.75f,-1.6f,.11f,1.4f,.11f);wheel(side*1.15f,-2.48f,-1.6f);}
        color(.41f,.47f,.48f);box(0,-1.95f,7.4f,.1f,1.1f,.1f);wheel(0,-2.48f,7.4f);
    }
    static void entrance(){
        color(.19f,.28f,.30f);
        box(-1.45f,.40f,5,.07f,2.05f,.07f);box(-1.45f,.40f,6.8f,.07f,2.05f,.07f);box(-1.45f,1.43f,5.9f,.07f,.07f,1.87f);
        // Door reveals join the rectangular frame to the curved cut skin.
        for(float z:{5.0f,6.8f})for(int i=4;i<8;++i){auto a=skin(z,angles[i]),b=skin(z,angles[i+1]);
            glNormal3f(0,0,z<6?-1:1);glBegin(GL_QUADS);glVertex3f(-1.45f,a.y,z);vertex(a);vertex(b);glVertex3f(-1.45f,b.y,z);glEnd();
        }
        glNormal3f(0,-1,0);glBegin(GL_QUADS);glVertex3f(-1.45f,1.425f,5);vertex(skin(5,2.0f));vertex(skin(6.8f,2.0f));glVertex3f(-1.45f,1.425f,6.8f);glEnd();
        // Open leaf lies forward of the doorway, away from the boarding passage.
        color(.86f,.89f,.87f);box(-1.48f,.35f,7.55f,.07f,1.85f,1.22f);
        color(.32f,.40f,.41f);box(-1.53f,.32f,7.7f,.025f,.06f,.3f);
    }
    static void seat(float x,float z){
        color(.08f,.24f,.32f);face({{x-.20f,-.16f,z-.22f},{x+.20f,-.16f,z-.22f},{x+.20f,-.16f,z+.22f},{x-.20f,-.16f,z+.22f}});
        face({{x-.20f,-.16f,z-.22f},{x-.20f,.53f,z-.29f},{x+.20f,.53f,z-.29f},{x+.20f,-.16f,z-.22f}});
        color(.62f,.68f,.66f);box(x,-.40f,z,.07f,.40f,.30f);
    }
    static void cabin(){
        color(.39f,.43f,.44f);box(0,-.65f,1.5f,2.2f,.10f,11);
        box(-1.275f,-.65f,5.9f,.35f,.10f,1.8f);
        // End partitions follow the curved skin, so their corners never protrude outside.
        color(.62f,.68f,.66f);
        for(float z:{-4.05f,7.05f}){glNormal3f(0,0,z<0?1:-1);glBegin(GL_TRIANGLE_FAN);
            glVertex3f(0,.1f,z);glVertex3f(-1.1f,kFloor,z);
            for(int i=8;i>=0;--i){auto p=skin(z,angles[i]);glVertex3f(p.x*.95f,p.y*.95f,z);}
            glVertex3f(1.1f,kFloor,z);glVertex3f(-1.1f,kFloor,z);glEnd();
        }
        for(float z:{-2.5f,-.5f,1.5f,3.5f})for(int side:{-1,1})seat(side*.80f,z);
        color(.77f,.80f,.75f);box(.67f,-.08f,6.5f,.65f,1.05f,.65f);
    }
};
} // namespace team17
