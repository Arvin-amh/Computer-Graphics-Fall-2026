// Team 17: AP Regional Airport.
// Phase 1: the static airport, compiled into display lists in init().
// Phase 2: motion. update() advances every moving part with frame.dt and
// stores its state; draw() only reads that state. F8 (reset) restarts all.
#include "AirportServices.h"
#include "TerminalInterior.h"
#include "AirportOperations.h"
#include "RunwayAccess.h"
#include "TaxiCircuit.h"
#include "Windsock.h"
#include "Fountain.h"
#include "EntranceFlags.h"
#include "PatrolDrone.h"
#include "ServiceMotion.h"
#include "AirportLife.h"
#include <array>
#include <fstream>
#include <algorithm>
namespace team17 {

constexpr bool kUseDisplayList=true;
constexpr float kTerminalYaw=0.0f; // Change only this parent to demonstrate hierarchy.
constexpr float kBarrierOpen=78.0f;   // deg, arm raised
constexpr float kBarrierClosed=0.0f;  // deg, arm level across the service lane
constexpr float kBarrierTravel=2.0f;  // s for the full 78 deg swing, eased (key B)

class AirportZone : public Zone {
public:
    void init(Context& ctx) override {
        plot_=ctx.plot();
        // Preserve metre-sized models, arrange their centres from plot dimensions.
        sx_=plot_.width/160.0f; sz_=plot_.depth/100.0f;
        interior_.init(ctx);operations_.init(ctx);
        int view=0; std::ifstream(ctx.assetPath("assets/report-view.txt")) >> view;
        marker_=view==1; reversed_=view==2; direct_=view==4;
        parentYaw_=view==3?12.0f:kTerminalYaw;
        shutters_.init(ctx.assetPath("assets/cargo-shutters.txt"));
        if(!shutters_.loaded())ctx.log("Team 17: assets/cargo-shutters.txt missing, using the built-in shutter cycle");
        groundTexture(ctx);
        compileLists();
        life_.build();
        resetMotion();
        showPaths_=view==5;  // report view 5: the curves and control points (key P)
        if(view==6)flights_.toggleConstantSpeed();  // report view 6: equal-parameter steps (key C)
        ctx.log("Team 17 Airport: three airliners that push back, taxi behind a follow-me car, take off, fly two loops and land, windsock, flags, fountain, patrol drone, radar, cargo shutters, passengers (check-in, shops, food court, gates, seats on board), bags on belts, tugs and the hold, cars, taxis and garage parking, CIP guests, barrier (B), paths (P), speed mode (C)");
    }
    void update(const Frame& frame) override {
        eye_=frame.cameraPosition;
        const float dt=frame.dt;
        clock_+=dt;
        flights_.update(dt,clock_);
        view_=ViewState::from(frame.cameraPosition,flights_,cutaway_);
        windsock_.update(clock_);
        flags_.update(clock_);
        fountain_.update(dt,Wind::velocity(clock_),frame.cameraPosition);
        drone_.update(dt,clock_);
        shutters_.update(clock_);
        radar_.update(dt);
        barrier_.update(dt);
        life_.update(clock_);
        crew_.update(dt,clock_,flights_);
    }
    void draw(const Context& ctx) const override {
        interior_.lighting(ctx.frame().cameraPosition);
        drawStatic(kUseDisplayList && !direct_);
        drawMotion();
        mathExhibit();
        if(marker_) {
            MatrixScope m;glTranslatef(-28.6832f*sx_,13.63192f,23.7448f*sz_);
            glDisable(GL_LIGHTING);color(1,.12f,.30f);shapes::sphere(.20f,12,8);glEnable(GL_LIGHTING);
        }
    }
    void onKey(int key) override {
        if(key=='r')cutaway_=(cutaway_+1)%4;
        if(key=='l') direct_=!direct_;
        if(key=='m') marker_=!marker_;
        if(key=='o') reversed_=!reversed_;
        if(key=='b') barrier_.retarget(barrier_.target()>kBarrierClosed?kBarrierClosed:kBarrierOpen);
        if(key=='p') showPaths_=!showPaths_;
        if(key=='c') flights_.toggleConstantSpeed();
    }
    void reset() override {cutaway_=0;direct_=false;marker_=false;reversed_=false;resetMotion();}
private:
    // Where the viewer is. Computed in update(), only read in draw().
    struct ViewState {
        int terminalLevel=-1,cipFloor=-1;  // storey the eye is on, -1 = outside
        std::array<bool,3> nearCabin{};    // eye close enough to look into an aircraft
        bool eastHalf=false;               // eye nearer the CIP than the main terminal
        bool outside=false,frontage=false; // out of both buildings; out on the city side
        bool terminalOpen=false,cipOpen=false;  // above the walls of a cutaway (R), looking down into its top storey
        std::array<float,2> roof{12.7f,24};     // m, top of the terminal and of the CIP as drawn
        // What the terminal and the CIP hide completely from an eye outside.
        std::array<bool,3> planeHidden{};
        std::array<bool,3> loaderHidden{},tugHidden{};
        bool followHidden=false,apronHidden=false,hangarHidden=false,cargoHidden=false,garageHidden=false,towerHidden=false;
        bool cargoInside=true;             // some of the cargo hall shows through its doors
        bool terminalDoor=false,cipDoor=false;  // the ground floor shows through the open doors
        // True when no sight line from the eye reaches the box c +- h, 0..top.
        // A line to the top of the box is blocked when it enters or leaves a building
        // through a wall, that is below the roof (an open cutaway has walls but no roof).
        bool hidden(glm::vec3 eye,glm::vec2 c,glm::vec2 h,float top) const {
            struct Rect{float x0,z0,x1,z1;};
            constexpr Rect blocks[]={{-40,14,35,34},{40,20,68,34}};
            auto crosses=[&](glm::vec2 a,glm::vec2 b,Rect r,float height){
                float t0=0,t1=1;const glm::vec2 d=b-a;const float lo[2]={r.x0,r.z0},hi[2]={r.x1,r.z1};
                for(int k=0;k<2;++k){
                    if(std::abs(d[k])<1e-5f){if(a[k]<lo[k]||a[k]>hi[k])return false;continue;}
                    float u=(lo[k]-a[k])/d[k],v=(hi[k]-a[k])/d[k];if(u>v)std::swap(u,v);
                    t0=std::max(t0,u);t1=std::min(t1,v);
                }
                const auto y=[&](float t){return eye.y+(top-eye.y)*t;};
                return t0<t1&&((t0>0&&y(t0)<height)||(t1<1&&y(t1)<height));
            };
            const glm::vec2 e(eye.x,eye.z);
            const int nx=1+int(std::ceil(h.x)),nz=1+int(std::ceil(h.y));   // a sample every 2 m or less
            for(int i=0;i<=nx;++i)for(int j=0;j<=nz;++j){
                if(i>0&&i<nx&&j>0&&j<nz)continue;   // the outline is enough
                const glm::vec2 q=c+h*glm::vec2(2.0f*i/nx-1,2.0f*j/nz-1);
                const bool blocked=crosses(e,q,blocks[0],roof[0])||crosses(e,q,blocks[1],roof[1]);
                if(!blocked)return false;
            }
            return true;
        }
        static ViewState from(glm::vec3 eye,const FlightOps& flights,int cutaway){
            ViewState v;
            v.eastHalf=eye.x>37.5f;
            auto storey=[&](float y,int top){return std::clamp(int(std::floor((y-.3f)/4)),0,top);};
            // Footprints padded by 1.5 m so the interior appears before the viewer reaches the door.
            if(eye.x>-41.5f&&eye.x<36.5f&&eye.z>12.5f&&eye.z<35.5f&&eye.y<12.4f)v.terminalLevel=storey(eye.y,2);
            if(eye.x>38.5f&&eye.x<69.5f&&eye.z>18.5f&&eye.z<35.5f&&eye.y<24.4f)v.cipFloor=storey(eye.y,TerminalInterior::kCipFloors-1);
            const int top=TerminalInterior::topLevel(cutaway),cipTop=TerminalInterior::topLevel(cutaway,1);
            if(v.terminalLevel>top)v.terminalLevel=-1;   // storeys a cutaway removed
            if(v.cipFloor>cipTop)v.cipFloor=-1;
            // A cutaway opens both buildings to the sky. The top storey is seen only from
            // above its walls, and only the nearer opened building is furnished.
            v.outside=v.terminalLevel<0&&v.cipFloor<0;
            if(cutaway>0){
                v.roof={4*top+4.3f,4*cipTop+4.3f};
                const bool a=v.outside&&eye.y>v.roof[0],b=v.outside&&eye.y>v.roof[1];
                v.cipOpen=b&&(v.eastHalf||!a);v.terminalOpen=a&&!v.cipOpen;
            }
            // On the city side the ground floors of the terminal and the CIP show
            // through their open doors, from any angle and before the viewer enters.
            v.frontage=v.outside&&eye.z>34&&eye.z<120&&eye.y<12;
            if(v.outside){
                for(int i=0;i<3;++i){
                    const AircraftPose& a=flights.aircraft(i);
                    v.planeHidden[i]=a.parked?v.hidden(eye,{a.p.x,a.p.z},{1.6f,10.6f},7)&&v.hidden(eye,{a.p.x,a.p.z-2},{6.8f,3.4f},7)   // fuselage, wings
                                             :v.hidden(eye,{a.p.x,a.p.z},{10.8f,10.8f},a.p.y+7);
                    v.loaderHidden[i]=v.hidden(eye,{Airliner::center(i).x+4,-2},{3.2f,1},2.5f);
                    v.tugHidden[i]=v.hidden(eye,{flights.tug(i).p.x,flights.tug(i).p.z},{2.2f,2.2f},1.2f);
                }
                v.followHidden=v.hidden(eye,{flights.car().p.x,flights.car().p.z},{2.3f,2.3f},3);
                v.apronHidden=v.hidden(eye,{-5.5f,.5f},{46.5f,13.5f},8);   // baggage trains and bridges
                v.hangarHidden=v.hidden(eye,{-61,-18},{14,12},11);
                v.cargoHidden=v.hidden(eye,{55,-2},{14,14},7);
                v.towerHidden=v.hidden(eye,{66.5f,-26},{5.5f,5.5f},19);
                v.garageHidden=v.hidden(eye,{-63,23},{16,18},12);
                v.terminalDoor=v.frontage&&!v.terminalOpen&&!v.cipOpen;
                v.cipDoor=v.terminalDoor&&eye.x>-30;   // farther west the CIP door is seen edge-on, a few pixels wide
            }
            // Cargo hall: front wall at z 5 with doors 4.2 m high; nothing stands within 3.5 m of them.
            const bool inHall=std::abs(eye.x-55)<14&&eye.z>-16&&eye.z<6&&eye.y<6;
            v.cargoInside=inHall||(eye.z>5&&(eye.y<4.2f||4.2f*(eye.z-5)/(eye.y-4.2f)>3.3f));
            for(int i=0;i<3;++i){   // from higher up the hull hides the cabin
                const glm::vec3 c=flights.aircraft(i).p+glm::vec3(0,FlightOps::kAxis,0);
                v.nearCabin[i]=eye.y<c.y+4.2f&&glm::length(eye-c)<14.0f;
            }
            return v;
        }
    };
    struct Lists {
        GLuint site=0,hangar=0,cargo=0,cargoInterior=0,garage=0,aircraft=0,sealedAircraft=0,cabin=0,glazing=0;
        std::array<GLuint,4> terminal{},cip{};
        std::array<GLuint,3> terminalFurniture{},loader{};
        std::array<GLuint,TerminalInterior::kCipFloors> cipFurniture{};
    };
    TerminalInterior interior_;AirportOperations operations_;int cutaway_=0;
    PlotInfo plot_;float sx_=1,sz_=1;Lists lists_;ViewState view_;GLuint ground_=0;int cellsX_=16,cellsZ_=10;
    bool direct_=false,marker_=false,reversed_=false;float parentYaw_=0;
    // Phase 2 state, written only by update() and reset().
    double clock_=0;  // s since start or F8
    FlightOps flights_;Windsock windsock_;Fountain fountain_;EntranceFlags flags_;
    PatrolDrone drone_;CargoShutters shutters_;TowerRadar radar_;AirportLife life_;TowerCrew crew_;glm::vec3 eye_{0};
    motion::EasedValue barrier_{kBarrierOpen,kBarrierOpen-kBarrierClosed,kBarrierTravel};
    bool showPaths_=false;
    void resetMotion(){
        clock_=0;flights_.reset();fountain_.reset();drone_.reset();radar_.reset();
        barrier_.snap(kBarrierOpen);showPaths_=false;
        windsock_.update(0);flags_.update(0);shutters_.update(0);life_.update(0);crew_.reset();crew_.update(0,0,flights_);
    }
    void drawMotion() const {
        if(!view_.followHidden)TaxiCircuit::drawFollowMe(flights_.car(),flights_.carWheelAngle(),flights_.beacon());
        for(int r=0;r<3;++r){
            const AircraftPose& t=flights_.tug(r);
            if(!view_.tugHidden[r]){MatrixScope m;glTranslatef(t.p.x,0,t.p.z);glRotatef(t.heading,0,1,0);Vehicles::noseTug();}
            // Roll-down gate at the end of the boarding bridge, shut while the aircraft is away.
            const float shut=2.05f*flights_.away(r);const glm::vec3 d=Airliner::door(r);
            if(shut>.01f&&placeShown(kConcourse)){color(.66f,.71f,.71f);box(d.x-.16f,d.y+2.05f-shut/2,d.z,.05f,shut,1.8f);}
        }
        windsock_.draw();
        flags_.draw();
        drone_.draw();
        shutters_.draw();
        radar_.draw();
        if(!view_.towerHidden)place(at(TowerCrew::kTower.x,TowerCrew::kTower.z),[&]{crew_.draw(eye_-TowerCrew::kTower);});
        place(at(-4.8f,47.1f),[&]{barrier();});
        fountain_.draw();
        // People, bags, vehicles: each is drawn exactly when the place it is in is drawn.
        const auto shown=[&](Place p){return placeShown(p);};
        const auto hidden=[&](glm::vec3 p,float r){return view_.outside&&view_.hidden(eye_,{p.x,p.z},{r,r},p.y+2.2f);};
        const bool gap=view_.cipDoor&&!view_.apronHidden;   // both ground floors and the aircraft in one view
        // The curves (P) and an opened storey (R) take their share from the detail of people and cars.
        const bool open=view_.terminalOpen||view_.cipOpen;
        const int budget=AirportLife::kPeopleBudget-(showPaths_?1500:0)-(open||gap?2500:0);
        const int cars=open||(gap&&showPaths_)?1:gap||showPaths_?2:5;
        // Seated passengers are scheduled in stand coordinates and carried along by their aircraft.
        const auto seat=[&](int r){if(flights_.aircraft(r).parked)return;const glm::vec3 c=Airliner::center(r);FlightOps::enter(flights_.aircraft(r));glTranslatef(-c.x,-c.y,-c.z);};
        life_.draw(shown,hidden,seat,eye_,placeShown(kApron),cars,budget);
        if(showPaths_){TaxiCircuit::drawPath(flights_.circuit(),flights_.airPath());drone_.drawPath();}
    }
    // Visibility of a place, matching the culling of the static lists.
    bool placeShown(Place p) const {
        const int level=view_.terminalLevel;
        switch(p){
        case kLandside:return level<=0;
        case kApron:case kConcourse:return !view_.apronHidden&&(level<0||level==1);
        case kFloor0:return storeyShown(0);
        case kStair01:return storeyShown(0)||storeyShown(1);
        case kFloor1:return storeyShown(1);
        case kStair12:return storeyShown(1)||storeyShown(2);
        case kFloor2:return storeyShown(2);
        case kCabin0:case kCabin1:case kCabin2:return view_.nearCabin[p-kCabin0];
        default:break;
        }
        if(p>=kCip0&&p<=kCip5){
            return cipFloorShown(p-kCip0);
        }
        return false;
    }
    Placement at(float x,float z,float yaw=0) const {return {x*sx_,0,z*sz_,yaw};}
    template<typename F> void place(Placement p,F fn) const {
        MatrixScope m;glTranslatef(p.x,p.y,p.z);glRotatef(p.yaw,0,1,0);fn();
    }
    void tower() const {operations_.tower();}
    void hangar() const {operations_.hangar();}
    void cargo() const {operations_.cargo();}
    void sculpture() const {
        color(.40f,.48f,.46f);box(0,.35f,0,5,.7f,5);
        color(.92f,.67f,.22f);box(0,2.7f,0,.55f,4.7f,.55f);
        {MatrixScope m;glTranslatef(0,5.2f,0);glRotatef(-14,1,0,0);glScalef(.4f,.4f,.4f);Airliner::drawExterior(false);}
    }
    void barrier() const {
        color(.20f,.35f,.37f);box(0,.7f,0,.5f,1.4f,.5f);
        MatrixScope m;glTranslatef(1.5f,1.35f,0);
        // The arm turns about its hinge at the post, p=(-1.5,0,0) from the arm centre,
        // not about its own centre: M = T(p) Rz(angle) T(-p). Angle eased by key B.
        const float angle=barrier_.value();
        glTranslatef(-1.5f,0,0); // T(p)
        glRotatef(angle,0,0,1); // R
        glTranslatef(1.5f,0,0); // T(-p), p=(-1.5,0,0)
        color(.94f,.69f,.20f);box(0,0,0,3.0f,.18f,.18f);
        for(int i=0;i<4;++i) {color(.17f,.26f,.28f);box(-1.0f+i*.65f,0,.10f,.25f,.19f,.03f);}
    }
    void mathExhibit() const {
        MatrixScope m;
        if(reversed_) {glRotatef(30,0,1,0);glTranslatef(-32*sx_,15,30*sz_);}
        else {glTranslatef(-32*sx_,15,30*sz_);glRotatef(30,0,1,0);}
        // M=T(-32,15,30) Ry(30) T(p) Rx(-20) T(-p) S(.8,.5,1).
        glTranslatef(0,0,0); // T(p), hinge p=(0,0,0), wing centre is off-origin
        glRotatef(-20,1,0,0); // R
        glTranslatef(0,0,0); // T(-p)
        glScalef(.8f,.5f,1); color(.92f,.69f,.26f);wing();
    }
    void cargoAccessRoad() const {
        auto pavement=[&](float x,float z,float w,float d) {
            color(.22f,.28f,.30f);box(x*sx_,.08f,z*sz_,w*sx_,.16f,d*sz_);
        };
        // One continuous two-way route, entirely inside the assigned plot.
        pavement(74,28.5f,6,17);           // East service lane.
        pavement(55.5f,14,25,6);           // In front of cargo.
        pavement(55,8,26,6);               // Loading apron meets the shutters.
        for(int bend=0;bend<2;++bend) {
            color(.22f,.28f,.30f);glNormal3f(0,1,0);glBegin(GL_QUAD_STRIP);
            for(int i=0;i<=18;++i) {
                const float a=kPi*.5f*i/18;
                for(float radius:{3.0f,9.0f}) {
                    const float x=68+radius*(bend==0?std::sin(a):std::cos(a));
                    const float z=bend==0?35.25f+radius*std::cos(a):20-radius*std::sin(a);
                    glVertex3f(x*sx_,.16f,z*sz_);
                }
            }
            glEnd();
        }
        color(.95f,.77f,.25f);
        for(int i=0;i<4;++i)paint(74*sx_,(.18f)+.01f,(21+i*4)*sz_,.12f*sx_,2*sz_);
        for(int i=0;i<5;++i)paint((44+i*5)*sx_,(.18f)+.01f,14*sz_,2.5f*sx_,.12f*sz_);
        for(int bend=0;bend<2;++bend) {
            glNormal3f(0,1,0);glBegin(GL_QUAD_STRIP);
            for(int i=0;i<=18;++i) {
                const float a=kPi*.5f*i/18;
                for(float radius:{5.94f,6.06f}) {
                    float x=68+radius*(bend==0?std::sin(a):std::cos(a));
                    float z=bend==0?35.25f+radius*std::cos(a):20-radius*std::sin(a);
                    glVertex3f(x*sx_,.19f,z*sz_);
                }
            }
            glEnd();
        }
        // Mark loading bays; trucks park clear of the through lane at z=14.
        color(.89f,.88f,.75f);
        for(float x:{43.0f,49.0f,55.0f,61.0f,67.0f})paint(x*sx_,(.19f)+.01f,8*sz_,.10f*sx_,5.5f*sz_);
        color(.20f,.34f,.37f);box(66*sx_,1.8f,37*sz_,.12f,3.6f,.12f);
        place(at(68,37),[]{sign("CARGO",0,3.8f,0,.18f);});
    }


    void groundTexture(Context& ctx){
        cellsX_=std::clamp(static_cast<int>(std::ceil(plot_.width/10)),1,16);
        cellsZ_=std::clamp(static_cast<int>(std::ceil(plot_.depth/10)),1,16);
        std::vector<unsigned char> rgba(16*16*4);
        for(int j=0;j<16;++j)for(int i=0;i<16;++i){
            const bool alt=(i+j)%2;const float c[3]={alt?.39f:.42f,alt?.49f:.51f,alt?.38f:.40f};
            for(int k=0;k<3;++k)rgba[(j*16+i)*4+k]=static_cast<unsigned char>(c[k]*255+.5f);
            rgba[(j*16+i)*4+3]=255;
        }
        TextureOptions t;t.nearest=true;t.mipmaps=false;t.repeat=false;
        ground_=ctx.createTexture(16,16,rgba.data(),t);
    }
    template<typename F> void compile(GLuint& id,F fn) {
        if(!id)id=glGenLists(1);
        glNewList(id,GL_COMPILE);FaceCull::begin();fn();FaceCull::end();glEndList();
    }
    void compileLists() {
        compile(lists_.site,[&]{drawSite();});
        compile(lists_.hangar,[&]{drawHangar();});
        compile(lists_.cargo,[&]{drawCargo();});
        compile(lists_.cargoInterior,[&]{drawCargoInterior();});
        for(int i=0;i<3;++i)compile(lists_.loader[i],[&]{drawLoader(i);});
        compile(lists_.garage,[&]{interior_.drawGarage();});
        compile(lists_.aircraft,[]{Airliner::drawExterior();});
        compile(lists_.sealedAircraft,[]{Airliner::drawExterior(true,true);});
        compile(lists_.cabin,[]{Airliner::drawInterior();});
        compile(lists_.glazing,[]{Airliner::drawGlazing();});
        for(int cut=0;cut<4;++cut){
            compile(lists_.terminal[cut],[&]{interior_.drawMainShell(cut);});
            compile(lists_.cip[cut],[&]{interior_.drawCipShell(cut);});
        }
        for(int l=0;l<3;++l)compile(lists_.terminalFurniture[l],[&]{interior_.drawMainFurniture(l);});
        for(int f=0;f<TerminalInterior::kCipFloors;++f)compile(lists_.cipFurniture[f],[&]{interior_.drawCipFurniture(f);});
    }
    // Terminal storey l is furnished this frame: the storey the viewer is on,
    // the top storey a cutaway (R) opens, or the ground floor seen from the city side.
    bool storeyShown(int l) const {
        if(view_.terminalLevel>=0)return l==view_.terminalLevel;
        return view_.terminalOpen?l==TerminalInterior::topLevel(cutaway_):view_.terminalDoor&&l==0;
    }
    // The same rule for floor f of the CIP building.
    bool cipFloorShown(int f) const {
        if(view_.cipFloor>=0)return f==view_.cipFloor;
        return view_.cipOpen?f==TerminalInterior::topLevel(cutaway_,1):view_.cipDoor&&f==0;
    }
    // Static airport. With lists=false the same geometry is sent in immediate mode (key L).
    void drawStatic(bool lists) const {
        auto call=[lists](GLuint id,const auto& fn){if(lists)glCallList(id);else fn();};
        // Inside the terminal the garage and (except on the bridge level 1) the
        // CIP building are hidden behind the end walls; skipping them keeps the
        // frame under the vertex budget while the storey furniture is shown.
        const bool inTerminal=view_.terminalLevel>=0;
        call(lists_.site,[&]{drawSite();});
        if(!view_.hangarHidden)call(lists_.hangar,[&]{drawHangar();});
        if(!view_.cargoHidden)call(lists_.cargo,[&]{drawCargo();});
        if(!view_.cargoHidden&&view_.cargoInside)call(lists_.cargoInterior,[&]{drawCargoInterior();});
        if(!inTerminal&&!view_.garageHidden)call(lists_.garage,[&]{interior_.drawGarage();});
        for(int i=0;i<3;++i){
            if(!view_.loaderHidden[i])call(lists_.loader[i],[&]{drawLoader(i);});
            if(view_.planeHidden[i])continue;  // behind the terminal
            const AircraftPose& a=flights_.aircraft(i);
            MatrixScope m;FlightOps::enter(a);
            if(a.parked)call(lists_.aircraft,[]{Airliner::drawExterior();});
            else call(lists_.sealedAircraft,[]{Airliner::drawExterior(true,true);});
            Airliner::gear(a.gear);
            if(!a.parked)TaxiCircuit::drawBeacon(flights_.beacon());
            if(view_.nearCabin[i])call(lists_.cabin,[]{Airliner::drawInterior();});
            if(a.parked)Airliner::doorLeaf(life_.doorAngle(i));
            Airliner::holdDoor(life_.holdAngle(i));
            call(lists_.glazing,[]{Airliner::drawGlazing();});
        }
        // Visibility culling: only the storeys that can be seen are furnished, see storeyShown().
        place(at(-2.5f,24,parentYaw_),[&]{glTranslatef(2.5f,0,-24);
            call(lists_.terminal[cutaway_],[&]{interior_.drawMainShell(cutaway_);});
            for(int l=0;l<3;++l)if(storeyShown(l))
                call(lists_.terminalFurniture[l],[&]{interior_.drawMainFurniture(l);});
        });
        if(!inTerminal||view_.terminalLevel==1)call(lists_.cip[cutaway_],[&]{interior_.drawCipShell(cutaway_);});
        for(int f=0;f<TerminalInterior::kCipFloors;++f)if(cipFloorShown(f))
            call(lists_.cipFurniture[f],[&]{interior_.drawCipFurniture(f);});
    }
    void drawHangar() const {place(at(-61,-18),[&]{hangar();});}
    void drawCargoInterior() const {place(at(55,-5),[&]{operations_.cargoInterior();});}
    void drawCargo() const {
        place(at(55,-5),[&]{cargo();});
        for(auto p:AirportOperations::cargoTruckPositions())place(at(p.x,p.y),[]{serviceTruck(1);});
    }
    // Belt loader at the hold door of stand i.
    static void drawLoader(int i) {
        const float x=Airliner::center(i).x;
        MatrixScope m;glTranslatef(0,0,-2.0f);Vehicles::beltLoader(x+6.4f,.95f,x+1.4f,1.95f);
    }
    void drawSite() const {
        // Ground cells follow the actual plot dimensions: one quad, one texel per
        // 10 m cell (nearest filtering keeps the cells crisp, 6 vertices not 960).
        {
            glPushAttrib(GL_ENABLE_BIT|GL_TEXTURE_BIT|GL_CURRENT_BIT);
            glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,ground_);color(1,1,1);
            const float x=plot_.width/2,z=plot_.depth/2,u=cellsX_/16.0f,v=cellsZ_/16.0f;
            glNormal3f(0,1,0);glBegin(GL_QUADS);
            glTexCoord2f(0,0);glVertex3f(-x,-.01f,-z);glTexCoord2f(0,v);glVertex3f(-x,-.01f,z);
            glTexCoord2f(u,v);glVertex3f(x,-.01f,z);glTexCoord2f(u,0);glVertex3f(x,-.01f,-z);
            glEnd();glPopAttrib();
        }
        // Airside: runway behind all buildings, with threshold bars and edge lights.
        color(.17f,.23f,.26f);box(0,.025f,RunwayAccess::kRunwayCenter*sz_,plot_.width-10,.05f,RunwayAccess::kRunwayWidth*sz_);
        color(.91f,.91f,.80f);
        for(int i=-6;i<=6;++i)paint(i*10*sx_,(.065f)+.0125f,RunwayAccess::kRunwayCenter*sz_,4,.40f);
        for(int end:{-1,1})for(int i=0;i<5;++i)paint(end*67*sx_,(.07f)+.0125f,(-46+i*3)*sz_,5,.80f);
        for(int side:{-1,1})paint(0,.078f,(RunwayAccess::kRunwayCenter+side*(RunwayAccess::kRunwayWidth/2-.4f))*sz_,146*sx_,.12f);
        for(int side:{-1,1})for(int i=-7;i<=7;++i) {
            if(side==1 && (i==-7 || i==-6))continue; // Keep hangar exit clear.
            place(at(i*10,RunwayAccess::kRunwayCenter+side*(RunwayAccess::kRunwayWidth/2+.3f)),[]{runwayLamp();});
        }
        // Apron and taxi surfaces meet at shared edges; no pavement covers runway.
        color(.52f,.57f,.55f);box(-7*sx_,.025f,-5*sz_,100,.05f,23);
        {MatrixScope m;glScalef(sx_,1,sz_);RunwayAccess::draw();}
        for(int i=0;i<3;++i) {
            const float x=Airliner::center(i).x;
            color(.93f,.77f,.28f);paint(x*sx_,(.08f)+.0125f,-6*sz_,.12f,21);
            paint(x*sx_,(.08f)+.0125f,4.5f*sz_,18,.12f);
            color(.84f,.85f,.75f);paint((x-10)*sx_,(.075f)+.01f,-5*sz_,.10f,23);
            // The baggage train's spur and turning loop beside it.
            color(.95f,.77f,.25f);paint(x+8,.09f,-3.0f,.10f,11.5f);paint(x+12,.09f,-3.0f,.10f,11.5f);
        }
        // Baggage service road: a loop from the make-up point (west) past the stands to the cargo side.
        color(.40f,.45f,.44f);box(-5.4f,.035f,6.4f,93,.05f,4.8f);
        color(.93f,.93f,.85f);for(int i=0;i<23;++i)paint(-49+i*4,.068f,6.4f,2,.10f);
        // Belt extension from the outbound belt to the make-up chute above cart B.
        color(.08f,.15f,.18f);box(-42.3f,1.02f,13.0f,.9f,.05f,7);
        color(.54f,.61f,.60f);for(int side:{-1,1})box(-42.3f+side*.5f,1.0f,13.0f,.06f,.14f,7);
        color(.46f,.53f,.53f);for(float z:{10.0f,13.0f,16.0f})box(-42.3f,.5f,z,.7f,1.0f,.3f);
        {MatrixScope m;glTranslatef(-42.3f,.99f,9.2f);glRotatef(-40,1,0,0);color(.30f,.36f,.37f);box(0,0,0,.9f,.04f,.8f);}
        interior_.drawBridges();
        // Aircraft hangar, service road, back-of-field tower and fuel facilities.
        place(at(66,-26),[&]{tower();});
        color(.47f,.52f,.50f);box(58*sx_,.025f,-9.75f*sz_,35,.05f,25.5f);
        place(at(39,-15.5f,90),[]{serviceTruck(2);});
        place(at(-48,-2),[]{serviceTruck(1);});
        place(at(37,6,180),[]{serviceTruck(3);});
        // Plain paving: the strip along the east fence and the step from the service road to the terminal.
        color(.47f,.52f,.50f);box(78.5f*sx_,.05f,16*sz_,1.8f,.10f,62);
        box(34*sx_,.045f,9*sz_,4,.09f,3);
        {MatrixScope m;glScalef(sx_,1,sz_);interior_.drawForecourt();}
        color(.46f,.51f,.49f);box(-66,.05f,6,10,.1f,9);
        interior_.drawSecurity();interior_.drawTaxi();
        Fountain::drawBasin();
        place(at(-30,47.2f),[&]{MatrixScope m;glScalef(.5f,.85f,.5f);glRotatef(90,0,1,0);sculpture();});
        // Original mathematical demonstration remains reproducible on terminal roof.
        color(.24f,.34f,.36f);box(-32*sx_,13.6f,30*sz_,.25f,2.8f,.25f);
        cargoAccessRoad();
    }
};
} // namespace team17
CITYLAB_REGISTER_ZONE(team17::AirportZone);
