#pragma once
#include "InteriorProps.h"
namespace team17 {
// One restrained material palette throughout reception, business and private rooms.
class CipDecor {
public:
    static void ceiling(int last){
        glPushAttrib(GL_LIGHTING_BIT|GL_CURRENT_BIT);const GLfloat glow[]={.20f,.18f,.12f,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,glow);
        color(.85f,.80f,.67f);for(int f=0;f<=last;++f)for(float x:{51.0f,62.0f})for(float z:{26.0f,30.0f}){
            float y=4.0f+4*f;face({{x-1.7f,y,z-.06f},{x+1.7f,y,z-.06f},{x+1.7f,y,z+.06f},{x-1.7f,y,z+.06f}});
        }
        glPopAttrib();
    }
    static void ground(const InteriorProps& p){
        rug(54,.313f,31.8f,4.3f,3.8f);
        at(48.4f,.3f,30.5f,[&]{glRotatef(90,0,1,0);desk(p,"","",2.6f,true);});
        color(.42f,.31f,.21f);box(47.25f,1.95f,30.5f,.1f,3.2f,5.5f);
        for(int i=0;i<6;++i){color(.60f,.46f,.29f);box(47.33f,1.95f,28.1f+i*.9f,.08f,3.1f,.08f);}
        p.signAt("CIP RECEPTION","AP PRIVATE LOUNGE",47.42f,2.4f,30.5f,4.3f,90);
        for(float x:{51.5f,58.0f}){
            rug(x,.313f,26.6f,5.5f,4.9f);
            at(x,.3f,25.0f,[]{sofa();});at(x,.3f,28.2f,[]{glRotatef(180,0,1,0);sofa();});
            at(x,.3f,26.6f,[]{table(1.35f,.75f);});
        }
        // Coffee, hot water, refreshments and a covered pastry display.
        color(.73f,.72f,.63f);box(55.7f,.79f,22.3f,6.6f,.98f,.85f);
        color(.39f,.29f,.20f);box(55.7f,1.32f,22.3f,6.8f,.10f,.96f);
        at(53.4f,1.38f,22.2f,[]{color(.17f,.25f,.26f);box(0,.29f,0,.75f,.58f,.55f);color(.57f,.66f,.63f);box(0,.31f,.29f,.5f,.25f,.025f);});
        for(float x:{54.6f,55.0f})at(x,1.39f,22.5f,[]{color(.87f,.86f,.76f);closedCylinder(.10f,.15f,6);});
        color(.73f,.52f,.27f);for(float x:{56.2f,56.7f,57.2f})box(x,1.48f,22.3f,.34f,.20f,.28f);
        p.signAt("CAFE / REFRESHMENTS","COFFEE / TEA / FRESH PASTRIES",55.7f,3.15f,21.0f,7);
        color(.46f,.38f,.27f);box(49.8f,1.0f,21.8f,3.8f,1.4f,.75f);
        p.signAt("LUGGAGE HOLD","RECEPTION ASSISTANCE",49.8f,2.25f,21.4f,4);
        at(48.7f,1.74f,21.8f,[]{glScalef(.8f,.8f,.8f);InteriorProps::bag(.19f,.32f,.39f);});
        for(float z:{28.5f,32.0f})at(64.4f,.3f,z,[]{table(1.2f,.9f);for(int side:{-1,1})at(side*1.15f,0,0,[side]{glRotatef(side*90.0f,0,1,0);chair();});});
        at(66.7f,.3f,26.2f,[]{InteriorProps::plant();});
        at(65.5f,.3f,21.4f,[]{washroom();});
        p.signAt("RESTROOM","PRIVATE / WASHROOM",65.4f,3.15f,25.15f,3.8f);
        at(64.75f,.3f,25,[]{glRotatef(90,0,1,0);color(.43f,.32f,.22f);box(.6f,1.2f,0,1.2f,2.4f,.06f);});
        p.signAt("CIP LOUNGE","RECEPTION / CAFE / PRIVATE SEATING",54,3.28f,33.15f,9,180);
        p.signAt("UPPER FLOORS","BUSINESS / PRIVATE SUITES",44,3.15f,27,5.5f);
        glassCase(56.8f,1.36f,22.3f,2.3f,.55f,.75f);
    }
    // Outside of the CIP: facade bands, entrance frame, canopy, sign and planters.
    static void frontage(const InteriorProps& p,int last=5){
        // A cantilevered entrance canopy and a restrained facade band system.
        color(.36f,.44f,.42f);for(int f=1;f<=last+1;++f)box(54,.12f+4*f,34.13f,28,.12f,.18f);
        color(.64f,.51f,.32f);for(float x:{51.7f,56.3f})box(x,1.75f,34.17f,.10f,2.9f,.12f);
        for(float x:{50.2f,57.8f}){MatrixScope m;glTranslatef(x,3.20f,36);glRotatef(-5,1,0,0);color(.29f,.42f,.42f);box(0,0,0,.10f,.14f,4.0f);}
        p.signAt("AP CIP","PRIVATE LOUNGE",54,3.55f,37.95f,7);
        for(float x:{48.5f,59.5f})at(x,0,36,[]{InteriorProps::plant();});
    }
    static void business(const InteriorProps& p){
        for(float x:{50.5f,54.4f})at(x,4.3f,21.5f,[&]{desk(p,"BUSINESS DESK","WORK / CHARGING / WI-FI",2.8f);at(0,0,1.2f,[]{glRotatef(180,0,1,0);chair();});});
        color(.37f,.46f,.43f);box(52.5f,5.25f,22.0f,.10f,1.6f,3);
        rug(52,4.313f,26.7f,8,3.2f);at(50.5f,4.3f,26.7f,[]{glRotatef(90,0,1,0);sofa();});
        at(54,4.3f,26.7f,[]{glRotatef(-90,0,1,0);sofa();});at(52.25f,4.3f,26.7f,[]{table(1.2f,.75f);});
        // Meeting room, with six seats and a display facing the table.
        at(62.8f,4.3f,24,[&]{table(5,2.1f);for(float x:{-1.7f,0.0f,1.7f})for(int side:{-1,1})at(x,0,side*1.8f,[side]{if(side>0)glRotatef(180,0,1,0);chair();});});
        at(58.15f,5.65f,24,[&]{glRotatef(90,0,1,0);p.board("MEETING / PRESENTATION","AP CIP BUSINESS",4,1.5f);});
        p.signAt("MEETING ROOM","PRIVATE / SIX SEATS",63,7.3f,27.95f,5.5f);
        // Quiet reading / laptop bar along the frontage; monitors face the users.
        color(.42f,.31f,.22f);box(51.7f,5.12f,33.05f,7,.12f,.75f);box(51.7f,4.69f,33.32f,6.8f,.78f,.12f);
        for(float x:{49.4f,51.7f,54.0f})at(x,4.3f,31.8f,[]{chair();});
        p.signAt("QUIET WORK LOUNGE","POWER / WI-FI / READING",51.7f,7.25f,33.4f,7,180);
        for(int side:{-1,1}){color(.24f,.45f,.47f);box(41.1f,5,29.5f+side*1.15f,.2f,1.4f,.18f);color(.20f,.80f,.43f);box(41.1f,5.75f,29.5f+side*1.15f,.22f,.10f,.20f);}
        p.signAt("TERMINAL CONNECTION","CIP PASS / SECURITY CHECK",41,7.2f,29.5f,6,90);
        p.signAt("CIP BUSINESS FLOOR","MEETING / WORK / TERMINAL",56,7.25f,30.7f,8,180);
    }
    static void suites(const InteriorProps& p,int floor=2){
        MatrixScope storey;glTranslatef(0,4.0f*(floor-2),0);
        for(int i=0;i<2;++i){float x=50.5f+i*10.5f;
            rug(x-.2f,8.313f,24.1f,5.6f,5.0f);
            at(x,8.3f,23.1f,[]{glRotatef(90,0,1,0);
                color(.41f,.30f,.22f);box(0,.28f,0,2.0f,.56f,2.5f);box(0,.85f,-1.28f,2.15f,1.15f,.12f);
                color(.88f,.86f,.76f);box(0,.63f,0,1.95f,.2f,2.4f);box(0,.80f,-.70f,1.4f,.14f,.5f);
                color(.24f,.40f,.39f);box(0,.76f,.60f,1.98f,.06f,1.1f);
                color(.56f,.41f,.27f);box(1.42f,.4f,-.9f,.65f,.8f,.65f);
            });
            at(x-2.45f,8.3f,26,[&]{glRotatef(90,0,1,0);desk(p,"","",2.0f);});
            color(.47f,.36f,.26f);box(x-2.9f,9.3f,21.1f,.8f,2,1.2f);
            at(x+5,8.3f,21.25f,[]{washroom();});
            p.signAt("SUITE "+std::to_string(100*(floor+1)+i+1),"PRIVATE ROOM / EN-SUITE",x+1.9f,11.3f,27.85f,4.3f);
            p.signAt("BATHROOM","SHOWER / WC",x+5,10.95f,24.42f,2.7f);
            at(x+4.35f,8.3f,24.3f,[]{glRotatef(90,0,1,0);color(.43f,.32f,.22f);box(.6f,1.2f,0,1.2f,2.4f,.06f);});
            // Bedroom door is fully swung against the partition, clear of its opening.
            at(x+1.0f,8.3f,27.7f,[]{glRotatef(90,0,1,0);color(.42f,.31f,.22f);box(.8f,1.25f,0,1.6f,2.5f,.07f);});
            at(x+5.9f,8.3f,21.2f,[]{
                color(.83f,.84f,.77f);box(0,.04f,0,1.35f,.08f,1.35f);
                color(.51f,.61f,.61f);box(0,1.08f,-.57f,.035f,1.95f,.035f);box(0,2.04f,-.43f,.26f,.035f,.29f);
            });
            glassCase(x+5.9f,8.38f,21.2f,1.35f,2.0f,1.35f);
        }
        p.signAt("PRIVATE SUITES "+std::to_string(100*(floor+1)+1)+"-"+std::to_string(100*(floor+1)+2),"QUIET FLOOR / RECEPTION ASSISTANCE",56.5f,11.25f,33.25f,10,180);
        at(66.5f,8.3f,32.8f,[]{InteriorProps::plant();});
    }
private:
    template<class F>static void at(float x,float y,float z,F fn){MatrixScope m;glTranslatef(x,y,z);fn();}
    static void rug(float x,float y,float z,float w,float d){color(.22f,.35f,.34f);face({{x-w/2,y,z-d/2},{x-w/2,y,z+d/2},{x+w/2,y,z+d/2},{x+w/2,y,z-d/2}});}
    static void sofa(){color(.68f,.67f,.58f);box(0,.46f,0,2.3f,.38f,.85f);box(0,.95f,-.36f,2.3f,.75f,.16f);
        for(int s:{-1,1})box(s*1.10f,.68f,0,.17f,.65f,.85f);
        color(.20f,.35f,.34f);for(int s:{-1,1})box(s*.50f,.70f,-.25f,.50f,.35f,.13f);
        color(.43f,.32f,.21f);box(0,.17f,0,2.05f,.12f,.65f);
    }
    static void chair(){color(.25f,.39f,.39f);box(0,.48f,0,.67f,.19f,.67f);box(0,.96f,-.28f,.67f,.80f,.14f);
        color(.53f,.48f,.38f);box(0,.23f,0,.12f,.46f,.5f);}
    static void table(float w,float d){color(.52f,.38f,.25f);box(0,.76f,0,w,.10f,d);color(.36f,.40f,.38f);box(0,.36f,0,w*.55f,.72f,.12f);}
    static void desk(const InteriorProps& p,const std::string& name,const std::string& detail,float w,bool staffed=false){
        color(.76f,.74f,.65f);box(0,.54f,0,w,1.08f,.85f);color(.43f,.31f,.21f);box(0,1.11f,0,w+.1f,.09f,.95f);
        at(-w*.24f,1.16f,0,[staffed]{if(staffed)glRotatef(180,0,1,0);InteriorProps::monitor();});if(!name.empty())p.signAt(name,detail,0,2.1f,-.1f,w+1);
    }
    static void washroom(){
        color(.85f,.85f,.76f);box(-.8f,.28f,0,.55f,.56f,.75f);box(-.8f,.72f,-.28f,.55f,.75f,.18f);
        color(.51f,.59f,.57f);box(-.8f,.59f,.10f,.44f,.045f,.48f);
        color(.80f,.81f,.74f);box(.9f,.80f,1.2f,.75f,.18f,.55f);color(.37f,.47f,.48f);box(.9f,.90f,1.2f,.42f,.04f,.34f);
        color(.37f,.57f,.60f);face({{.5f,1.2f,.93f},{1.3f,1.2f,.93f},{1.3f,1.95f,.93f},{.5f,1.95f,.93f}});
    }
    static void glassCase(float x,float y,float z,float w,float h,float d){
        GlassScope glass;glColor4f(.36f,.67f,.72f,.15f);
        glBegin(GL_QUADS);for(int s:{-1,1}){float a=x+s*w/2;glVertex3f(a,y,z-d/2);glVertex3f(a,y,z+d/2);glVertex3f(a,y+h,z+d/2);glVertex3f(a,y+h,z-d/2);}
        glVertex3f(x-w/2,y+h,z-d/2);glVertex3f(x+w/2,y+h,z-d/2);glVertex3f(x+w/2,y+h,z+d/2);glVertex3f(x-w/2,y+h,z+d/2);glEnd();
    }
};
} // namespace team17
