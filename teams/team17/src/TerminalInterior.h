#pragma once
#include "InteriorProps.h"
#include <cstdlib>
#include <array>
#include <functional>
#include <fstream>
#include <utility>

namespace team17 {
class TerminalInterior {
    struct Pane { glm::vec3 center;float w,h,yaw;bool horizontal=false;int level=0; };
public:
    void init(Context& ctx) {
        props_.initFont(ctx);sx_=ctx.plot().width/160;sz_=ctx.plot().depth/100;
        const char* mode=std::getenv("CITYLAB_INTERIOR_CUTAWAY");cutaway_=mode?std::atoi(mode):0;
        buildList(ground_,[&]{groundFloor();});buildList(upper_,[&]{upperFloor();});
        buildList(shell_,[&]{architecture();});buildList(roof_,[&]{roof();});
        colliders(ctx);createPanes();
        ctx.log("INTERIOR: arrivals below / departures above / R cutaway / 1-9 navigation markers");
    }
    void draw(const Context& ctx) const {
        MatrixScope root;glScalef(sx_,1,sz_);
        lighting();
        glCallList(shell_);glCallList(ground_);
        if(cutaway_!=2)glCallList(upper_);
        if(cutaway_==0)glCallList(roof_);
        glass(ctx.frame().cameraPosition);
        if(marker_>0) {
            const auto p=waypoints()[marker_-1];
            MatrixScope m;glTranslatef(p.x,p.y,p.z);color(.96f,.68f,.18f);shapes::cylinder(.25f,.8f,8);
            props_.signAt("VIEW "+std::to_string(marker_),"NAVIGATION POINT",0,1.2f,0,4);
        }
    }
    void onKey(int key) {if(key=='r')cutaway_=(cutaway_+1)%3;if(key>='1'&&key<='9')marker_=key-'0';}
    void reset(){cutaway_=0;marker_=0;}
private:
    InteriorProps props_;GLuint ground_=0,upper_=0,shell_=0,roof_=0;
    float sx_=1,sz_=1;int cutaway_=0,marker_=0;std::vector<Pane> panes_;
    static constexpr float kLower=.20f,kUpper=5.0f;
    static std::array<glm::vec3,9> waypoints(){return {{{-18,5,32},{-26,5,28},{-45,5,9},{10,5,-23},{49,5,-16},{-24,.2f,-22},{29,.2f,2},{31,.2f,31},{0,14,0}}};}
    template<typename F> void buildList(GLuint& id,F fn){id=glGenLists(1);glNewList(id,GL_COMPILE);fn();glEndList();}
    template<typename F> static void at(float x,float y,float z,float yaw,F fn){MatrixScope m;glTranslatef(x,y,z);glRotatef(yaw,0,1,0);fn();}
    void board(const std::string& a,const std::string& b,float x,float y,float z,float w=8,float yaw=0)const{props_.signAt(a,b,x,y,z,w,yaw);}
    static void floorTile(float y,float x,float z,float w,float d) {
        color(.31f,.35f,.35f);box(x,y-.12f,z,w,.24f,d);
    }
    static void floorGrid(float y,float x0,float x1,float z0,float z1) {
        color(.23f,.28f,.29f);glNormal3f(0,1,0);glBegin(GL_QUADS);
        for(float x=x0;x<=x1;x+=4){glVertex3f(x,y,z0);glVertex3f(x+.025f,y,z0);glVertex3f(x+.025f,y,z1);glVertex3f(x,y,z1);}
        for(float z=z0;z<=z1;z+=4){glVertex3f(x0,y,z);glVertex3f(x1,y,z);glVertex3f(x1,y,z+.025f);glVertex3f(x0,y,z+.025f);}
        glEnd();
    }
    static void arrow(float x,float y,float z,float yaw,float scale=1) {
        at(x,y,z,yaw,[=]{color(.88f,.68f,.22f);box(0,0,0,.16f,.025f,1.8f*scale);
            glNormal3f(0,1,0);glBegin(GL_TRIANGLES);glVertex3f(0,.02f,-1.7f*scale);glVertex3f(-.65f,.02f,-.6f*scale);glVertex3f(.65f,.02f,-.6f*scale);glEnd();});
    }
    static void stairs(float x,float z,bool backwards=false) {
        for(int i=0;i<12;++i) {
            float h=(i+1)*.4f;
            color(.59f,.64f,.63f);box(x,kLower+h/2,z+(backwards?1:-1)*i*.9f,6,h,.9f);
            color(.91f,.77f,.30f);box(x,kLower+h+.015f,z+(backwards?1:-1)*i*.9f,6,.025f,.08f);
        }
        // Sloping handrails use a compound transform around their own centres.
        for(int s:{-1,1})at(x+s*3.1f,kLower+3.3f,z+(backwards?1:-1)*4.95f,0,[=]{
            glRotatef(backwards?-25.9f:25.9f,1,0,0);color(.22f,.32f,.36f);box(0,0,0,.10f,.10f,11);});
    }
    void architecture() const {
        color(.38f,.48f,.38f);box(0,-.065f,0,160,.10f,100);
        floorTile(kLower,0,4,120,68);floorGrid(kLower+.012f,-60,60,-30,38);
        // Stone skirting, full side walls and deliberate glazed curtain-wall bays.
        color(.82f,.83f,.78f);box(60,6,4,.32f,12,68);
        for(auto q:std::array<glm::vec2,2>{{{-30,31.5f},{34.5f,38}}})box(-60,6,(q.x+q.y)/2,.32f,12,q.y-q.x);
        box(-60,3.9f,33,.32f,2.2f,3);box(-60,9.9f,33,.32f,4.2f,3);
        // Two 1:12.5 flights return to the PUBLIC check-in hall, before controls.
        color(.55f,.61f,.59f);
        at(-64,1.34f,18,0,[]{glRotatef(4.574f,1,0,0);box(0,0,0,3.2f,.12f,30.2f);});
        at(-71,3.74f,18,0,[]{glRotatef(-4.574f,1,0,0);box(0,0,0,3.2f,.12f,30.2f);});
        floorTile(kLower,-61.75f,33,4.5f,3);floorTile(2.6f,-67.5f,3,10.2f,3);floorTile(kUpper,-65.5f,33,14,3);
        for(int side:{-1,1}){
            color(.31f,.43f,.46f);
            at(-64+side*1.65f,2.3f,18,0,[]{glRotatef(4.574f,1,0,0);box(0,0,0,.08f,.08f,30.2f);});
            at(-71+side*1.65f,4.7f,18,0,[]{glRotatef(-4.574f,1,0,0);box(0,0,0,.08f,.08f,30.2f);});
            for(int i=0;i<4;++i){box(-64+side*1.65f,.65f+i*.8f,33-i*10,.08f,.9f,.08f);box(-71+side*1.65f,3.05f+i*.8f,3+i*10,.08f,.9f,.08f);}
        }
        board("ACCESSIBLE RAMP","STEP-FREE DEPARTURES",-61.8f,2.8f,34.7f,7);
        board("ACCESSIBLE EXIT","STEP-FREE PUBLIC HALL",-56,7.6f,34,7);
        for(int side:{-1,1})for(float z:{-26.0f,-8.0f,10.0f,34.0f}) {
            color(.63f,.68f,.67f);box(side*58.0f,6,z,.62f,12,.62f);
            color(.29f,.39f,.42f);box(side*58.0f,.45f,z,.85f,.9f,.85f);
        }
        for(float x:{-20.0f,20.0f})for(float z:{-26.0f,34.0f}){color(.66f,.70f,.68f);box(x,6,z,.65f,12,.65f);}
        for(int i=0;i<=15;++i)for(float z:{-30.0f,38.0f}) {
            float x=-60+i*8;bool doorway=false;
            if(z<0){for(float gx:{-48.0f,-24.0f,0.0f,50.0f})if(std::abs(x-gx)<1.5f)doorway=true;}
            else doorway=std::abs(x)<3.6f || std::abs(x-32)<3.6f;
            color(.46f,.56f,.58f);
            if(!doorway)box(x,2.2f,z,.12f,4.4f,.18f);
            box(x,8.5f,z,.12f,6.6f,.18f);
        }
        for(float z:{-30.0f,38.0f}){color(.58f,.65f,.64f);box(0,4.7f,z,120,1,.24f);box(0,11.9f,z,120,.25f,.24f);}
        // Public stair and a separate secured descent to the boarding lounge.
        stairs(-48,27.5f);stairs(-56,-25,true);
        board("DEPARTURES / CHECK-IN","STAIRS AND ELEVATORS",-48,3.7f,29,13);
        board("GATES A01 A02 A03","DOWN TO BOARDING",-53,8.0f,-10,12);
        for(float y:{kLower,kUpper}) {
            color(.57f,.64f,.65f);box(-37,y+1.5f,28,4,3,3);
            color(.16f,.28f,.33f);box(-37,y+1.45f,29.55f,2.2f,2.8f,.05f);
            board("LIFT","ACCESSIBLE",-37,y+3.15f,29.7f,4);
            color(.89f,.70f,.24f);box(-34.6f,y+.9f,29,.14f,.3f,.06f);
        }
        // Stationary escalator parallel to stairs, with visibly distinct steps.
        for(int i=0;i<12;++i){color(.17f,.28f,.31f);box(-42.5f,kLower+.2f+i*.4f,27.5f-i*.9f,1.8f,.4f,.9f);}
        for(int s:{-1,1})at(-42.5f+s*1.05f,3.4f,22.55f,0,[]{glRotatef(25.9f,1,0,0);color(.10f,.19f,.22f);box(0,0,0,.13f,.13f,11);});
        // Sliding glass entrance leaves are parked open, never across the doorway.
        for(float x:{-4.7f,4.7f,27.3f,36.7f}){color(.18f,.38f,.44f);box(x,1.75f,38,2.1f,3.1f,.10f);}
        board("AP INTERNATIONAL AIRPORT","DEPARTURES LEFT / ARRIVALS RIGHT",0,4.0f,38.25f,18);
        floorTile(.08f,0,43,12,10);floorTile(.08f,16,41,32,4);
        color(.28f,.37f,.40f);box(20,.035f,46,60,.07f,5);
        for(int i=0;i<7;++i){color(.93f,.89f,.72f);box(i*8,.08f,46,3,.02f,.12f);}
        // Apron and three aircraft are visible from the glazed rear wall.
        color(.46f,.53f,.52f);box(-16,.025f,-40,92,.05f,19);
        for(float x:{-40.0f,-16.0f,8.0f}) {
            color(.94f,.75f,.23f);box(x,.07f,-41,.12f,.025f,17);
            at(x,2.35f,-41,0,[]{glScalef(.78f,.78f,.78f);outsideAircraft();});
        }
    }
    void roof() const {
        color(.80f,.82f,.78f);box(-40,12.15f,4,40,.25f,68);box(40,12.15f,4,40,.25f,68);
        // Central open skylight strip; cross beams remain visible from the halls.
        for(float z:{-27.0f,-14.0f,-1.0f,12.0f,25.0f,37.0f}) {
            color(.37f,.46f,.49f);box(0,11.7f,z,119,.22f,.3f);
            for(int i=0;i<10;++i)at(-54+i*12,11.3f,z,0,[i]{glRotatef(i%2?12.0f:-12.0f,0,0,1);box(0,0,0,12.3f,.12f,.12f);});
        }
        glPushAttrib(GL_LIGHTING_BIT|GL_CURRENT_BIT);
        const GLfloat glow[]={.45f,.43f,.33f,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,glow);
        color(.90f,.91f,.77f);for(float x:{-45.0f,-15.0f,15.0f,45.0f})for(float z:{-22.0f,0.0f,22.0f})box(x,11.5f,z,8,.08f,.24f);
        glPopAttrib();
    }
    void groundFloor() const {
        glPushAttrib(GL_LIGHTING_BIT|GL_CURRENT_BIT);
        const GLfloat ceilingGlow[]={.42f,.42f,.34f,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,ceilingGlow);
        color(.79f,.82f,.75f);
        for(float x:{-30.0f,0.0f,30.0f,52.0f})for(float z:{-24.0f,-4.0f,24.0f,34.0f})box(x,4.7f,z,5,.08f,.18f);
        glPopAttrib();
        // Public main hall: information, boards, bank facilities and meeting point.
        at(-3,kLower,29,0,[&]{props_.desk("INFORMATION","AP AIRPORT",5);});
        board("ARRIVALS / DEPARTURES","AP101 12:40 / AP208 13:15",-5,3.8f,24,14);
        board("CHECK-IN / BAG DROP","UPSTAIRS - FOLLOW GOLD LINE",-22,3.3f,33,13);
        board("TAXI / BUS / PARKING","GROUND TRANSPORT EXIT",32,3.4f,37.8f,16,180);
        for(int i=0;i<3;++i)at(-25+i*5,kLower,33,0,[&]{InteriorProps::chair();});
        for(int i=0;i<3;++i)at(-13+i*2,kLower,34,0,[&]{InteriorProps::person(i,true);});
        for(int i=0;i<3;++i)at(-54+i*3,kLower,34,0,[&]{kiosk(i==0?"ATM":i==1?"EXCHANGE":"CAR RENTAL");});
        at(45,kLower,29,0,[&]{props_.desk("CAR RENTAL","HOTEL / TRANSPORT",6);});
        at(50,kLower,34,0,[&]{props_.desk("CAFE","COFFEE / BAKERY",5);});
        at(-25,kLower,25,0,[&]{props_.desk("CAFE","COFFEE AND PASTRIES",5);});
        board("MEETING POINT","WELCOME TO AP",22,3.0f,32,9);
        for(int i=0;i<3;++i)at(16+i*3,kLower,31,180,[i]{InteriorProps::person(i);});
        for(float x:{-56.0f,56.0f}) {at(x,kLower,21,0,[]{InteriorProps::plant();});board("RESTROOMS","ACCESSIBLE WC",x,2.5f,22,6);}
        for(int i=0;i<4;++i)at(38+i*1.2f,kLower,34,0,[]{InteriorProps::trolley();});
        for(float z:{-15.0f,15.0f}) {
            auto spans=z<0?std::array<glm::vec2,3>{{{7,40},{44,51},{55,60}}}:std::array<glm::vec2,3>{{{7,26},{32,46},{52,60}}};
            for(auto q:spans){color(.56f,.64f,.64f);box((q.x+q.y)/2,1.65f,z,q.y-q.x,3.3f,.16f);}
        }
        // Lower east arrivals flow: passport -> reclaim -> customs -> public hall.
        board("ARRIVAL PASSPORT CONTROL","ALL PASSPORTS / CITIZENS",46,3.3f,-18,19);
        for(float x:{42.0f,53.0f})at(x,kLower,-22,180,[&]{passportBooth();});
        at(46,kLower,-28,0,[]{InteriorProps::person(1,true);});
        board("BAGGAGE RECLAIM","CAROUSELS 01 AND 02",30,3.3f,10,19);
        at(20,kLower,-2,0,[&]{carousel("01","AP101 / TEHRAN");});
        at(44,kLower,-2,0,[&]{carousel("02","AP208 / ISTANBUL");});
        for(int i=0;i<4;++i)at(11+i*11,kLower,6,180,[i]{InteriorProps::person(i,true);});
        at(55,kLower,8,0,[&]{props_.desk("BAGGAGE SERVICES","LOST / OVERSIZED",7);});
        at(56,kLower,12,0,[&]{props_.desk("CUSTOMS","INSPECTION",3);});
        // Two separate customs channels, with real openings in the boundary wall.
        color(.17f,.44f,.33f);box(22,1.6f,15,6,3.2f,.24f);
        color(.63f,.23f,.21f);box(43,1.6f,15,6,3.2f,.24f);
        board("NOTHING TO DECLARE","GREEN CHANNEL",29,3.3f,15,13);
        board("GOODS TO DECLARE","RED CHANNEL",49,3.3f,15,12);
        color(.78f,.80f,.74f);box(7,2.2f,0,.22f,4.4f,31);
        color(.64f,.69f,.67f);box(-26.5f,2.2f,-11,67,4.4f,.22f);
        board("SECURED BOARDING AREA","USE DEPARTURES UPSTAIRS",-18,2.5f,-10.8f,24);
        // Secure boarding hall on lower west side, reached from departures only.
        for(int i=0;i<3;++i) {
            float x=-48+i*24;const std::string gate="A0"+std::to_string(i+1);
            at(x,kLower,-25,0,[&]{props_.desk("GATE "+gate,"AP10"+std::to_string(i+1)+" / BOARDING",4);});
            for(int row=0;row<2;++row)for(int j=0;j<4;++j)at(x-3+j*1.1f,kLower,-19+row*2.2f,180,[]{InteriorProps::chair();});
            at(x+4,kLower,-18,0,[&]{color(.51f,.59f,.59f);box(0,.6f,0,.12f,1.2f,.12f);box(0,1.2f,0,.8f,.08f,.5f);props_.signAt("USB / WI-FI","CHARGING",0,1.6f,0,2.6f);});
            at(x+3,kLower,-23,0,[]{InteriorProps::queue(3,1.5f);});
            at(x-2,kLower,-21,0,[i]{InteriorProps::person(i,true);});
            board(gate+" / PRIORITY","STANDARD BOARDING",x,3.6f,-27,11);
            // Seven low steps connect the gate floor to the aircraft bridge.
            for(int step=0;step<7;++step) {
                float h=.2f+(step+1)*1.45f/7;
                color(.66f,.71f,.69f);box(x,h/2,-28-step*.5f,2.4f,h,.5f);
            }
            color(.51f,.62f,.64f);box(x,1.55f,-33.7f,2.4f,.20f,5.4f);
            box(x+3.3f,1.55f,-36.3f,6.6f,.20f,2.4f);
            for(int s:{-1,1}){color(.74f,.79f,.76f);box(x+s*1.25f,2.55f,-33.7f,.08f,2,5.4f);}
            color(.18f,.35f,.41f);box(x,3.65f,-33.7f,2.7f,.16f,5.6f);
        }
        for(float z:{-24.0f,-12.0f,0.0f,12.0f,24.0f})arrow(45,kLower+.03f,z,180);
        for(float z:{32.0f,24.0f})arrow(-44,kLower+.03f,z,0);
        for(int i=0;i<2;++i)at(-20+i*5,kLower,23,0,[]{InteriorProps::table();InteriorProps::chair();});
        at(10,kLower,32,0,[]{glScalef(.7f,.7f,.7f);InteriorProps::person(1,true);});
        at(12,kLower,32,0,[]{InteriorProps::person(2,true);});
        board("WHEELCHAIR SPACE","ACCESSIBLE ROUTE",5,2.5f,34,6);
        board("EXIT / TAXI / BUS","PARKING / AIRPORT TRAIN",32,2.5f,36,15);
        for(float x:{-57.0f,57.0f})at(x,kLower,17,0,[]{fireEquipment();});
        at(0,3.2f,25,0,[]{clockFace();});
        // Everyday facilities around the public flow.
        at(7,kLower,31,0,[]{InteriorProps::bin();});at(8,kLower,31,0,[]{InteriorProps::bin(1);});
        at(-31,kLower,20,0,[]{cleaningCart();});
    }
    void upperFloor() const {
        // Four slabs leave genuine holes for the two stair flights.
        floorTile(kUpper,-56,11.65f,8,52.7f);floorTile(kUpper,-56,-28,8,4);
        floorTile(kUpper,-46.25f,-6.4f,11.5f,47.2f);floorTile(kUpper,-46.25f,34.5f,11.5f,7);
        floorTile(kUpper,9.75f,4,100.5f,68);
        floorGrid(kUpper+.012f,-40.5f,60,-30,38);
        // Check-in: six counter stations, two banks, three service classes.
        for(int row=0;row<2;++row)for(int col=0;col<3;++col) {
            float x=-27+col*12,z=26-row*11;int n=row*3+col+1;
            at(x,kUpper,z,0,[&,n]{checkIn(n);});
            at(x,kUpper,z+5,0,[]{InteriorProps::queue(5,3);});
            if(col<2)at(x+.5f,kUpper,z+4,0,[col]{InteriorProps::person(col,true);});
        }
        board("CHECK-IN / BAG DROP","ECONOMY / BUSINESS / PRIORITY",-10,9,33,26);
        for(int i=0;i<3;++i)at(-56+i*3,kUpper,34,0,[&]{kiosk("SELF-SERVICE CHECK-IN");});
        at(16,kUpper,26,0,[&]{checkIn(7,true);});at(16,kUpper,15,0,[&]{checkIn(8,true);});
        at(43,kUpper,29,0,[&]{props_.desk("OVERSIZED BAGGAGE","SPECIAL ASSISTANCE",10);});
        // Controls are distinct boundaries; openings match the collider geometry.
        controlWall(5);controlWall(-8);
        board("SECURITY SCREENING","BOARDING PASS REQUIRED",-40,8.5f,7,24);
        at(-45,kUpper,2,0,[&]{securityLane();});at(-33,kUpper,2,0,[&]{securityLane();});
        board("DEPARTURE PASSPORT CONTROL","ALL PASSPORTS / E-GATES",-37,8.5f,-6,26);
        at(-45,kUpper,-10,0,[&]{passportBooth();});at(-33,kUpper,-10,0,[&]{passportBooth();});
        // Airside retail, food, and lounge all follow passport control.
        at(-44,kUpper,-18,0,[&]{shop("DUTY FREE","PERFUME / COSMETICS",0);});
        at(-23,kUpper,-18,0,[&]{shop("TRAVEL SHOP","ELECTRONICS / GIFTS",1);});
        for(int i=0;i<4;++i)at(4+i*9,kUpper,-13,0,[&,i]{foodCounter(i);});
        for(int i=0;i<6;++i)at(7+(i%3)*9,kUpper,-20-(i/3)*4,0,[&]{
            InteriorProps::table();at(-1.1f,0,0,90,[]{InteriorProps::chair();});at(1.1f,0,0,-90,[]{InteriorProps::chair();});
        });
        board("FOOD COURT","COFFEE / BAKERY / WORLD FOOD",18,9,-11,27);
        at(49,kUpper,-18,0,[&]{cip();});
        board("CIP LOUNGE","RECEPTION / BUSINESS / SHOWER",49,8.3f,-11,20);
        // Wayfinding in the public and secured circulation corridors.
        for(float z:{32.0f,20.0f,10.0f,-2.0f,-16.0f})arrow(-39,kUpper+.03f,z,0);
        for(float x:{-48.0f,-32.0f,-16.0f,0.0f,16.0f,32.0f,48.0f})arrow(x,kUpper+.03f,-27,90);
        color(.12f,.31f,.45f);box(-50,kUpper+.025f,-19,.6f,.025f,14);box(-53,kUpper+.025f,-12,6,.025f,.6f);
        arrow(-50,kUpper+.06f,-14,180);arrow(-53,kUpper+.06f,-12,90);
        board("BOARDING GATES A01 A02 A03","FOLLOW BLUE AISLE TO STAIRS",-32,8.7f,-25,28);
        at(0,kUpper,-28,0,[]{InteriorProps::person(2,true);});
        at(34,kUpper,-23,0,[]{InteriorProps::person(1);});
        for(float x:{-58.0f,37.0f,58.0f})at(x,kUpper,-27,0,[]{InteriorProps::plant();});
        // Tactile guide stays in the circulation lane, clear of counter queues.
        color(.83f,.67f,.31f);for(int i=0;i<18;++i)box(-39,kUpper+.025f,33-i*3,.55f,.025f,1.8f);
        board("RESTROOMS / FAMILY ROOM","ACCESSIBLE",52,8,8,12);
    }
    void checkIn(int n,bool automatic=false) const {
        props_.desk(automatic?"AUTOMATED BAG DROP":"AP AIR / CHECK-IN "+std::to_string(n),n<4?"ECONOMY":n<7?"BUSINESS / PRIORITY":"SCAN YOUR BAG",5);
        color(.16f,.25f,.28f);box(3.2f,.65f,-.1f,1.1f,.35f,3.7f);
        color(.08f,.14f,.17f);box(3.2f,.85f,-.1f,.95f,.07f,3.7f);
        color(.60f,.67f,.66f);box(3.2f,.75f,1.4f,1.2f,.12f,.8f);
        at(3.2f,.89f,0,0,[]{InteriorProps::bag(.24f,.34f,.43f);});
        at(0,0,-1.3f,180,[]{InteriorProps::person(0);});
    }
    void kiosk(const std::string& title) const {
        color(.69f,.75f,.72f);box(0,.75f,0,.65f,1.5f,.6f);
        at(0,1.2f,0,0,[&]{glRotatef(-12,1,0,0);props_.board(title,"TOUCH TO START",1.6f,.7f);});
        color(.10f,.22f,.27f);box(0,.9f,.35f,.4f,.06f,.07f);
    }
    void securityLane() const {
        color(.60f,.66f,.64f);box(-.85f,1.15f,0,.18f,2.3f,.5f);box(.85f,1.15f,0,.18f,2.3f,.5f);box(0,2.35f,0,1.9f,.2f,.5f);
        color(.15f,.28f,.33f);box(2.6f,.65f,0,1.3f,.35f,4.2f);box(2.6f,1.35f,-.7f,1.5f,1.3f,1.6f);
        color(.04f,.08f,.10f);box(2.6f,1.25f,.13f,1.1f,.75f,.04f);
        color(.73f,.77f,.73f);for(int i=0;i<3;++i)box(2.6f,.88f,.7f+i*.6f,.7f,.08f,.48f);
        at(-2,0,-1.5f,180,[]{InteriorProps::person(0);});
        at(0,0,3,0,[]{InteriorProps::queue(3,2);});
        at(-2,0,2,0,[]{InteriorProps::person(2,true);});
        at(3.7f,0,-2.5f,0,[&]{props_.desk("INSPECTION","SECURITY",2);});
        at(-1.7f,0,-3,0,[]{InteriorProps::chair();});
    }
    void passportBooth() const {
        at(-1.65f,0,0,0,[&]{props_.desk("PASSPORT","DOCUMENT READER",1.8f);});
        at(-1.65f,0,-1.1f,180,[]{InteriorProps::person(0);});
        color(.62f,.70f,.68f);box(.90f,.65f,-1.5f,.25f,1.3f,1.2f);box(-.90f,.65f,-1.5f,.25f,1.3f,1.2f);
        color(.16f,.38f,.43f);box(.90f,1.5f,-1.0f,.3f,.35f,.3f);
    }
    void controlWall(float z) const {
        for(auto segment:std::array<glm::vec2,3>{{{-60,-47},{-43,-35},{-31,60}}}) {
            color(.68f,.73f,.72f);box((segment.x+segment.y)/2,kUpper+.5f,z,segment.y-segment.x,1,.20f);
            color(.48f,.59f,.60f);box((segment.x+segment.y)/2,kUpper+3.3f,z,segment.y-segment.x,.12f,.20f);
        }
    }
    void shop(const std::string& title,const std::string& detail,int style) const {
        color(.56f,.40f,.26f);box(0,.07f,0,14,.12f,8);
        board(title,detail,0,3.0f,3.5f,14);
        for(int row=0;row<2;++row)for(int j=0;j<3;++j) {
            float x=-4.5f+j*4.5f,z=-2.4f+row*3.3f;
            color(.74f,.75f,.66f);box(x,.6f,z,2.4f,1.2f,.6f);
            color(.23f,.30f,.31f);box(x,1.25f,z,2.5f,.08f,.8f);
            for(int k=0;k<4;++k){color(.3f+k*.13f,.25f+style*.15f,.38f);box(x-.8f+k*.5f,1.48f,z,.3f,.38f,.25f);}
        }
        at(4,0,2,0,[&]{props_.desk("PAY HERE","CHECKOUT",2);});
        at(-2,0,2,0,[]{InteriorProps::person(2);});
    }
    void foodCounter(int type) const {
        const std::string titles[]={"COFFEE","BAKERY","FAST FOOD","WORLD FOOD"};
        props_.desk(titles[type],type==0?"ESPRESSO / TEA":type==1?"BREAD / CAKES":"ORDER / PICKUP",6);
        color(.43f,.30f,.20f);box(0,2.8f,-.5f,6,.2f,2.3f);
        for(int i=0;i<3;++i){color(.83f,.65f,.38f);box(-1.7f+i*1.6f,1.4f,.15f,.7f,.3f,.45f);}
        at(0,0,-1.3f,180,[]{InteriorProps::person(0);});
        if(type==3){at(3.6f,0,1,0,[]{InteriorProps::bin();});at(3.6f,0,-.2f,0,[]{InteriorProps::bin(1);});}
    }
    void cip() const {
        color(.32f,.27f,.21f);box(0,.03f,0,19,.06f,15);
        at(-5.7f,0,5,0,[&]{props_.desk("CIP RECEPTION","WELCOME",4);});
        for(int i=0;i<4;++i)at(-5+i*3,0,0,0,[]{InteriorProps::chair(true);});
        at(-1,0,2,0,[]{InteriorProps::table();});
        color(.48f,.40f,.31f);box(-4,.48f,2.5f,2.4f,.24f,.85f);box(-4,.95f,2.1f,2.4f,.85f,.16f);
        color(.31f,.29f,.26f);box(-4,.20f,2.5f,2.1f,.4f,.6f);
        at(5,0,-4,0,[&]{props_.desk("BUFFET","DRINKS / SNACKS",7);});
        for(int i=0;i<2;++i)at(-5+i*5,0,-5,0,[&]{props_.desk("BUSINESS","WI-FI / CHARGING",3);});
        board("FLIGHTS","AP101 ON TIME / AP208 BOARDING",0,3.5f,-6.8f,15);
        board("MEETING / SHOWER / WC","PRIVATE SUITES",5.0f,2.6f,5.5f,9);
        color(.63f,.57f,.47f);box(8.0f,1.4f,2.8f,.16f,2.8f,8);
        at(5,0,-.2f,0,[]{InteriorProps::person(3);});
        at(5,0,3,0,[]{InteriorProps::table();});
        at(3.8f,0,3,90,[]{InteriorProps::chair(true);});at(6.2f,0,3,-90,[]{InteriorProps::chair(true);});
        for(int i=0;i<2;++i)at(7.88f,1.1f,1+i*3.6f,-90,[&,i]{
            color(.36f,.40f,.38f);box(0,0,0,1.25f,2.2f,.08f);
            props_.signAt(i==0?"WC":"SHOWER","PRIVATE",0,1.2f,.08f,2);
        });
        at(-8,0,-5,0,[]{InteriorProps::plant();});
        for(int i=0;i<3;++i){color(.91f,.75f,.39f);box(-5+i*3,1.8f,-.7f,.08f,.8f,.08f);box(-5+i*3,2.2f,-.7f,.35f,.08f,.35f);}
    }
    void carousel(const std::string& number,const std::string& flight) const {
        // Authored racetrack belt: straight sides and semicircular ends.
        constexpr int n=32;
        color(.10f,.16f,.18f);glBegin(GL_QUAD_STRIP);
        for(int i=0;i<=n;++i) {float a=2*kPi*i/n,shift=std::cos(a)>=0?4.5f:-4.5f;
            glNormal3f(std::cos(a),0,std::sin(a));
            glVertex3f(shift+2.7f*std::cos(a),0,2.7f*std::sin(a));
            glVertex3f(shift+2.7f*std::cos(a),.75f,2.7f*std::sin(a));
        }glEnd();
        glNormal3f(0,1,0);glBegin(GL_QUAD_STRIP);
        for(int i=0;i<=n;++i) {
            float a=2*kPi*i/n;
            float shift=std::cos(a)>=0?4.5f:-4.5f;
            for(float radius:{1.8f,2.7f})glVertex3f(shift+radius*std::cos(a),.76f,radius*std::sin(a));
        }
        glEnd();
        color(.61f,.69f,.68f);box(0,.85f,0,8,.8f,2.8f);
        for(int i=0;i<6;++i) {
            float a=2*kPi*i/6,shift=std::cos(a)>=0?4.5f:-4.5f;
            at(shift+2.25f*std::cos(a),.80f,2.25f*std::sin(a),i*60.0f,[i]{InteriorProps::bag(.2f+.1f*i,.29f,.41f);});
        }
        board("CAROUSEL "+number,flight,0,2.7f,0,12);
    }
    static void fireEquipment() {
        color(.65f,.14f,.11f);shapes::cylinder(.13f,.65f,8);
        color(.16f,.22f,.22f);box(0,.7f,0,.25f,.08f,.14f);box(.17f,.42f,0,.06f,.48f,.06f);
    }
    static void clockFace() {
        MatrixScope m;glRotatef(90,1,0,0);color(.81f,.83f,.75f);shapes::disk(.6f,24);
        glRotatef(-90,1,0,0);color(.04f,.13f,.17f);box(0,.16f,.015f,.045f,.32f,.02f);box(.14f,0,.02f,.28f,.045f,.02f);
    }
    static void cleaningCart() {
        color(.32f,.55f,.49f);box(0,.55f,0,.65f,1.1f,.8f);
        color(.68f,.70f,.59f);box(.5f,1.0f,0,.08f,2,.08f);box(.5f,.10f,0,.8f,.16f,.35f);
    }
    static void outsideAircraft() {
        color(.87f,.89f,.84f);{MatrixScope m;glScalef(1.6f,1.6f,11);shapes::sphere(1,12,8);}
        for(int s:{-1,1})at(0,0,0,0,[=]{glScalef(static_cast<float>(s),1,1);color(.67f,.76f,.76f);wing();
            at(4,-.85f,-1.2f,0,[]{glRotatef(90,1,0,0);color(.17f,.30f,.35f);shapes::cylinder(.65f,2.2f,10);});
            color(.04f,.18f,.23f);for(int i=0;i<8;++i)box(1.52f,.3f,-6+i*1.65f,.05f,.28f,.30f);});
        color(.93f,.65f,.22f);at(0,1.1f,-8,0,[]{glRotatef(90,0,0,1);glScalef(.5f,1,.65f);wing();});
        color(.11f,.17f,.19f);for(int s:{-1,1})box(s*1.25f,-2.0f,-2,.4f,1.8f,.6f);
        box(0,-2.1f,6,.3f,1.6f,.3f);
    }
    void lighting() const {
        const GLfloat spec[]={.06f,.07f,.07f,1};glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,spec);glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,48);
        const GLfloat diffuse[]={.22f,.23f,.22f,1},ambient[]={.025f,.025f,.025f,1};
        const GLfloat positions[4][4]={{-25,10,20,1},{25,10,-12,1},{0,3.9f,28,1},{30,3.9f,-3,1}};
        for(int i=0;i<4;++i){GLenum light=GL_LIGHT1+i;glEnable(light);glLightfv(light,GL_POSITION,positions[i]);glLightfv(light,GL_DIFFUSE,diffuse);glLightfv(light,GL_AMBIENT,ambient);glLightf(light,GL_CONSTANT_ATTENUATION,1);glLightf(light,GL_LINEAR_ATTENUATION,.025f);}
    }
    void createPanes() {
        for(int i=0;i<15;++i) {
            float x=-56+i*8;
            if(std::abs(x)>6 && std::abs(x-32)>6)panes_.push_back({{x,2,38},7.7f,3.6f,0,false,0});
            bool door=false;for(float gx:{-48.0f,-24.0f,0.0f,50.0f})if(std::abs(x-gx)<5)door=true;
            if(!door)panes_.push_back({{x,2,-30},7.7f,3.6f,0,false,0});
            panes_.push_back({{x,8.5f,-30},7.7f,6.5f,0,false,1});
            panes_.push_back({{x,8.5f,38},7.7f,6.5f,0,false,1});
        }
        for(float z:{5.0f,-8.0f})for(auto q:std::array<glm::vec2,3>{{{-60,-47},{-43,-35},{-31,60}}})
            panes_.push_back({{(q.x+q.y)/2,7.1f,z},q.y-q.x,2.2f,0,false,1});
        panes_.push_back({{40,6.7f,-19},12,3.1f,90,false,1});
        panes_.push_back({{49,6.7f,-25.5f},18,3.1f,0,false,1});
        panes_.push_back({{0,12.1f,4},40,68,0,true,2});
    }
    void glass(glm::vec3 camera) const {
        std::vector<Pane> sorted=panes_;
        std::sort(sorted.begin(),sorted.end(),[&](const Pane& a,const Pane& b){return glm::length(a.center-camera)>glm::length(b.center-camera);});
        glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);glDisable(GL_TEXTURE_2D);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_FALSE);
        for(const auto& pane:sorted) {
            if((cutaway_!=0&&pane.level==2)||(cutaway_==2&&pane.level==1))continue;
            MatrixScope m;glTranslatef(pane.center.x,pane.center.y,pane.center.z);glRotatef(pane.yaw,0,1,0);
            glColor4f(.32f,.63f,.70f,.14f);glBegin(GL_QUADS);
            if(pane.horizontal){glVertex3f(-pane.w/2,0,-pane.h/2);glVertex3f(-pane.w/2,0,pane.h/2);glVertex3f(pane.w/2,0,pane.h/2);glVertex3f(pane.w/2,0,-pane.h/2);}
            else {glVertex3f(-pane.w/2,-pane.h/2,0);glVertex3f(pane.w/2,-pane.h/2,0);glVertex3f(pane.w/2,pane.h/2,0);glVertex3f(-pane.w/2,pane.h/2,0);}
            glEnd();
        }
        glPopAttrib();
    }
public:
    struct ColliderBox {glm::vec3 minimum,maximum;};
    static std::vector<ColliderBox> collisionLayout(float sx,float sz) {
        std::vector<ColliderBox> result;
        auto solid=[&](float x,float y,float z,float w,float h,float d){result.push_back({{(x-w/2)*sx,y-h/2,(z-d/2)*sz},{(x+w/2)*sx,y+h/2,(z+d/2)*sz}});};
        solid(0,.08f,4,120,.24f,68);
        solid(60,6,4,.32f,12,68);
        for(auto q:std::array<glm::vec2,2>{{{-30,31.5f},{34.5f,38}}})solid(-60,6,(q.x+q.y)/2,.32f,12,q.y-q.x);
        solid(-60,3.9f,33,.32f,2.2f,3);solid(-60,9.9f,33,.32f,4.2f,3);
        for(int i=0;i<60;++i){float rise=(i+.5f)*.04f;
            solid(-64,.14f+rise,32.75f-i*.5f,3.2f,.12f,.5f);
            solid(-71,2.54f+rise,3.25f+i*.5f,3.2f,.12f,.5f);
        }
        solid(-61.75f,.08f,33,4.5f,.24f,3);solid(-67.5f,2.48f,3,10.2f,.24f,3);solid(-65.5f,4.88f,33,14,.24f,3);
        // Upper slabs match the rendered holes exactly.
        solid(-56,4.88f,11.65f,8,.24f,52.7f);solid(-56,4.88f,-28,8,.24f,4);
        solid(-46.25f,4.88f,-6.4f,11.5f,.24f,47.2f);solid(-46.25f,4.88f,34.5f,11.5f,.24f,7);
        solid(9.75f,4.88f,4,100.5f,.24f,68);
        for(int i=0;i<12;++i){float h=(i+1)*.4f;
            solid(-48,kLower+h/2,27.5f-i*.9f,6,h,.9f);
            solid(-42.5f,kLower+h/2,27.5f-i*.9f,1.8f,h,.9f);
            solid(-56,kLower+h/2,-25+i*.9f,6,h,.9f);
        }
        for(float z:{5.0f,-8.0f})for(auto q:std::array<glm::vec2,3>{{{-60,-47},{-43,-35},{-31,60}}})solid((q.x+q.y)/2,6.65f,z,q.y-q.x,3.3f,.20f);
        solid(7,2.2f,0,.22f,4.4f,31);
        solid(-26.5f,2.2f,-11,67,4.4f,.22f);
        for(auto q:std::array<glm::vec2,3>{{{-60,-3.6f},{3.6f,28.4f},{35.6f,60}}})solid((q.x+q.y)/2,2.2f,38,q.y-q.x,4.4f,.14f);
        for(float z:{-15.0f,15.0f}) {
            auto spans=z<0?std::array<glm::vec2,3>{{{7,40},{44,51},{55,60}}}:std::array<glm::vec2,3>{{{7,26},{32,46},{52,60}}};
            for(auto q:spans)solid((q.x+q.y)/2,1.65f,z,q.y-q.x,3.3f,.16f);
        }
        for(int row=0;row<2;++row)for(int col=0;col<3;++col)solid(-27+col*12,kUpper+.60f,26-row*11,5,1.2f,1.1f);
        for(float x:{20.0f,44.0f})solid(x,.65f,-2,14,1.1f,5.4f);
        for(int i=0;i<3;++i){float x=-48+i*24;
            for(int step=0;step<7;++step){float h=.2f+(step+1)*1.45f/7;solid(x,h/2,-28-step*.5f,2.4f,h,.5f);}
            solid(x,1.55f,-33.7f,2.4f,.20f,5.4f);solid(x+3.3f,1.55f,-36.3f,6.6f,.20f,2.4f);
        }
        for(int i=0;i<3;++i)solid(-48+i*24,kLower+.6f,-25,4,1.2f,1.1f);
        // Main door and public apron remain clear for the city gate check.
        return result;
    }
private:
    void colliders(Context& ctx) const {
        for(const auto& box:collisionLayout(sx_,sz_))ctx.addCollider(box.minimum,box.maximum);
    }
};
} // namespace team17
