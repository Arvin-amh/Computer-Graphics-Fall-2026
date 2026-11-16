// Team 17: AP Regional Airport. Phase 1: every object is static.
#include "AirportServices.h"
#include "TerminalInterior.h"
#include <array>
#include <fstream>
#include <memory>
namespace team17 {

constexpr bool kUseDisplayList=true;
constexpr float kTerminalYaw=0.0f; // Change only this parent to demonstrate hierarchy.
constexpr float kDoorAngle=-32.0f;
constexpr float kBarrierAngle=58.0f;

class AirportZone : public Zone {
public:
    void init(Context& ctx) override {
        const char* interiorMode=std::getenv("CITYLAB_AIRPORT_INTERIOR");
        if(interiorMode && std::string(interiorMode)=="1") {
            interior_=std::make_unique<TerminalInterior>();interior_->init(ctx);return;
        }
        plot_=ctx.plot();
        // Preserve metre-sized models, arrange their centres from plot dimensions.
        sx_=plot_.width/160.0f; sz_=plot_.depth/100.0f;
        int view=0; std::ifstream(ctx.assetPath("assets/report-view.txt")) >> view;
        marker_=view==1; reversed_=view==2; direct_=view==4;
        parentYaw_=view==3?12.0f:kTerminalYaw;
        if(list_) glDeleteLists(list_,1);
        list_=glGenLists(1); glNewList(list_,GL_COMPILE); drawAirport(); glEndList();
        // Walls are solid but entrances and the central gate corridor remain clear.
        collider(ctx,-18,23,42,17,8,true);
        collider(ctx,66,-26,7,7,16,false);
        collider(ctx,-61,-18,27,23,7,true,18,true);
        collider(ctx,55,-5,26,20,5,true);
        collider(ctx,20,23,23,15,5,true);
        collider(ctx,56,28,26,17,14,true);
        // East-side stairs provide a walkable route onto the raised boarding deck.
        auto deck=[&](float x,float z,float w,float d) {
            ctx.addCollider({(x-w/2)*sx_,1.54f,(z-d/2)*sz_},
                            {(x+w/2)*sx_,1.76f,(z+d/2)*sz_});
        };
        deck(-7.65f,9,68.7f,4);
        for(int i=0;i<7;++i) {
            float x=32.3f-i*.9f,h=(i+1)*1.76f/7;
            ctx.addCollider({(x-.45f)*sx_,0,7.6f*sz_},{(x+.45f)*sx_,h,10.4f*sz_});
        }
        for(int i=0;i<3;++i) {
            float stand=-30+i*25;
            deck(stand-8,-.65f,2.4f,15.3f);
            deck(stand-4.7f,-8.3f,6.6f,2.4f);
        }
        ctx.log("Team 17 Airport: expanded static Phase 1, six buildings, three aircraft and ground services");
    }
    void draw(const Context& ctx) const override {
        if(interior_){interior_->draw(ctx);return;}
        if(kUseDisplayList && !direct_ && !reversed_) glCallList(list_); else drawAirport();
        if(marker_) {
            MatrixScope m;glTranslatef(-28.6832f*sx_,9.63192f,23.7448f*sz_);
            glDisable(GL_LIGHTING);color(1,.12f,.30f);shapes::sphere(.20f,12,8);glEnable(GL_LIGHTING);
        }
    }
    void onKey(int key) override {
        if(interior_){interior_->onKey(key);return;}
        if(key=='l') direct_=!direct_;
        if(key=='m') marker_=!marker_;
        if(key=='o') reversed_=!reversed_;
    }
    void reset() override {if(interior_)interior_->reset();direct_=false;marker_=false;reversed_=false;}
private:
    std::unique_ptr<TerminalInterior> interior_;
    PlotInfo plot_;float sx_=1,sz_=1;GLuint list_=0;
    bool direct_=false,marker_=false,reversed_=false;float parentYaw_=0;
    Placement at(float x,float z,float yaw=0) const {return {x*sx_,0,z*sz_,yaw};}
    template<typename F> void place(Placement p,F fn) const {
        MatrixScope m;glTranslatef(p.x,p.y,p.z);glRotatef(p.yaw,0,1,0);fn();
    }
    void collider(Context& c,float x,float z,float w,float d,float h,bool door,
                  float opening=4.4f,bool rearDoor=false) {
        const float cx=x*sx_,cz=z*sz_;
        if(rearDoor) {
            c.addCollider({cx-w/2,0,cz-d/2},{cx-opening/2,h,cz-d/2+.3f});
            c.addCollider({cx+opening/2,0,cz-d/2},{cx+w/2,h,cz-d/2+.3f});
        } else c.addCollider({cx-w/2,0,cz-d/2},{cx+w/2,h,cz-d/2+.3f});
        c.addCollider({cx-w/2,0,cz-d/2},{cx-w/2+.3f,h,cz+d/2});
        c.addCollider({cx+w/2-.3f,0,cz-d/2},{cx+w/2,h,cz+d/2});
        if(door) {
            c.addCollider({cx-w/2,0,cz+d/2-.3f},{cx-opening/2,h,cz+d/2});
            c.addCollider({cx+opening/2,0,cz+d/2-.3f},{cx+w/2,h,cz+d/2});
        } else c.addCollider({cx-w/2,0,cz+d/2-.3f},{cx+w/2,h,cz+d/2});
    }
    void terminal() const {
        // Level 1 building -> Level 2 floor -> Level 3 window module -> glass/frame.
        color(.87f,.86f,.79f);box(0,.15f,0,41.6f,.3f,16.6f);
        color(.77f,.81f,.79f);box(0,4,-8.35f,42,8,.3f);
        box(-20.85f,4,0,.3f,8,17);box(20.85f,4,0,.3f,8,17);
        facadeWithDoor(42,8,8.35f,3.2f);
        for(int floor=0;floor<2;++floor) {
            MatrixScope level;glTranslatef(0,2+3.6f*floor,0);
            for(int i=0;i<12;++i) for(int side:{-1,1}) {
                if(floor==0 && side==1 && (i==5 || i==6)) continue; // Clear lobby entrance.
                MatrixScope leaf;glTranslatef(-18.7f+i*3.4f,0,side*8.55f);
                if(side<0) glRotatef(180,0,1,0);
                windowModule();
            }
            color(.82f,.84f,.79f);box(0,1.4f,0,42.4f,.22f,17.4f);
        }
        color(.13f,.31f,.35f);box(0,8.1f,0,44,.4f,19);
        for(int i=0;i<7;++i) {color(.94f,.63f,.19f);box(-18+i*6,8.6f,0,.20f,.6f,19);}
        // Human-scale open lobby beneath a cantilever canopy.
        color(.14f,.27f,.31f);box(0,3.3f,10.4f,14,.25f,4);
        for(int sign:{-1,1}) box(sign*6.5f,1.6f,11.4f,.22f,3.2f,.22f);
        door();
        for(int i=0;i<5;++i) place({-14+i*7.0f,.32f,5,180},[]{bench();});
    }
    void door() const {
        MatrixScope m;glTranslatef(-1.4f,1.15f,8.8f);
        // Local centre at origin; hinge p=(-0.8,0,0).
        glTranslatef(-.8f,0,0); // T(p)
        glRotatef(kDoorAngle,0,1,0); // R
        glTranslatef(.8f,0,0); // T(-p)
        color(.15f,.42f,.47f);box(0,0,0,1.6f,2.3f,.12f);
        color(.97f,.72f,.22f);box(.55f,0,.10f,.08f,.5f,.08f);
    }
    void tower() const {
        color(.79f,.82f,.77f);box(0,.2f,0,10,.4f,10);
        // Column-major shear: x' = x + .12 y (optional arbitrary matrix).
        {MatrixScope m;const GLfloat shear[16]={1,0,0,0,.12f,1,0,0,0,0,1,0,0,0,0,1};
         glMultMatrixf(shear);color(.71f,.75f,.72f);box(-1,8,0,4,16,4);}
        color(.13f,.32f,.38f);box(1,17.2f,0,9,3.0f,8);
        color(.88f,.88f,.78f);box(1,15.7f,0,10,.3f,9);box(1,18.9f,0,10,.4f,9);
        for(int i=0;i<5;++i) {color(.84f,.85f,.76f);box(-3+i*2,17.2f,4.05f,.13f,3.2f,.16f);}
        {MatrixScope m;glTranslatef(1,19.1f,0);color(.93f,.65f,.18f);revolvedBeacon();}
        color(.36f,.40f,.40f);box(1,22,0,.15f,3,.15f);
        for(int s:{-1,1}) {MatrixScope m;glTranslatef(1,22.4f,0);glRotatef(s*35.0f,0,0,1);box(0,.6f,0,.12f,1.2f,.12f);}
        color(.09f,.24f,.29f);box(0,1.1f,3.55f,1.3f,2.2f,.12f);
    }
    void hangar() const {
        // Both ends open: landside maintenance access and a runway-facing exit.
        color(.79f,.81f,.77f);box(0,.15f,0,27,.3f,23);
        box(-13.3f,3.5f,0,.4f,7,23);box(13.3f,3.5f,0,.4f,7,23);
        {MatrixScope m;glTranslatef(0,7,0);glScalef(13.7f,4,11.7f);color(.34f,.46f,.49f);barrelRoof();}
        for(int end:{-1,1}) {
            color(.79f,.81f,.77f);
            box(-11.25f,3.3f,end*11.3f,4.5f,6.6f,.4f);
            box(11.25f,3.3f,end*11.3f,4.5f,6.6f,.4f);
            box(0,6.8f,end*11.3f,27,.4f,.4f);
            // Sliding leaves are parked against the jambs; no panel in the gap.
            for(int side:{-1,1}) {
                color(.12f,.28f,.34f);box(side*11.2f,3.35f,end*11.6f,3.8f,6.4f,.20f);
                for(int rib=0;rib<6;++rib) {
                    color(.47f,.59f,.59f);box(side*11.2f-1.5f+rib*.6f,3.35f,end*11.73f,.05f,6.2f,.04f);
                }
            }
            color(.94f,.67f,.23f);box(0,6.95f,end*11.8f,27,.15f,.22f);
            for(int i=0;i<5;++i)box(-7+i*3.5f,.315f,end*10.9f,1.8f,.025f,.15f);
        }
        place({0,7.4f,-11.95f,180},[]{sign("HANGAR",0,0,0,.18f);});
    }
    void cargo() const {
        color(.79f,.80f,.72f);box(0,.15f,0,26,.3f,20);
        box(0,2.5f,-9.8f,26,5,.4f);box(-12.8f,2.5f,0,.4f,5,20);box(12.8f,2.5f,0,.4f,5,20);
        color(.14f,.32f,.36f);box(0,5.2f,0,27,.5f,21);
        for(int i=0;i<4;++i) {color(.85f,.53f,.19f);box(-9+i*6,2.4f,10,4.3f,4.5f,.20f);}
        for(int i=0;i<3;++i) {color(.28f,.43f,.46f);box(-8+i*8,1.0f,6,2.5f,2,2);}
        color(.94f,.71f,.22f);box(0,5.6f,10.6f,18,.4f,.3f);
    }
    void aircraft() const {
        // Aircraft -> left/right wing group -> engine/windows/pylons.
        color(.88f,.90f,.87f);
        {MatrixScope m;glScalef(1.6f,1.6f,11);shapes::sphere(1,16,10);}
        color(.06f,.25f,.31f);box(0,.65f,8.6f,1.4f,.55f,1.3f);
        for(int s:{-1,1}) {
            MatrixScope assembly;glScalef(static_cast<float>(s),1,1);
            color(.77f,.82f,.80f);wing();
            {MatrixScope engine;glTranslatef(4,-.85f,-1.2f);glRotatef(90,1,0,0);
             color(.19f,.32f,.37f);shapes::cylinder(.65f,2.2f,12);
             color(.04f,.08f,.11f);shapes::disk(.51f,12);}
            for(int i=0;i<8;++i) {MatrixScope leaf;glTranslatef(1.52f,.3f,-6+i*1.65f);color(.05f,.25f,.33f);shapes::sphere(.18f,6,4);}
        }
        color(.94f,.61f,.15f);
        {MatrixScope tail;glTranslatef(0,1.1f,-8);glRotatef(90,0,0,1);glScalef(.50f,1,.65f);wing();}
        for(int s:{-1,1}) {color(.14f,.18f,.20f);box(s*1.25f,-1.8f,-2,.35f,1.7f,.3f);box(s*1.25f,-2.6f,-2,.65f,.65f,.8f);}
        box(0,-2.0f,6,.3f,1.3f,.3f);box(0,-2.55f,6,.45f,.5f,.65f);
    }
    void sculpture() const {
        color(.40f,.48f,.46f);box(0,.35f,0,5,.7f,5);
        color(.92f,.67f,.22f);box(0,2.7f,0,.55f,4.7f,.55f);
        {MatrixScope m;glTranslatef(0,5.2f,0);glRotatef(-14,1,0,0);glScalef(.4f,.4f,.4f);aircraft();}
    }
    void barrier() const {
        color(.20f,.35f,.37f);box(0,.7f,0,.5f,1.4f,.5f);
        MatrixScope m;glTranslatef(2.2f,1.35f,0);
        const float angle=kBarrierAngle;
        glTranslatef(-2.2f,0,0); // T(p)
        glRotatef(angle,0,0,1); // R
        glTranslatef(2.2f,0,0); // T(-p), p=(-2.2,0,0)
        color(.94f,.69f,.20f);box(0,0,0,4.4f,.20f,.20f);
        for(int i=0;i<4;++i) {color(.17f,.26f,.28f);box(-1.5f+i,0,.11f,.35f,.21f,.03f);}
    }
    void mathExhibit() const {
        MatrixScope m;
        if(reversed_) {glRotatef(30,0,1,0);glTranslatef(-32*sx_,11,30*sz_);}
        else {glTranslatef(-32*sx_,11,30*sz_);glRotatef(30,0,1,0);}
        // M=T(-32,11,30) Ry(30) T(p) Rx(-20) T(-p) S(.8,.5,1).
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
        pavement(-1.5f,45,6,10);           // Shared 10 m city gate.
        pavement(34.75f,43,66.5f,6);        // Across the passenger frontage.
        pavement(74,28.5f,6,17);           // East of the hotel.
        pavement(55.5f,14,25,6);           // Behind hotel, in front of cargo.
        pavement(55,8,26,6);               // Loading apron meets the shutters.
        for(int bend=0;bend<2;++bend) {
            color(.22f,.28f,.30f);glNormal3f(0,1,0);glBegin(GL_QUAD_STRIP);
            for(int i=0;i<=18;++i) {
                const float a=kPi*.5f*i/18;
                for(float radius:{3.0f,9.0f}) {
                    const float x=68+radius*(bend==0?std::sin(a):std::cos(a));
                    const float z=bend==0?37+radius*std::cos(a):20-radius*std::sin(a);
                    glVertex3f(x*sx_,.16f,z*sz_);
                }
            }
            glEnd();
        }
        color(.95f,.77f,.25f);
        for(int i=0;i<13;++i)box((4+i*5)*sx_,.18f,43*sz_,2.5f*sx_,.02f,.12f*sz_);
        for(int i=0;i<4;++i)box(74*sx_,.18f,(21+i*4)*sz_,.12f*sx_,.02f,2*sz_);
        for(int i=0;i<5;++i)box((44+i*5)*sx_,.18f,14*sz_,2.5f*sx_,.02f,.12f*sz_);
        for(int bend=0;bend<2;++bend) {
            glNormal3f(0,1,0);glBegin(GL_QUAD_STRIP);
            for(int i=0;i<=18;++i) {
                const float a=kPi*.5f*i/18;
                for(float radius:{5.94f,6.06f}) {
                    float x=68+radius*(bend==0?std::sin(a):std::cos(a));
                    float z=bend==0?37+radius*std::cos(a):20-radius*std::sin(a);
                    glVertex3f(x*sx_,.19f,z*sz_);
                }
            }
            glEnd();
        }
        // Mark loading bays; trucks park clear of the through lane at z=14.
        color(.89f,.88f,.75f);
        for(float x:{43.0f,49.0f,55.0f,61.0f,67.0f})box(x*sx_,.19f,8*sz_,.10f*sx_,.02f,5.5f*sz_);
        // Crossings connect the visitor gate and the hotel drop-off to sidewalks.
        color(.96f,.95f,.84f);
        for(float x:{3.25f,56.0f})for(int i=0;i<7;++i)
            box(x*sx_,.215f,(40.35f+i*.88f)*sz_,2.8f*sx_,.025f,.42f*sz_);
        color(.20f,.34f,.37f);box(66*sx_,1.8f,37*sz_,.12f,3.6f,.12f);
        place(at(68,37),[]{sign("CARGO",0,3.8f,0,.18f);});
    }

    void drawAirport() const {
        // Ground cells follow the actual plot dimensions; no empty large rectangle.
        const int nx=static_cast<int>(std::ceil(plot_.width/10));
        const int nz=static_cast<int>(std::ceil(plot_.depth/10));
        const float tw=plot_.width/nx,td=plot_.depth/nz;
        for(int i=0;i<nx;++i) for(int j=0;j<nz;++j) {
            const bool alt=(i+j)%2; color(alt?.39f:.42f,alt?.49f:.51f,alt?.38f:.40f);
            box(-plot_.width/2+(i+.5f)*tw,-.07f,-plot_.depth/2+(j+.5f)*td,tw,.12f,td);
        }
        // Airside: runway behind all buildings, with threshold bars and edge lights.
        color(.17f,.23f,.26f);box(0,.025f,-39*sz_,plot_.width-10,.05f,12);
        color(.91f,.91f,.80f);
        for(int i=-6;i<=6;++i)box(i*10*sx_,.065f,-39*sz_,4,.025f,.25f);
        for(int end:{-1,1})for(int i=0;i<5;++i)box(end*67*sx_,.07f,(-43+i*2)*sz_,5,.025f,.8f);
        for(int side:{-1,1})for(int i=-7;i<=7;++i) {
            if(side==1 && (i==-7 || i==-6))continue; // Keep hangar exit clear.
            place(at(i*10,-39+side*6.3f),[]{runwayLamp();});
        }
        // Direct runway-facing hangar apron and a marked holding line.
        color(.48f,.55f,.53f);box(-61*sx_,.04f,-30.8f*sz_,20,.08f,6.4f);
        color(.94f,.76f,.27f);box(-61*sx_,.095f,-30.8f*sz_,.16f,.025f,6);
        box(-61*sx_,.10f,-31.9f*sz_,18,.025f,.14f);
        for(int i=0;i<12;++i)box((-69+i*1.4f)*sx_,.10f,-31.5f*sz_,.75f,.025f,.12f);
        // Three distinct parking stands and a continuous taxiway.
        color(.52f,.57f,.55f);box(-7*sx_,.02f,-11*sz_,100,.04f,35);
        color(.45f,.51f,.50f);box(9*sx_,.03f,-27*sz_,100,.06f,9);
        box(-40*sx_,.03f,-22*sz_,10,.06f,26);
        color(.94f,.76f,.27f);box(9*sx_,.08f,-27*sz_,97,.025f,.14f);
        for(int i=0;i<3;++i) {
            const float x=-30+i*25;
            color(.93f,.77f,.28f);box(x*sx_,.08f,-11*sz_,.12f,.025f,25);
            box(x*sx_,.08f,1*sz_,18,.025f,.12f);
            color(.84f,.85f,.75f);box((x-10)*sx_,.075f,-11*sz_,.10f,.02f,26);
            place({x*sx_,2.262f,-13*sz_,0},[&]{MatrixScope m;glScalef(.78f,.78f,.78f);aircraft();});
            // Dedicated tug with two linked baggage carts beside each aircraft.
            place(at(x+8,-3),[]{serviceTruck(0);});
            for(int cart=0;cart<2;++cart)place(at(x+8,-7-cart*3),[]{baggageCart();});
            place(at(x+4,1,180),[]{passengerStairs();});
        }
        // Terminal rear concourse connects all three jet bridges.
        place({-8*sx_,0,9*sz_,90},[]{coveredCorridor(68,4);});
        place({-18*sx_,0,13*sz_,0},[]{coveredCorridor(4,4);});
        for(int i=0;i<3;++i) {
            const float stand=-30+i*25;
            place({(stand-8)*sx_,0,-.65f*sz_,0},[]{coveredCorridor(15.3f);});
            place({(stand-4.7f)*sx_,0,-8.3f*sz_,90},[]{coveredCorridor(6.6f);});
            place(at(stand-8,4.2f),[i]{sign("GATE "+std::to_string(i+1),0,3.95f,0,.13f);});
        }
        // Aircraft hangar, service road, back-of-field tower and fuel facilities.
        place(at(-61,-18),[&]{hangar();});
        place(at(66,-26),[&]{tower();});
        color(.47f,.52f,.50f);box(58*sx_,.025f,-14*sz_,35,.05f,34);
        color(.64f,.66f,.57f);box(43*sx_,.065f,-25*sz_,22,.05f,8);
        for(int row=0;row<2;++row)for(int col=0;col<3;++col) {
            MatrixScope tank;glTranslatef((36+col*7)*sx_,.10f,(-27+row*4)*sz_);
            color(.76f,.81f,.77f);shapes::cylinder(1.35f,2.8f,12);
            color(.93f,.68f,.24f);box(0,1.9f,0,2.75f,.2f,.14f);
        }
        place(at(55,-5),[&]{cargo();sign("CARGO",0,6.0f,10.8f,.16f);});
        for(float x:{46.0f,52.0f,64.0f})place(at(x,8),[]{serviceTruck(1);});
        place(at(28,-24,90),[]{serviceTruck(2);});
        place(at(-42,-20),[]{serviceTruck(1);});
        place(at(37,6,180),[]{serviceTruck(3);});
        // Landside: original terminal plus CIP lounge and four-storey hotel.
        place(at(-18,23,parentYaw_),[&]{terminal();sign("AP AIRPORT",0,9.1f,9.6f,.21f);});
        place(at(20,23),[]{cipLounge();});
        place(at(56,28),[]{airportHotel();});
        place({20*sx_,0,13*sz_,0},[]{coveredCorridor(5,3);});
        for(int i=0;i<7;++i) {
            const float h=(i+1)*1.76f/7;
            color(.76f,.79f,.71f);box((32.3f-i*.9f)*sx_,h/2,9*sz_,.9f,h,2.8f);
        }
        color(.58f,.66f,.63f);box(26.2f*sx_,1.65f,9*sz_,1,.22f,2.8f);
        sign("GATES",35*sx_,2.0f,10.5f*sz_,.13f);
        // Continuous visitor route: wide entrance spine, CIP and hotel forecourts.
        color(.79f,.77f,.66f);box(3.25f*sx_,.04f,42*sz_,3,.08f,16*sz_);
        box(0,.045f,38*sz_,plot_.width-12,.09f,4);
        box(-18*sx_,.045f,35*sz_,5,.09f,6);
        box(20*sx_,.045f,35*sz_,5,.09f,6);
        box(56*sx_,.045f,38.5f*sz_,5,.09f,4);
        // Side route connects the hangar without cutting through parking stalls.
        box(-44*sx_,.045f,18.5f*sz_,3,.09f,39);
        box(-53*sx_,.045f,0,21,.09f,3);
        box(-61*sx_,.045f,-3*sz_,4,.09f,6);
        box(78.5f*sx_,.05f,16*sz_,1.8f,.10f,62);
        box(35*sx_,.045f,23.5f*sz_,3,.09f,29);
        box(34*sx_,.045f,9*sz_,4,.09f,3);
        // Marked short-stay parking on the west and hotel drop-off on the east.
        color(.36f,.43f,.43f);box(-62*sx_,.025f,24*sz_,28,.05f,21);
        for(int i=0;i<6;++i) {
            color(.88f,.88f,.76f);box((-75+i*5)*sx_,.075f,24*sz_,.1f,.025f,19);
            if(i<5)place(at(-72.5f+i*5,19,i%2?180:0),[]{MatrixScope m;glScalef(.82f,.82f,.82f);serviceTruck(0);});
        }
        color(.34f,.42f,.43f);box(54.5f*sx_,.025f,48.75f*sz_,31,.05f,2.1f);
        for(int i=0;i<6;++i) {
            color(.88f,.88f,.76f);box((40+i*6)*sx_,.075f,48.75f*sz_,.10f,.025f,2.0f);
            if(i<4)place(at(43+i*6,48.75f,90),[]{MatrixScope m;glScalef(.75f,.75f,.75f);serviceTruck(0);});
        }
        place(at(11,40),[&]{barrier();});
        place(at(-12,43),[&]{sculpture();});
        for(int i=0;i<10;++i)place(at(-68+i*15,40.5f,i%2?180:0),[i]{MatrixScope m;float f=1+.05f*(i%3);glScalef(f,1,f);bollard();});
        for(int i=0;i<6;++i)place(at(-64+i*23,35.5f,i%2?180:0),[]{bench();});
        for(int i=0;i<6;++i)place(at(-71+i*21,i<4?46:48.5f,i%2?25:-25),[]{treeBranch(3,1.5f);});
        // Low planters and solar shelters add detail without blocking sightlines.
        for(int i=0;i<4;++i) {
            color(.73f,.72f,.62f);box((-68+i*20)*sx_,.25f,42*sz_,3,.5f,1.2f);
            color(.24f,.43f,.30f);box((-68+i*20)*sx_,.62f,42*sz_,2.8f,.3f,1.0f);
        }
        for(int i=0;i<5;++i)place(at(43+i*6,48,90),[]{
            color(.50f,.58f,.56f);box(0,3,-1,.12f,6,.12f);box(0,3,1,.12f,6,.12f);
            MatrixScope m;glTranslatef(0,6,0);glRotatef(-18,1,0,0);color(.08f,.23f,.32f);box(0,0,0,3.5f,.12f,5);
        });
        // Original mathematical demonstration remains reproducible on terminal roof.
        color(.24f,.34f,.36f);box(-32*sx_,9.6f,30*sz_,.25f,2.8f,.25f);
        mathExhibit();
        cargoAccessRoad();
    }
};
} // namespace team17
CITYLAB_REGISTER_ZONE(team17::AirportZone);
