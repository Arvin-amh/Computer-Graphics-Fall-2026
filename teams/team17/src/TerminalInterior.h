#pragma once
#include "InteriorProps.h"
#include <array>
#include <functional>

namespace team17 {
// Compact furnishings inside the EXISTING 42 x 17 m terminal and 23 x 15 m CIP.
// No replacement plot, aircraft, roof, grass or facade is drawn by this class.
class TerminalInterior {
public:
    static constexpr float kGround=.30f,kUpper=3.51f;
    struct ColliderBox {glm::vec3 minimum,maximum;};
    void init(Context& ctx) {
        props_.initFont(ctx);
        const float sx=ctx.plot().width/160,sz=ctx.plot().depth/100;
        for(const auto& b:collisionLayout())ctx.addCollider({b.minimum.x*sx,b.minimum.y,b.minimum.z*sz},{b.maximum.x*sx,b.maximum.y,b.maximum.z*sz});
    }
    void lighting(const glm::vec3& eye) const {
        const bool inside=(eye.x>-39&&eye.x<3&&eye.z>14.5f&&eye.z<31.6f)||(eye.x>8.5f&&eye.x<31.5f&&eye.z>15.5f&&eye.z<30.5f);
        if(!inside)return;
        const GLfloat diffuse[]={.35f,.33f,.27f,1},ambient[]={.018f,.018f,.015f,1};
        const GLfloat pos[4][4]={{-30,2.9f,27,1},{-5,2.9f,20,1},{-19,7.2f,23,1},{20,4.5f,23,1}};
        for(int i=0;i<4;++i){GLenum id=GL_LIGHT1+i;glEnable(id);glLightfv(id,GL_POSITION,pos[i]);glLightfv(id,GL_DIFFUSE,diffuse);glLightfv(id,GL_AMBIENT,ambient);glLightf(id,GL_LINEAR_ATTENUATION,.05f);glLightf(id,GL_QUADRATIC_ATTENUATION,.025f);}
    }
    void drawTerminal(bool showUpper=true) const {
        // Both stairs have corresponding holes in these slabs and their colliders.
        if(showUpper){
            color(.30f,.35f,.34f);
            for(const auto& q:upperSlabs())box(q.x,3.40f,q.y,q.z,.22f,q.w);
            at(0,kUpper,0,[&]{departures();});
        }
        at(0,kGround,0,[&]{arrivals();});
        stairs(-18,7.3f,false);stairs(-18,-7.3f,true);
        ceilingLights();
    }
    void drawCip() const {
        at(0,kGround,0,[&]{
            at(-6,0,3,[&]{props_.desk("CIP RECEPTION","AP AIRPORT",3);});
            for(int i=0;i<4;++i)at(-5+i*3.2f,0,-1,[]{InteriorProps::chair(true);});
            at(0,0,1,[]{InteriorProps::table();});
            color(.50f,.41f,.31f);box(-6,.46f,-4,3,.28f,1);box(-6,.92f,-4.45f,3,.8f,.16f);
            at(6,0,-4,[&]{props_.desk("BUFFET","DRINKS / SNACKS",4);});
            at(-1,0,-5,[&]{props_.desk("BUSINESS","WI-FI / USB",3);});
            at(-1,0,-6.9f,[&]{props_.signAt("FLIGHTS","AP101 ON TIME",0,2.7f,0,5);});
            at(8,0,2,[]{InteriorProps::table();});
            for(int s:{-1,1})at(8+s,0,2,[]{InteriorProps::chair(true);});
            color(.65f,.60f,.51f);box(9.2f,1.5f,-1,.12f,3,9);
            for(int i=0;i<2;++i)at(9.1f,0,-3+i*4,[&,i]{props_.signAt(i?"SHOWER / WC":"MEETING","PRIVATE",0,2.0f,0,2,-90);});
            at(-9,0,-5,[]{InteriorProps::plant();});
            at(-5,0,1,[]{InteriorProps::person(1);});
        });
    }
    // Shared with the route test; coordinates here are plot-local, not room-local.
    static std::vector<ColliderBox> collisionLayout() {
        std::vector<ColliderBox> out;
        auto local=[&](float x,float y,float z,float w,float h,float d){out.push_back({{x-18-w/2,y-h/2,z+23-d/2},{x-18+w/2,y+h/2,z+23+d/2}});};
        local(0,.15f,0,41.6f,.3f,16.6f);
        for(const auto& q:upperSlabs())local(q.x,3.40f,q.y,q.z,.22f,q.w);
        local(-20.85f,4,0,.3f,8,17);local(20.85f,4,0,.3f,8,17);
        // Original central front entrance; two rear openings serve gates/arrivals.
        for(auto q:std::array<glm::vec2,2>{{{-21,-2.2f},{2.2f,21}}})local((q.x+q.y)/2,4,8.35f,q.y-q.x,8,.3f);
        local(0,5.6f,8.35f,4.4f,4.8f,.3f);
        for(auto q:std::array<glm::vec2,3>{{{-21,-2.2f},{2.2f,11.8f},{14.2f,21}}})local((q.x+q.y)/2,4,-8.35f,q.y-q.x,8,.3f);
        local(0,5.4f,-8.35f,4.4f,5.2f,.3f);local(13,5.4f,-8.35f,2.4f,5.2f,.3f);
        for(int i=0;i<13;++i){float h=(i+1)*(kUpper-kGround)/13;
            local(-18,kGround+h/2,7.3f-i*.35f,3,h,.35f);
            local(-18,kGround+h/2,-7.3f+i*.30f,3,h,.30f);
        }
        // Controls only have openings at x=-11; the public stair ends before them.
        for(float z:{1.0f,-2.7f})for(auto q:std::array<glm::vec2,2>{{{-20.6f,-12.4f},{-9.6f,20.6f}}})local((q.x+q.y)/2,5.2f,z,q.y-q.x,3.4f,.12f);
        local(3,1.8f,-2.8f,.14f,3,10.6f);local(-8.8f,1.8f,2.5f,23.6f,3,.14f);
        // Arrival passport and customs openings, separate from public/gate hall.
        for(auto q:std::array<glm::vec2,2>{{{3,11.6f},{14.4f,20.6f}}})local((q.x+q.y)/2,1.8f,-5.2f,q.y-q.x,3,.12f);
        for(auto q:std::array<glm::vec2,3>{{{3,6.8f},{9.2f,15.8f},{18.2f,20.6f}}})local((q.x+q.y)/2,1.8f,2.5f,q.y-q.x,3,.12f);
        for(float x:{8.0f,16.0f})local(x,.8f,-1.3f,5.4f,1,2.4f);
        for(float x:{-11.0f,-5.0f,1.0f,7.0f,13.0f,18.0f})local(x,kUpper+.55f,5.0f,3.2f,1.1f,1.1f);
        // Seven steps reach the EXISTING gate deck (top 1.76 m, z=7..11).
        for(int i=0;i<7;++i){float top=kGround+(i+1)*(1.76f-kGround)/7;local(0,top/2,-8.7f-i*.6f,2.8f,top,.6f);}
        auto deck=[&](float x,float z,float w,float d){out.push_back({{x-w/2,1.54f,z-d/2},{x+w/2,1.76f,z+d/2}});};
        deck(-7.65f,9,68.7f,4);
        for(int i=0;i<7;++i){float x=32.3f-i*.9f,h=(i+1)*1.76f/7;out.push_back({{x-.45f,0,7.6f},{x+.45f,h,10.4f}});}
        for(int i=0;i<3;++i){float stand=-30+i*25;deck(stand-8,-.65f,2.4f,15.3f);deck(stand-4.7f,-8.3f,6.6f,2.4f);}
        out.push_back({{8.7f,0,15.8f},{31.3f,.3f,30.2f}}); // existing CIP floor
        return out;
    }
private:
    InteriorProps props_;
    static std::array<glm::vec4,5> upperSlabs(){return {{{3.3f,0,34.6f,16},{-17.3f,-.3f,6.6f,6.4f},{-17.3f,7.85f,6.6f,.3f},{-17.3f,-7.85f,6.6f,.3f},{-20.3f,0,.6f,16}}};}
    template<typename F> static void at(float x,float y,float z,F fn){MatrixScope m;glTranslatef(x,y,z);fn();}
    void label(const std::string& a,const std::string& b,float x,float y,float z,float w=5,float yaw=0)const{props_.signAt(a,b,x,y,z,w,yaw);}
    static void stairs(float x,float z,bool reverse) {
        for(int i=0;i<13;++i){float h=(i+1)*(kUpper-kGround)/13;
            color(.65f,.68f,.63f);box(x,kGround+h/2,z+(reverse?i*.30f:-i*.35f),3,h,reverse?.30f:.35f);
            color(.89f,.72f,.28f);box(x,kGround+h+.012f,z+(reverse?i*.30f:-i*.35f),3,.02f,.045f);
        }
        for(int side:{-1,1})at(x+side*1.55f,2.8f,z+(reverse?1.8f:-2.1f),[reverse]{glRotatef(reverse?-41.7f:35.2f,1,0,0);color(.19f,.32f,.35f);box(0,0,0,.07f,.07f,5.2f);});
    }
    void departures() const {
        for(int i=0;i<6;++i){const float x=i==5?18:-11+i*6;
            at(x,0,5,[&,i]{
                props_.desk("CHECK-IN "+std::to_string(i+1),i<3?"ECONOMY":"BUSINESS / PRIORITY",3.2f);
                color(.18f,.28f,.30f);box(2.0f,.67f,0,.7f,.3f,2.3f);
                color(.59f,.67f,.64f);box(2.0f,.86f,.7f,.8f,.08f,.6f);
                at(2,.88f,-.3f,[]{InteriorProps::bag(.23f,.39f,.48f);});
                at(0,0,-1.2f,[]{InteriorProps::person(0);});
                at(0,0,2,[]{InteriorProps::queue(1.4f,2.5f);});
            });
        }
        for(int i=0;i<2;++i)at(9+i*3,0,2.4f,[&]{color(.58f,.64f,.64f);box(0,.65f,0,.5f,1.3f,.5f);at(0,1.2f,0,[]{InteriorProps::monitor();});});
        label("SELF CHECK-IN","BAG DROP / OVERSIZED",15,2.8f,2.5f,7);
        label("SECURITY","BOARDING PASS",-11,2.8f,1.4f,5);
        for(float z:{1.0f,-2.7f}){
            color(.47f,.58f,.58f);box(-16.5f,1.5f,z,8.2f,3,.10f);box(5.5f,1.5f,z,30.2f,3,.10f);
        }
        // Compact walk-through detector and scanner, no temporal animation.
        color(.56f,.65f,.64f);box(-11.9f,1.1f,-.1f,.12f,2.2f,.4f);box(-10.1f,1.1f,-.1f,.12f,2.2f,.4f);box(-11,2.25f,-.1f,1.9f,.15f,.4f);
        color(.14f,.26f,.30f);box(-8.1f,.6f,-.4f,1.2f,.3f,2.3f);box(-8.1f,1.15f,-.8f,1.3f,.8f,1.1f);
        color(.72f,.77f,.74f);box(-8.1f,.8f,.3f,.65f,.08f,.5f);
        at(-13.5f,0,-.2f,[]{InteriorProps::person(0);});
        label("PASSPORT CONTROL","ALL PASSPORTS / E-GATE",-11,2.8f,-2.2f,7);
        at(-8,0,-3.3f,[&]{props_.desk("PASSPORT","DOCUMENT READER",2.1f);});
        at(-13.3f,0,-3.3f,[]{InteriorProps::person(0);});
        at(-11,0,-6,[&]{shelf("DUTY FREE");});
        const char* food[]={"COFFEE","BAKERY","FAST FOOD","WORLD FOOD"};
        for(int i=0;i<4;++i)at(-3+i*6,0,-6,[&,i]{props_.desk(food[i],"ORDER / PICKUP",3.2f);});
        for(int i=0;i<2;++i)at(3+i*7,0,-3.8f,[]{InteriorProps::table();at(-1,0,0,[]{InteriorProps::chair();});});
        label("BOARDING A01-A03","WEST STAIRS DOWN",-18,2.7f,-2.6f,5);
        at(18,0,-3.6f,[]{InteriorProps::bin();});
    }
    void arrivals() const {
        at(-4,0,5.2f,[&]{props_.desk("INFORMATION","AP INTERNATIONAL",3);});
        label("DEPARTURES","WEST STAIRS / CHECK-IN",-13,2.0f,6.0f,7);
        label("ARRIVALS / FLIGHTS","AP101 12:40 / AP208 13:15",5,2.0f,6.8f,8);
        at(15,0,5.5f,[&]{props_.desk("CAR RENTAL","TAXI / BUS / HOTEL",4);});
        at(9,0,6,[&]{props_.desk("CAFE","COFFEE",2.5f);});
        for(int i=0;i<2;++i)at(-11+i*3,0,5,[&]{color(.48f,.59f,.60f);box(0,.7f,0,.65f,1.4f,.6f);at(0,1.2f,0,[]{InteriorProps::monitor();});});
        label("ATM / EXCHANGE","PUBLIC HALL",-10,1.9f,4.9f,5);
        at(0,0,6.2f,[]{InteriorProps::person(2,true);});
        at(-15,0,5,[]{InteriorProps::plant();});
        color(.60f,.68f,.65f);box(3,1.5f,-2.8f,.14f,3,10.6f);box(-8.8f,1.5f,2.5f,23.6f,3,.14f);
        // Ground west boarding room: rear door reaches the original exterior gates.
        at(-6,0,-6,[&]{props_.desk("GATES A01-A03","EXISTING APRON BRIDGES",3);});
        for(int i=0;i<4;++i)at(-12+i*2,0,-3.5f,[]{InteriorProps::chair();});
        label("BOARDING EXIT","FOLLOW REAR STEPS",0,2.2f,-7.8f,4);
        at(-9,0,-4.8f,[]{InteriorProps::person(1,true);});
        // Ground east arrivals: rear entry, passport, belts and customs.
        for(auto q:std::array<glm::vec2,2>{{{3,11.6f},{14.4f,20.6f}}}){color(.57f,.66f,.63f);box((q.x+q.y)/2,1.5f,-5.2f,q.y-q.x,3,.12f);}
        at(16,0,-6.6f,[&]{props_.desk("ARRIVAL PASSPORT","DOCUMENT READER",2.7f);});
        label("PASSPORT","ARRIVALS",13,1.6f,-5.6f,3.5f);
        for(int i=0;i<2;++i)at(8+i*8,0,-1.3f,[&,i]{carousel(i+1);});
        for(auto q:std::array<glm::vec2,3>{{{3,6.8f},{9.2f,15.8f},{18.2f,20.6f}}}){color(.57f,.66f,.63f);box((q.x+q.y)/2,1.5f,2.5f,q.y-q.x,3,.12f);}
        label("GREEN CHANNEL","NOTHING TO DECLARE",8,1.5f,2.25f,4,180);
        label("RED CHANNEL","GOODS TO DECLARE",17,1.5f,2.25f,3.5f,180);
        at(19,0,5,[]{InteriorProps::trolley();});
        at(5,0,-2.8f,[]{InteriorProps::person(2,true);});
        label("EXIT / TRANSPORT","MEETING POINT",0,1.5f,7.8f,4,180);
        label("WC / ACCESSIBLE","LIFT - STATIC MODEL",-16,1.8f,1,4);
        color(.21f,.35f,.38f);box(-19,1.1f,0,.08f,2.2f,1.4f);box(-19,1.1f,1.8f,.08f,2.2f,1.4f);
        color(.78f,.20f,.15f);box(-20.4f,1.0f,1,.14f,.5f,.25f);
    }
    void shelf(const std::string& title) const {
        color(.49f,.35f,.23f);box(0,.55f,0,4,1.1f,.7f);
        for(int i=0;i<5;++i){color(.34f+i*.08f,.31f,.42f);box(-1.5f+i*.75f,1.3f,0,.35f,.4f,.3f);}
        label(title,"PERFUME / GIFTS",0,2.0f,-.1f,4.5f);
    }
    void carousel(int n) const {
        // A closed racetrack, authored from straight sections and rounded ends.
        color(.20f,.31f,.34f);box(0,.6f,0,3,.28f,2.2f);
        for(int s:{-1,1})at(s*1.5f,.46f,0,[]{glScalef(1,1,1.1f);shapes::cylinder(1,.28f,8);});
        for(int i=0;i<3;++i)at(-1.6f+i*1.6f,.75f,i%2?.7f:-.7f,[i]{glScalef(.8f,.8f,.8f);InteriorProps::bag(.2f+i*.2f,.32f,.43f);});
        label("CAROUSEL 0"+std::to_string(n),"BAGGAGE RECLAIM",0,1.7f,-1.2f,4);
    }
    static void ceilingLights() {
        glPushAttrib(GL_LIGHTING_BIT|GL_CURRENT_BIT);const GLfloat glow[]={.35f,.34f,.24f,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,glow);
        color(.85f,.85f,.68f);for(float x:{-10.0f,4.0f,17.0f})box(x,3.22f,5,2,.05f,.13f);
        glPopAttrib();
    }
};
} // namespace team17
