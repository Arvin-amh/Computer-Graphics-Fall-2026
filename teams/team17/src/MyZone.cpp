// Team 17: AP Regional Airport. Phase 1: every object is static.
#include "AirportGeometry.h"
#include <array>
#include <fstream>
namespace team17 {

constexpr bool kUseDisplayList=true;
constexpr float kTerminalYaw=0.0f; // Change only this parent to demonstrate hierarchy.
constexpr float kDoorAngle=-32.0f;
constexpr float kBarrierAngle=58.0f;

class AirportZone : public Zone {
public:
    void init(Context& ctx) override {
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
        collider(ctx,23,22,7,7,16,false);
        collider(ctx,-56,-6,27,23,7,true);
        collider(ctx,55,19,26,20,5,true);
        ctx.log("Team 17 Airport: static Phase 1, four buildings, runway and aircraft");
    }
    void draw(const Context&) const override {
        if(kUseDisplayList && !direct_ && !reversed_) glCallList(list_); else drawAirport();
        if(marker_) {
            MatrixScope m;glTranslatef(-28.6832f*sx_,9.63192f,23.7448f*sz_);
            glDisable(GL_LIGHTING);color(1,.12f,.30f);shapes::sphere(.20f,12,8);glEnable(GL_LIGHTING);
        }
    }
    void onKey(int key) override {
        if(key=='l') direct_=!direct_;
        if(key=='m') marker_=!marker_;
        if(key=='o') reversed_=!reversed_;
    }
    void reset() override {direct_=false;marker_=false;reversed_=false;}
private:
    PlotInfo plot_;float sx_=1,sz_=1;GLuint list_=0;
    bool direct_=false,marker_=false,reversed_=false;float parentYaw_=0;
    Placement at(float x,float z,float yaw=0) const {return {x*sx_,0,z*sz_,yaw};}
    template<typename F> void place(Placement p,F fn) const {
        MatrixScope m;glTranslatef(p.x,p.y,p.z);glRotatef(p.yaw,0,1,0);fn();
    }
    void collider(Context& c,float x,float z,float w,float d,float h,bool door) {
        const float cx=x*sx_,cz=z*sz_;
        c.addCollider({cx-w/2,0,cz-d/2},{cx+w/2,h,cz-d/2+.3f});
        c.addCollider({cx-w/2,0,cz-d/2},{cx-w/2+.3f,h,cz+d/2});
        c.addCollider({cx+w/2-.3f,0,cz-d/2},{cx+w/2,h,cz+d/2});
        if(door) {
            c.addCollider({cx-w/2,0,cz+d/2-.3f},{cx-2.2f,h,cz+d/2});
            c.addCollider({cx+2.2f,0,cz+d/2-.3f},{cx+w/2,h,cz+d/2});
        } else c.addCollider({cx-w/2,0,cz+d/2-.3f},{cx+w/2,h,cz+d/2});
    }
    void terminal() const {
        // Level 1 building -> Level 2 floor -> Level 3 window module -> glass/frame.
        color(.87f,.86f,.79f);box(0,.15f,0,42,.3f,17);
        color(.77f,.81f,.79f);box(0,4,-8.35f,42,8,.3f);
        box(-20.85f,4,0,.3f,8,17);box(20.85f,4,0,.3f,8,17);
        for(int floor=0;floor<2;++floor) {
            MatrixScope level;glTranslatef(0,2+3.6f*floor,0);
            for(int i=0;i<12;++i) for(int side:{-1,1}) {
                MatrixScope leaf;glTranslatef(-18.7f+i*3.4f,0,side*8.55f);
                if(side<0) glRotatef(180,0,1,0);
                windowModule();
            }
            color(.82f,.84f,.79f);box(0,1.4f,0,42,.22f,17.3f);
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
        MatrixScope m;glTranslatef(-1.6f,1.15f,8.8f);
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
        color(.79f,.81f,.77f);box(0,.15f,0,27,.3f,23);
        box(-13.3f,3,0,.4f,6,23);box(13.3f,3,0,.4f,6,23);box(0,3,-11.3f,27,6,.4f);
        {MatrixScope m;glTranslatef(0,6,0);glScalef(13.7f,4,11.7f);color(.34f,.46f,.49f);barrelRoof();}
        for(int i=0;i<6;++i) {color(.93f,.66f,.22f);box(-11+i*4.4f,6.2f,11.85f,.18f,.4f,.18f);}
        color(.16f,.28f,.32f);box(-10.0f,2.7f,11.4f,6,5.4f,.25f);box(10.0f,2.7f,11.4f,6,5.4f,.25f);
    }
    void cargo() const {
        color(.79f,.80f,.72f);box(0,.15f,0,26,.3f,20);
        box(0,2.5f,-9.8f,26,5,.4f);box(-12.8f,2.5f,0,.4f,5,20);box(12.8f,2.5f,0,.4f,5,20);
        color(.14f,.32f,.36f);box(0,5.2f,0,27,.5f,21);
        for(int i=0;i<4;++i) {color(.85f,.53f,.19f);box(-9+i*6,2.4f,10,4.3f,4.5f,.20f);}
        for(int i=0;i<3;++i) {color(.28f,.43f,.46f);box(-8+i*8,1.0f,13,2.5f,2,2);}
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
    void drawAirport() const {
        // Fully subdivided ground: each tile is at most 10 m on either side.
        int nx=static_cast<int>(std::ceil(plot_.width/10)),nz=static_cast<int>(std::ceil(plot_.depth/10));
        float tw=plot_.width/nx,td=plot_.depth/nz;
        for(int i=0;i<nx;++i) for(int j=0;j<nz;++j) {
            const bool alt=(i+j)%2; color(alt?.43f:.46f,alt?.52f:.54f,alt?.40f:.43f);
            box(-plot_.width/2+(i+.5f)*tw,-.07f,-plot_.depth/2+(j+.5f)*td,tw,.12f,td);
        }
        color(.20f,.26f,.28f);box(0,.025f,-35*sz_,plot_.width-10,.05f,18);
        for(int i=-6;i<=6;++i) {color(.93f,.92f,.79f);box(i*10*sx_,.065f,-35*sz_,4,.025f,.32f);}
        for(int side:{-1,1}) for(int i=-7;i<=7;++i) place(at(i*10,-35+side*9.3f),[]{runwayLamp();});
        color(.52f,.57f,.55f);box(0,.02f,-7*sz_,55,.04f,29);
        color(.47f,.52f,.50f);box(38*sx_,.03f,-18*sz_,12,.06f,34);
        box(29.5f*sx_,.035f,-7*sz_,9,.07f,8);
        // Service/fuel compound fills the otherwise empty rear-right quadrant.
        color(.64f,.66f,.57f);box(60*sx_,.025f,-12*sz_,24,.05f,20);
        for(int row=0;row<2;++row) for(int col=0;col<3;++col) {
            MatrixScope tank;glTranslatef((53+col*7)*sx_,.06f,(-17+row*10)*sz_);
            color(.74f,.80f,.77f);shapes::cylinder(2,3,12);
            color(.94f,.66f,.21f);box(0,1.8f,0,4.05f,.2f,.18f);
            color(.23f,.37f,.40f);box(0,3.15f,0,.7f,.3f,.7f);
        }
        color(.77f,.74f,.63f);box(72*sx_,.04f,-1*sz_,3,.08f,24);
        // Stand grid and taxiline break large paved areas into smaller zones.
        for(int i=-2;i<=2;++i) {color(.94f,.76f,.27f);box(i*11.0f,.07f,-7*sz_,.12f,.025f,28);}
        color(.94f,.76f,.27f);box(38*sx_,.08f,-18*sz_,.12f,.025f,32);
        // Connected pedestrian spine plus paths to all four entrances.
        color(.77f,.74f,.63f);box(0,.04f,42*sz_,7,.08f,16*sz_);
        box(0,.045f,36*sz_,plot_.width-12,.09f,4);
        for(auto p:std::array<glm::vec3,4>{{{-18,4.5f,33.75f},{23,10.5f,30.75f},{-56,30.5f,20.75f},{55,7,32.5f}}})
            box(p.x*sx_,.045f,p.z*sz_,4,.09f,p.y*sz_);
        place(at(-18,23,parentYaw_),[&]{terminal();});
        place(at(23,22),[&]{tower();});place(at(-56,-6),[&]{hangar();});place(at(55,19),[&]{cargo();});
        place({4*sx_,2.9f,-7*sz_,90},[&]{aircraft();});
        place(at(-12,41),[&]{sculpture();});place(at(11,37),[&]{barrier();});
        // Reused human-scale details, with varied orientation and scale.
        for(int i=0;i<10;++i) place(at(-68+i*15,39,i%2?180:0),[i]{MatrixScope m;float s=1+.05f*(i%3);glScalef(s,1,s);bollard();});
        for(int i=0;i<6;++i) place(at(-64+i*23,33,i%2?180:0),[]{bench();});
        for(int i=0;i<6;++i) place(at(-71+i*28,45,i%2?25:-25),[]{treeBranch(3,1.5f);});
        // Solar canopies show rotation about a non-y axis.
        for(int i=0;i<6;++i) place(at(49+i*3.5f,8),[]{color(.51f,.58f,.56f);box(0,3,-1,.12f,6,.12f);box(0,3,1,.12f,6,.12f);MatrixScope m;glTranslatef(0,6,0);glRotatef(-18,1,0,0);color(.08f,.23f,.32f);box(0,0,0,3,.12f,5);});
        // Root-wing display: an authored geometry and a vertex-validation exhibit.
        color(.24f,.34f,.36f);box(-32*sx_,9.6f,30*sz_,.25f,2.8f,.25f);
        mathExhibit();
    }
};
} // namespace team17
CITYLAB_REGISTER_ZONE(team17::AirportZone);
