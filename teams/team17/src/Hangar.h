#pragma once
#include "InteriorProps.h"
#include <array>
namespace team17 {
class Hangar {
public:
    struct Solid{glm::vec3 a,b;};
    static constexpr float kX=-61,kZ=-18,kServiceX=8,kServiceWidth=3.6f,kAircraftWidth=18;
    static std::vector<Solid> collisionLayout(){
        std::vector<Solid> v;
        auto add=[&](float x,float y,float z,float w,float h,float d){v.push_back({{kX+x-w/2,y-h/2,kZ+z-d/2},{kX+x+w/2,y+h/2,kZ+z+d/2}});};
        add(0,.15f,0,27,.3f,23);
        // The west wall and full-length tool workcell form one occupied strip.
        add(-11.9f,3.5f,0,3.2f,7,23);add(13.3f,3.5f,0,.4f,7,23);
        for(int side:{-1,1})add(side*11.25f,3.5f,-11.3f,4.5f,7,.4f);
        for(auto p:std::array<glm::vec2,2>{{{-13.5f,6.2f},{9.8f,13.5f}}})add((p.x+p.y)/2,3.5f,11.3f,p.y-p.x,7,.4f);
        add(-2,2.4f,-2,13,4.2f,14); // maintenance aircraft and access stands
        return v;
    }
    static void draw(const InteriorProps& props){
        color(.62f,.66f,.63f);box(0,.15f,0,27,.3f,23);
        color(.78f,.81f,.77f);for(int side:{-1,1})box(side*13.3f,3.5f,0,.4f,7,23);
        {MatrixScope m;glTranslatef(0,7,0);glScalef(13.7f,4,11.7f);color(.34f,.46f,.49f);barrelRoof(true);}
        // Solid gable panels close the vaulted ends above the door headers.
        color(.34f,.46f,.49f);for(int end:{-1,1}){
            std::vector<glm::vec3> g{{0,7,end*11.45f}};
            for(int i=0;i<=16;++i){float a=kPi*i/16;g.push_back({13.426f*std::cos(a),7+3.92f*std::sin(a),end*11.45f});}if(end<0)std::reverse(g.begin(),g.end());face(g);
        }
        // Aircraft door faces the runway (-z). Only a vehicle door faces landside (+z).
        for(int side:{-1,1}){color(.78f,.81f,.77f);box(side*11.25f,3.3f,-11.3f,4.5f,6.6f,.4f);
            color(.12f,.28f,.34f);box(side*11.2f,3.35f,-11.6f,3.8f,6.4f,.20f);
            color(.47f,.59f,.59f);for(int r=0;r<6;++r)box(side*11.2f-1.5f+r*.6f,3.35f,-11.73f,.05f,6.2f,.04f);}
        color(.78f,.81f,.77f);box(0,6.8f,-11.3f,27,.4f,.4f);
        for(auto p:std::array<glm::vec2,2>{{{-13.5f,6.2f},{9.8f,13.5f}}})box((p.x+p.y)/2,3.5f,11.3f,p.y-p.x,7,.4f);
        box(8,5.2f,11.3f,3.6f,3.6f,.4f);
        color(.17f,.32f,.35f);box(8,3.5f,11.55f,3.9f,.22f,.5f);
        for(int i=0;i<3;++i){color(.48f,.58f,.58f);box(8,3.65f+i*.16f,11.55f,3.5f,.12f,.22f);}
        props.signAt("SERVICE VEHICLES","STAFF / TOOLS / MAINTENANCE",8,4.5f,11.55f,7);
        props.signAt("AIRCRAFT ACCESS","RUNWAY SIDE ONLY",0,7.45f,-11.95f,12,180);
        // Interior roof frames, ceiling fittings and a marked east service lane.
        for(float z:{-8.0f,0.0f,8.0f}){color(.34f,.43f,.44f);box(0,7.05f,z,26,.12f,.12f);
            for(int side:{-1,1}){MatrixScope m;glTranslatef(side*7,8.3f,z);glRotatef(side*16,0,0,1);box(0,0,0,13.5f,.10f,.10f);}}
        glPushAttrib(GL_LIGHTING_BIT|GL_CURRENT_BIT);const GLfloat glow[]={.3f,.31f,.26f,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,glow);
        color(.88f,.88f,.76f);for(float z:{-6.0f,5.0f})box(0,6.85f,z,8,.06f,.15f);glPopAttrib();
        color(.92f,.72f,.24f);for(float x:{-9.0f,5.5f})paint(x,(.315f)+.0125f,-2,.08f,15);
        for(float z:{-9.5f,5.5f})paint(-1.75f,(.315f)+.0125f,z,14.5f,.08f);
        paint(8,(.315f)+.0125f,.5f,.10f,20.5f);
        color(.84f,.86f,.77f);paint(-9.55f,(.315f)+.0125f,0,.10f,21);paint(-.7f,(.315f)+.0125f,8.0f,17.8f,.12f);
        props.signAt("MAINTENANCE BAY","KEEP AIRCRAFT AREA CLEAR",-2,5.7f,9.0f,10,180);
        // Tool benches, shelves and labelled cabinets occupy the west-side workcell.
        for(float z:{-7.5f,-2.0f,3.5f,8.5f}){
            color(.24f,.36f,.39f);box(-11.7f,1.0f,z,2.2f,1.4f,3.7f);
            color(.59f,.48f,.33f);box(-11.7f,1.75f,z,2.3f,.10f,3.8f);
            color(.64f,.72f,.70f);for(int i=0;i<3;++i)paint(-10.57f,(.65f+i*.35f)+.0125f,z,.025f,2.8f);
        }
        color(.24f,.36f,.39f);box(-12.2f,3.1f,-4.5f,.65f,.12f,12);
        for(int i=0;i<6;++i){color(.64f,.57f,.39f);box(-12.2f,3.45f,-9.0f+i*2,.6f,.6f,1.2f);}
        props.signAt("TOOLS / SPARES","AUTHORIZED TECHNICIANS",-13.05f,4.3f,0,9,90);
        // Low access platforms beside the nose and engine service positions.
        for(float x:{-5.0f,1.0f}){color(.46f,.55f,.53f);box(x,.65f,-6,1.5f,.7f,2);
            color(.89f,.69f,.23f);box(x,1.04f,-6,1.55f,.08f,2.05f);}
        {MatrixScope m;glTranslatef(-2,1.9f,-2);glRotatef(180,0,1,0);trainer();}
    }
private:
    static void trainer(){
        const glm::vec2 profile[]={{-6,.05f},{-3,.45f},{1.5f,.68f},{4.5f,.50f},{5.2f,.22f}};
        color(.82f,.85f,.81f);
        for(int j=0;j<4;++j){glBegin(GL_QUAD_STRIP);for(int i=0;i<=10;++i){float a=2*kPi*i/10;glNormal3f(std::cos(a),std::sin(a),0);
            for(int k:{j,j+1})glVertex3f(profile[k].y*std::cos(a),profile[k].y*std::sin(a),profile[k].x);}glEnd();}
        color(.20f,.38f,.43f);for(int side:{-1,1}){
            face({{side*.4f,-.1f,-1.8f},{side*6,-.1f,-2.7f},{side*5.8f,.05f,-.9f},{side*.4f,.05f,.6f}});
            face({{side*.3f,.1f,-4.8f},{side*2.2f,.1f,-5.6f},{side*2.1f,.2f,-4.4f},{side*.3f,.2f,-3.8f}});
        }
        color(.16f,.31f,.37f);face({{0,.3f,-5.8f},{0,2.1f,-5.5f},{0,1.8f,-4.8f},{0,.3f,-3.7f}});
        color(.10f,.28f,.36f);face({{-.52f,.42f,1.4f},{.52f,.42f,1.4f},{.32f,1.0f,.1f},{-.32f,1.0f,.1f}});
        for(int side:{-1,1})face({{side*.52f,.42f,1.4f},{side*.32f,1.0f,.1f},{side*.3f,.9f,-1.1f},{side*.55f,.30f,-1.4f}});
        color(.31f,.41f,.42f);box(0,.95f,-.5f,.68f,.07f,1.4f);
        for(int s:{-1,1}){color(.32f,.40f,.40f);box(s*1.0f,-.7f,-.6f,.10f,1.2f,.10f);
            MatrixScope m;glTranslatef(s*1.0f,-1.3f,-.6f);glRotatef(90,0,0,1);color(.08f,.13f,.15f);closedCylinder(.3f,.18f,8);}
        color(.34f,.42f,.41f);box(0,-.85f,3.9f,.09f,1.1f,.09f);
        {MatrixScope m;glTranslatef(0,-1.3f,3.9f);glRotatef(90,0,0,1);color(.08f,.13f,.15f);closedCylinder(.25f,.16f,8);}
        color(.24f,.30f,.31f);box(0,0,5.25f,.12f,2.2f,.10f);color(.91f,.70f,.27f);box(0,0,5.31f,.20f,.20f,.10f);
    }
};
} // namespace team17
