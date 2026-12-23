#pragma once
#include "InteriorProps.h"
#include "Hangar.h"
#include "TowerCrew.h"
#include <array>
namespace team17 {
// Cargo and tower use one plan for their visible openings and collision boxes.
class AirportOperations {
public:
    struct Solid{glm::vec3 a,b;};
    static std::array<glm::vec2,3> cargoTruckPositions(){return {{{46,8},{52,8},{64,8}}};}
    void init(Context& ctx){props_.initFont(ctx);float sx=ctx.plot().width/160,sz=ctx.plot().depth/100;
        for(auto b:collisionLayout())ctx.addCollider({b.a.x*sx,b.a.y,b.a.z*sz},{b.b.x*sx,b.b.y,b.b.z*sz});}
    static std::vector<Solid> collisionLayout(){
        std::vector<Solid> out;
        auto add=[&](float x,float y,float z,float w,float h,float d){out.push_back({{x-w/2,y-h/2,z-d/2},{x+w/2,y+h/2,z+d/2}});};
        // Cargo origin (55,-5), a 26 x 20 m warehouse.
        add(55,.15f,-5,26,.3f,20);add(55,2.65f,-14.8f,26,4.7f,.4f);
        for(int s:{-1,1})add(55+s*12.8f,2.65f,-5,.4f,4.7f,20);
        for(auto q:std::array<glm::vec2,4>{{{-13,-6},{-1,1},{6,10},{11.6f,13}}})add(55+(q.x+q.y)/2,2.65f,5,q.y-q.x,4.7f,.4f);
        add(55,1.9f,-11.6f,23,3.2f,4.3f); // occupied rack/pallet storage zone
        add(46,1.0f,1,3.0f,1.4f,1.4f); // receiving desk
        // Tower base, hollow lift shaft with a front entrance, upper room.
        add(66,.2f,-26,10,.4f,10);add(66,8.1f,-28,4,15.4f,.25f);
        for(int s:{-1,1})add(66+s*2,8.1f,-26,.25f,15.4f,4);
        for(int s:{-1,1})add(66+s*1.45f,8.1f,-24,1.1f,15.4f,.25f);
        add(67,15.70f,-26,10,.3f,9);
        for(int s:{-1,1}){add(67+s*4.85f,17.25f,-26,.16f,3,9);add(67,17.25f,-26+s*4.35f,10,3,.16f);}
        add(67,16.65f,-28.7f,7.8f,1.6f,2.0f); // three staffed consoles with chairs
        for(auto b:Hangar::collisionLayout())out.push_back({b.a,b.b});
        return out;
    }
    void hangar()const{Hangar::draw(props_);}
    void cargo()const{
        color(.72f,.76f,.71f);box(0,.15f,0,26,.3f,20);
        box(0,2.65f,-9.8f,26,4.7f,.4f);for(int s:{-1,1})box(s*12.8f,2.65f,0,.4f,4.7f,20);
        for(auto q:std::array<glm::vec2,4>{{{-13,-6},{-1,1},{6,10},{11.6f,13}}})box((q.x+q.y)/2,2.65f,10,q.y-q.x,4.7f,.4f);
        // Actual openings: two open overhead doors and a separate staff entrance.
        for(float x:{-3.5f,3.5f}){
            color(.72f,.76f,.71f);box(x,4.65f,10,5,.7f,.4f);
            color(.54f,.61f,.60f);box(x,4.2f,10.25f,5,.18f,.16f);
            for(int i=0;i<3;++i)box(x,4.35f+i*.18f,10.35f,4.8f,.12f,.12f);
            color(.92f,.70f,.24f);for(int side:{-1,1})box(x+side*2.55f,1.1f,10.3f,.13f,1.6f,.16f);
        }
        color(.72f,.76f,.71f);box(10.8f,3.95f,10,1.6f,2.1f,.4f);
        color(.16f,.32f,.37f);box(0,5.2f,0,27,.4f,21);
        label("CARGO WAREHOUSE","RECEIVE - SORT - AIRSIDE",0,5.65f,10.5f,15);
        label("01 RECEIVING","LOADING BAY",-3.5f,3.1f,10.3f,4);label("02 DISPATCH","LOADING BAY",3.5f,3.1f,10.3f,4);
        label("STAFF","ENTRANCE",10.8f,3.25f,10.3f,1.6f);
    }
    // Everything indoors. It can be seen only through the doors of the front wall (local z 10).
    void cargoInterior()const{
        // One continuous rear pallet rack: three bays, two shelf levels, loaded cartons.
        for(int i=0;i<4;++i){color(.20f,.35f,.40f);for(int side:{-1,1})box(-11.4f+i*7.6f,1.95f,-7.0f+side*2.0f,.12f,3.3f,.12f);}
        for(float h:{.55f,2.15f}){
            color(.74f,.53f,.25f);box(0,h,-7,22.8f,.13f,4.1f);
            for(int i=0;i<6;++i){color(.45f,.33f,.19f);for(int side:{-1,1})box(-9.5f+i*3.8f,h+.15f,-7+side*1.1f,2.9f,.14f,.15f);color(.65f+(i%2)*.12f,.49f,.30f);box(-9.5f+i*3.8f,h+.82f,-7,2.7f,1.2f,2.9f);
                color(.88f,.80f,.59f);box(-9.5f+i*3.8f,h+.86f,-5.54f,.55f,.25f,.015f);}
        }
        // Receiving, weighing and dispatch desk stays out of the central cargo aisle.
        at(-9,.3f,6,[&]{props_.desk("RECEIVING","SCAN / WEIGH / DISPATCH",2.8f);});
        color(.38f,.47f,.46f);box(-9,.45f,3.8f,2.6f,.3f,1.4f);
        color(.82f,.65f,.37f);box(-9,.8f,3.8f,1.5f,.4f,1.0f);
        color(.90f,.73f,.28f);for(int side:{-1,1})box(side*6.8f,.315f,1.6f,.10f,.025f,10.2f);
        for(int i=0;i<5;++i)box(-10+i*5,.315f,-4.4f,2.5f,.025f,.12f);
        label("PALLET STORAGE","KEEP CENTRAL AISLE CLEAR",0,3.8f,-5.0f,10);
        color(.82f,.83f,.68f);for(float z:{-2.0f,5.0f})box(0,4.88f,z,8,.06f,.14f);
    }
    void tower()const{
        color(.79f,.82f,.77f);box(0,.2f,0,10,.4f,10);
        color(.70f,.75f,.72f);box(0,8.1f,-2,4,15.4f,.25f);for(int side:{-1,1}){
            box(side*2,8.1f,0,.25f,15.4f,4);box(side*1.45f,8.1f,2,1.1f,15.4f,.25f);}
        // Entrance lintel over the ground-level opening; above it the shaft has a glass
        // front (TowerCrew.h) held by three transoms, so the riding lift can be seen.
        box(0,3.0f,2,1.8f,.6f,.25f);box(0,15.67f,2,1.8f,.26f,.25f);
        color(.46f,.55f,.56f);for(float y:{6.4f,9.5f,12.6f})box(0,y,2,1.8f,.12f,.16f);
        color(.16f,.31f,.36f);box(-.83f,1.55f,2.4f,.08f,2.3f,.8f); // open entrance leaf
        label("CONTROL TOWER","STAFF / LIFT",0,2.9f,2.18f,3.6f);
        // Fixed parts of the lift: guide rails, ground landing wall and call button.
        // The cab, its doors and the riders move, see TowerCrew.h.
        color(.42f,.51f,.53f);for(int side:{-1,1}){box(side*1.05f,8,-1.2f,.06f,15.2f,.06f);box(side*1.365f,1.65f,1.2f,1.02f,2.5f,.08f);}
        box(0,3.05f,1.2f,3.75f,.3f,.08f);
        color(.18f,.31f,.35f);box(1.15f,1.45f,1.26f,.16f,.45f,.05f);
        color(.85f,.69f,.28f);box(1.15f,1.5f,1.30f,.06f,.06f,.025f);
        TowerCrew::drawBench();
        // Control room floor, left open where the lift comes up, and roof.
        color(.86f,.87f,.78f);box(-2.45f,15.7f,0,3.1f,.3f,9);box(3.45f,15.7f,0,5.1f,.3f,9);
        box(0,15.7f,-2.775f,1.8f,.3f,3.45f);box(0,15.7f,2.75f,1.8f,.3f,3.5f);box(1,18.95f,0,10,.3f,9);
        for(int side:{-1,1}){color(.68f,.75f,.73f);box(1+side*4.85f,16.2f,0,.15f,.7f,9);box(1,16.2f,side*4.35f,10,.7f,.15f);}
        for(float x:{-3.85f,-1.45f,1.0f,3.45f,5.85f})for(int side:{-1,1}){color(.75f,.81f,.77f);box(x,17.5f,side*4.35f,.08f,2.0f,.08f);}
        // Lift head enclosure and clearly marked upper landing, clear of consoles.
        color(.55f,.63f,.62f);for(int side:{-1,1})box(side*.95f,17.32f,0,.10f,2.95f,2.2f);
        box(0,17.32f,-1.07f,1.8f,2.95f,.06f);box(0,18.33f,1.05f,2,.94f,.1f);
        label("LIFT","GROUND / TOWER",0,17.95f,1.12f,2.0f);
        for(float x:{-1.5f,1.0f,3.5f})at(x,15.85f,-2.75f,[&]{
            color(.21f,.30f,.33f);box(0,.72f,0,2.2f,.20f,.95f);box(0,.34f,-.2f,1.9f,.68f,.35f);
            for(int side:{-1,1})at(side*.5f,.8f,0,[]{InteriorProps::monitor();
                glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT);glDisable(GL_LIGHTING);color(.43f,.90f,.65f);glBegin(GL_LINE_LOOP);
                for(int k=0;k<12;++k){float a=2*kPi*k/12;glVertex3f(.12f*std::cos(a),.55f+.12f*std::sin(a),.057f);}glEnd();
                glBegin(GL_LINES);glVertex3f(0,.55f,.058f);glVertex3f(.07f,.64f,.058f);glEnd();glPopAttrib();
            });
            at(0,0,.85f,[]{glRotatef(180,0,1,0);InteriorProps::chair();});
        });
        label("AP TOWER","GROUND / APPROACH / RUNWAY",1,18.1f,-4.12f,7);
        {MatrixScope m;glTranslatef(1,19.1f,0);const GLfloat shear[16]={1,0,0,0,.12f,1,0,0,0,0,1,0,0,0,0,1};glMultMatrixf(shear);color(.93f,.65f,.18f);revolvedBeacon();}
        color(.36f,.40f,.40f);box(1,22,0,.15f,3,.15f);
        {GlassScope g;glColor4f(.30f,.61f,.70f,.15f);glBegin(GL_QUADS);
            for(int side:{-1,1}){
                float z=side*4.35f,x=1+side*4.85f;
                glVertex3f(-3.85f,16.55f,z);glVertex3f(5.85f,16.55f,z);glVertex3f(5.85f,18.7f,z);glVertex3f(-3.85f,18.7f,z);
                glVertex3f(x,16.55f,-4.35f);glVertex3f(x,16.55f,4.35f);glVertex3f(x,18.7f,4.35f);glVertex3f(x,18.7f,-4.35f);
            }glEnd();}
    }
private:
    InteriorProps props_;
    template<class F>static void at(float x,float y,float z,F fn){MatrixScope m;glTranslatef(x,y,z);fn();}
    void label(const std::string&a,const std::string&b,float x,float y,float z,float w)const{props_.signAt(a,b,x,y,z,w);}
};
} // namespace team17
