#pragma once
#include "InteriorProps.h"
namespace team17 {
// Architecture and furniture share the CIP's stone / oak / deep-teal palette.
// All circulation and security geometry remains in TerminalInterior.
class MainTerminalDecor {
public:
    static void rug(float x,float y,float z,float w,float d){
        color(.31f,.39f,.36f);paint(x,y,z,w,d);color(.57f,.53f,.40f);
        for(int side:{-1,1})paint(x+side*(w/2-.08f),y+.001f,z,.025f,d-.16f);
    }
    static void bench(){
        color(.25f,.39f,.39f);box(0,.49f,0,3.05f,.24f,.76f);box(0,.92f,-.31f,3.05f,.70f,.14f);
        color(.48f,.36f,.24f);for(int side:{-1,1}){box(side*1.47f,.66f,0,.12f,.55f,.80f);box(side*1.1f,.19f,0,.10f,.38f,.55f);}
        color(.68f,.65f,.52f);for(float x:{-.5f,.5f})box(x,.63f,.02f,.025f,.04f,.66f);
    }
    static void chair(){
        color(.25f,.39f,.39f);box(0,.46f,0,.64f,.18f,.62f);box(0,.91f,-.27f,.64f,.82f,.14f);
        color(.53f,.48f,.38f);box(0,.21f,0,.12f,.42f,.48f);
    }
    static void desk(const InteriorProps& p,const std::string& name,const std::string& detail,float w){
        color(.76f,.74f,.65f);box(0,.55f,0,w,1.10f,1.1f);
        color(.43f,.31f,.21f);box(0,1.14f,0,w+.12f,.09f,1.24f);
        color(.25f,.39f,.39f);box(0,.56f,.56f,w-.25f,.76f,.035f);
        at(-w*.25f,1.19f,0,[]{glRotatef(180,0,1,0);InteriorProps::monitor();});   // screen faces the agent
        color(.28f,.36f,.34f);box(w*.26f,1.20f,.2f,.5f,.045f,.38f);
        p.signAt(name,detail,0,1.92f,-.25f,w+1);
    }
    static void checkInBackdrop(const InteriorProps& p){
        // Wood panels sit between the real bag-drop openings, never across them.
        for(int i=0;i<3;++i){float x=-5.f+i*8;
            color(.43f,.32f,.22f);box(x,2.05f,18.94f,3.5f,3.25f,.08f);
            color(.60f,.48f,.31f);for(int j=0;j<5;++j)box(x-1.5f+j*.75f,2.05f,19.0f,.045f,3.15f,.04f);
            color(.25f,.39f,.39f);box(x,.85f,22.12f,3.1f,.78f,.035f);
        }
        p.signAt("AP AIRPORT / CHECK-IN","TICKETS / BAG DROP / ASSISTANCE",-11,3.15f,19.1f,8);
        color(.42f,.31f,.21f);box(-24.15f,2.0f,31.8f,.08f,3.25f,3.8f);
        p.signAt("WELCOME TO AP","INFORMATION",-24.22f,2.95f,31.8f,3.2f,-90);
        // A low stone border distinguishes the staff gallery from the public hall.
        color(.39f,.43f,.38f);paint(-6.5f,.315f,27.55f,26,.12f);
    }
    static void groundSeating(const InteriorProps& p){
        // Low backs below the window sills. Screened-exit aisle at z=32.5 stays open.
        rug(-5.45f,.314f,33.3f,7.0f,1.0f);
        for(float x:{-7.3f,-3.6f})at(x,.3f,33.35f,[]{glRotatef(180,0,1,0);glScalef(.92f,.75f,.90f);bench();});
        color(.49f,.37f,.24f);box(-5.45f,.87f,33.25f,.55f,.13f,.60f);
        p.signAt("CHECK-IN LOUNGE","PLEASE KEEP THE AISLE CLEAR",-5.45f,3.22f,33.25f,7,180);
    }
    static void shopProducts(const InteriorProps& p){
        const glm::vec3 colors[]={{.53f,.42f,.29f},{.28f,.40f,.40f},{.72f,.63f,.45f}};
        for(int row=0;row<3;++row){float x=-13.f+row*6;
            for(int k=0;k<3;++k)for(int side:{-1,1}){
                float z=26.6f+k*1.6f,y=4.3f+.48f+side*.03f;
                color(colors[row].x,colors[row].y,colors[row].z);box(x+side*.22f,y+.17f,z,.28f,.34f,.45f);
                color(.67f,.59f,.42f);box(x+side*.22f,y+.35f,z,.16f,.04f,.18f);
            }
            for(float z:{26.9f,28.7f,30.2f})at(x,5.38f,z,[]{color(.37f,.57f,.55f);closedCylinder(.14f,.30f,6);color(.63f,.51f,.31f);box(0,.34f,0,.12f,.08f,.12f);});
        }
        p.signAt("PERFUME / BEAUTY","CURATED TRAVEL COLLECTION",-13,6.35f,31.2f,4,180);
        p.signAt("GIFTS / TRAVEL","AP DUTY FREE",-1,6.35f,31.2f,4,180);
        // A mounted sales display and stone checkout rug make this a shop, not a kiosk.
        rug(1,4.314f,24,3.1f,2.5f);
        color(.43f,.32f,.22f);box(-15.85f,5.9f,28,.08f,2.9f,7.5f);
        p.signAt("AP DUTY FREE","FRAGRANCE / GIFTS / TRAVEL",-15.74f,6.3f,28,6.5f,90);
    }
    static void foodCourt(const InteriorProps& p,const std::vector<glm::vec2>& tables){
        const char* names[]={"COFFEE HOUSE","ARTISAN BAKERY","WORLD KITCHEN","FRESH / HEALTHY"};
        for(int i=0;i<4;++i){float x=-28.f+i*13;
            at(x,8.3f,18.1f,[&,i]{
                rug(0,.014f,3.1f,8.2f,1.0f);
                color(.76f,.74f,.65f);box(0,.56f,1.5f,8,1.12f,1.1f);
                color(.43f,.31f,.21f);box(0,1.16f,1.5f,8.1f,.09f,1.22f);box(0,1.0f,-2,8,.14f,.9f);
                box(0,1.7f,-3.66f,8,3.2f,.10f);
                color(.25f,.39f,.39f);box(0,.56f,2.07f,7.6f,.83f,.035f);
                color(.64f,.55f,.39f);for(int side:{-1,1})box(side*4,1.5f,0,.12f,3,4);
                p.signAt(names[i],"ORDER / COLLECTION",0,2.8f,-3.55f,7.3f);
                p.signAt(i<2?"ESPRESSO  TEA  PASTRIES":"FRESH MEALS / SALADS","PLEASE ORDER AT THE COUNTER",-2.5f,1.9f,-2.4f,3.2f);
                color(.16f,.25f,.26f);box(-2,1.43f,-2,1.1f,.72f,.7f);
                color(.57f,.65f,.61f);box(-2,1.44f,-1.63f,.80f,.33f,.025f);
                for(float a:{-.2f,.2f})at(-2+a,1.06f,-1.48f,[]{color(.88f,.86f,.76f);closedCylinder(.09f,.14f,6);});
                color(.69f,.49f,.27f);for(float a:{.2f,.7f,1.2f})box(a,1.31f,1.5f,.34f,.20f,.30f);
                at(2.7f,1.22f,1.5f,[]{InteriorProps::monitor();});
            });
        }
        for(auto q:tables)at(q.x,8.3f,q.y,[]{
            rug(0,.014f,0,4.2f,2.0f);
            color(.56f,.48f,.35f);box(0,.76f,0,2.2f,.12f,1.4f);
            color(.36f,.40f,.38f);box(0,.36f,0,.16f,.72f,.70f);
            for(int side:{-1,1})at(side*1.45f,0,0,[side]{glRotatef(side*90.f,0,1,0);chair();});
        });
        // Panoramic window bar occupies a gap between dining groups.
        color(.43f,.31f,.21f);box(-18.5f,9.22f,33.3f,6.1f,.12f,.70f);box(-18.5f,8.74f,33.55f,5.9f,.88f,.10f);
        for(float x:{-20.5f,-18.5f,-16.5f})at(x,8.3f,32.3f,[]{chair();});
        p.signAt("WINDOW BAR / CHARGING","AIRPORT DINING",-18.5f,11.3f,33.55f,6.2f,180);
        p.signAt("AP DINING HALL","COFFEE / BAKERY / WORLD KITCHEN",-7,11.35f,32.9f,11,180);
        p.signAt("DOWN TO BOARDING","GATES A01 A02 A03",20,11.4f,20.4f,8);
        at(31,8.3f,30,[]{InteriorProps::bin(1);});at(-38.8f,8.3f,33.2f,[]{InteriorProps::plant();});
        // Covered display cases are rendered after the food counters and dining area.
        {GlassScope glass;glColor4f(.36f,.67f,.72f,.16f);
            for(int i=0;i<4;++i){float x=-27.3f+i*13;
                face({{x-1.25f,9.52f,20.04f},{x+1.25f,9.52f,20.04f},{x+1.25f,10.12f,20.04f},{x-1.25f,10.12f,20.04f}});
                face({{x-1.25f,10.12f,19.2f},{x+1.25f,10.12f,19.2f},{x+1.25f,10.12f,20.04f},{x-1.25f,10.12f,20.04f}});
            }
        }
    }
    static void accents(const InteriorProps& p,int last){
        // Flush wall artwork, ceiling coves and direction bands leave actual openings clear.
        for(int f=0;f<=last;++f){float base=.3f+4*f;
            for(float x:{-38.5f,33.5f}){color(.36f,.43f,.39f);paint(x,base+.014f,24,.12f,18);}
            color(.45f,.34f,.24f);for(float z:{14.3f,33.7f})box(-2.5f,base+3.55f,z,74.3f,.12f,.11f);
        }
        if(last>=1){
            // TV feature wall: warm timber, clear space around the display.
            color(.43f,.32f,.22f);box(4.14f,6.1f,27.7f,.065f,3.2f,9.2f);
            // Opaque backing is part of the shop wall; no fake windows behind displays.
            p.signAt("DEPARTURES / AP LOUNGE","A01 A02 A03",5.0f,7.3f,20.8f,8,180);
            p.signAt("DEPARTURES / AP LOUNGE","A01 A02 A03",5.0f,7.3f,20.95f,8,0);
        }
    }
private:
    template<class F>static void at(float x,float y,float z,F fn){MatrixScope m;glTranslatef(x,y,z);fn();}
};
} // namespace team17
