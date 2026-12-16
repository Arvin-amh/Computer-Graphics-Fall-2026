#include <citylab/CityLab.h>
#include <array>
#include <cmath>
#include <filesystem>
#include <fstream>

namespace team05 {
using namespace citylab;
constexpr float designWidth=80, designDepth=100, stageZ=-35, rowRise=.24f, rowPitch=1.8f, bankYaw=12;
constexpr int seatsPerRow=12, rowCount=8, treeDepth=2;
constexpr float pi = 3.14159265359f;
struct Color { float r, g, b; };
constexpr Color ink{.08f,.10f,.18f}, pink{.95f,.48f,.68f}, purple{.52f,.30f,.76f}, gold{.93f,.73f,.37f};
constexpr std::array<Color,6> eras{{purple,{.72f,.08f,.12f},pink,{.25f,.65f,.85f},ink,{.12f,.18f,.42f}}};
void color(Color c) { glColor3f(c.r,c.g,c.b); }
void box(float x,float y,float z,float w,float h,float d,Color c) {
    glPushMatrix(); glTranslatef(x,y,z); color(c); shapes::box(w,h,d); glPopMatrix();
}
// Closed regular prism: n side quads and two complete polygon caps.
// Local rings are counterclockwise viewed from above; normals point outward.
void prism(int n,float radius,float height) {
    glNormal3f(0,1,0);
    glBegin(GL_QUADS);
    for(int i=0;i<n;++i) {
        float a=2*pi*i/n,b=2*pi*(i+1)/n,m=(a+b)/2;
        glNormal3f(std::cos(m),0,std::sin(m));
        glVertex3f(radius*std::cos(a),0,radius*std::sin(a));
        glVertex3f(radius*std::cos(a),height,radius*std::sin(a));
        glVertex3f(radius*std::cos(b),height,radius*std::sin(b));
        glVertex3f(radius*std::cos(b),0,radius*std::sin(b));
    }
    glEnd();
    for(int top=0;top<2;++top) {
        glNormal3f(0,top?1.f:-1.f,0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0,top?height:0,0);
        for(int i=0;i<=n;++i) {
            float a=2*pi*(top?n-1-i:i)/n;
            glVertex3f(radius*std::cos(a),top?height:0,radius*std::sin(a));
        }
        glEnd();
    }
}
// Original composites, each reused with distinct placements.
void seat() {
    box(0,.52f,0,.62f,.14f,.62f,purple);
    box(0,.94f,.26f,.62f,.72f,.12f,purple);
    for(float x:{-.23f,.23f}) box(x,.24f,0,.07f,.48f,.44f,ink);
}
void bench() {
    for(int i=0;i<3;++i) box(0,.55f,-.27f+i*.27f,2.4f,.12f,.20f,gold);
    for(float x:{-.85f,.85f}) box(x,.26f,0,.14f,.52f,.8f,ink);
    box(0,.95f,.38f,2.4f,.55f,.12f,gold);
}
void fixture() {
    box(0,0,0,.5f,.22f,.5f,ink);
    glPushMatrix(); glRotatef(25,1,0,0); color(ink); shapes::cylinder(.19f,.6f,8);
    glTranslatef(0,.61f,0); color(gold); shapes::disk(.16f,8); glPopMatrix();
}
void tree(int depth,float length) {
    color(gold); shapes::cylinder(.07f*length,length,6);
    glPushMatrix(); glTranslatef(0,length,0);
    if(depth==0) { color(purple); shapes::sphere(.65f,6,4); }
    else for(float angle:{-32.f,32.f}) {
        glPushMatrix(); glRotatef(angle,0,0,1); tree(depth-1,length*.65f); glPopMatrix();
    }
    glPopMatrix();
}
// Revolve profile (r,y) about Y using Ry: (r cos(theta),y,r sin(theta)).
void urn() {
    constexpr float r[]{0,.5f,.75f,.6f,.95f,0}, y[]{0,0,.35f,1.1f,1.35f,1.35f};
    color(pink); glNormal3f(0,1,0); glBegin(GL_QUADS);
    for(int j=0;j<5;++j) for(int i=0;i<12;++i) {
        float a=2*pi*i/12,b=2*pi*(i+1)/12,dr=r[j+1]-r[j],dy=y[j+1]-y[j];
        float len=std::sqrt(dr*dr+dy*dy);
        glNormal3f(dy*std::cos((a+b)/2)/len,-dr/len,dy*std::sin((a+b)/2)/len);
        glVertex3f(r[j]*std::cos(a),y[j],r[j]*std::sin(a));
        glVertex3f(r[j+1]*std::cos(a),y[j+1],r[j+1]*std::sin(a));
        glVertex3f(r[j+1]*std::cos(b),y[j+1],r[j+1]*std::sin(b));
        glVertex3f(r[j]*std::cos(b),y[j],r[j]*std::sin(b));
    } glEnd();
}
// Vertical, front-facing media surface. Texture state is local to this object.
void mediaPanel(GLuint texture,float x,float y,float z,float w,float h) {
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D,texture);
    glDisable(GL_LIGHTING); glColor3f(1,1,1);
    glPushMatrix(); glTranslatef(x,y,z); glScalef(w,h,1);
    glNormal3f(0,0,1); glBegin(GL_QUADS);
    glTexCoord2f(0,0); glVertex3f(-.5f,-.5f,0);
    glTexCoord2f(1,0); glVertex3f(.5f,-.5f,0);
    glTexCoord2f(1,1); glVertex3f(.5f,.5f,0);
    glTexCoord2f(0,1); glVertex3f(-.5f,.5f,0);
    glEnd(); glPopMatrix(); glPopAttrib();
}
void led(float x,float y,float z,float w,float h,float d,Color c) {
    const GLfloat glow[]{c.r*.65f,c.g*.65f,c.b*.65f,1};
    const GLfloat off[]{0,0,0,1};
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,glow);
    box(x,y,z,w,h,d,c);
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,off);
}
void spectator(Color shirt) {
    box(0,.95f,0,.38f,.55f,.26f,shirt);
    for(float x:{-.13f,.13f}) box(x,.59f,-.08f,.13f,.2f,.5f,ink);
    glPushMatrix(); glTranslatef(0,1.395f,0); color({.72f,.48f,.33f});
    shapes::sphere(.17f,6,4); glPopMatrix();
}
class ConcertHall : public Zone {
    PlotInfo plot_; std::array<GLuint,8> lists_{}; float fit_=1;
    GLuint banner_=0,tickets_=0,merch_=0,portrait_=0,concert_=0; bool immediate_=false, order_=false, marker_=false, parentShift_=false;
    void pavilion(Color c,float doorAngle,GLuint sign) const {
        glPushMatrix();
        box(0,.15f,0,14,.3f,10,ink);
        for(float dx:{-6.f,6.f}) for(float dz:{-4.f,4.f}) box(dx,2.4f,dz,.35f,4.8f,.35f,gold);
        box(0,4.9f,0,14.8f,.4f,10.8f,c); box(0,1.2f,-3.9f,12,2.4f,.25f,c);
        for(float dx:{-4.f,4.f}) box(dx,1.4f,2.5f,3,2.8f,.3f,c);
        box(0,1.1f,1,10,.3f,1.8f,gold);
        // Off-center door pivot #1 and #2: T(p) R_y T(-p), p=(-1,0,0).
        glPushMatrix(); glTranslatef(0,1.3f,4);
        glTranslatef(-1,0,0); // T(p): hinge in the door's local frame.
        glRotatef(doorAngle,0,1,0); // R: fixed open angle.
        glTranslatef(1,0,0); // T(-p): return from the hinge frame.
        box(0,0,0,2,2.4f,.12f,ink); glPopMatrix();
        box(0,5.6f,3.8f,9,1.6f,.3f,ink);
        mediaPanel(sign,0,5.6f,3.97f,8.8f,1.45f);
        glPopMatrix();
    }
    void lighting() const {
        // Four static, plot-local washes illuminate the stage and audience at night.
        constexpr GLenum lights[]{GL_LIGHT1,GL_LIGHT2,GL_LIGHT3,GL_LIGHT4};
        for(int i=0;i<4;++i) {
            const GLfloat position[]{-15.f+i*10.f,16.f,-26.f,1.f};
            const GLfloat direction[]{0,-.8f,.6f};
            const Color tint=eras[i];
            const GLfloat diffuse[]{tint.r*.85f,tint.g*.85f,tint.b*.85f,1};
            glEnable(lights[i]);
            glLightfv(lights[i],GL_POSITION,position);
            glLightfv(lights[i],GL_DIFFUSE,diffuse);
            glLightfv(lights[i],GL_SPOT_DIRECTION,direction);
            glLightf(lights[i],GL_SPOT_CUTOFF,50);
            glLightf(lights[i],GL_SPOT_EXPONENT,8);
            glLightf(lights[i],GL_CONSTANT_ATTENUATION,1);
            glLightf(lights[i],GL_LINEAR_ATTENUATION,.015f);
            glLightf(lights[i],GL_QUADRATIC_ATTENUATION,.001f);
        }
    }
    void ground() const {
        box(0,-.12f,0,plot_.width,.24f,plot_.depth,{.25f,.29f,.30f});
        constexpr float tile=10, joint=.15f;
        int ix=0;
        for(float x=-plot_.width/2;x<plot_.width/2;x+=tile,++ix) {
            int iz=0;
            for(float z=-plot_.depth/2;z<plot_.depth/2;z+=tile,++iz) {
                float w=std::min(tile,plot_.width/2-x),d=std::min(tile,plot_.depth/2-z);
                box(x+w/2,.008f,z+d/2,w-joint,.016f,d-joint,(ix+iz)%2?Color{.44f,.44f,.48f}:Color{.39f,.39f,.43f});
            }
        }
    }
    void stage() const {
        // Main stage faces the positive Z entrance: closed octagonal platform.
        glPushMatrix(); glTranslatef(0,0,-35); glScalef(2,1,1); color(ink); prism(8,10,1.5f); glPopMatrix();
        for(int i=0;i<6;++i) {
            box(-15+i*6,7.5f,-42,5.5f,15,.8f,eras[i]);
            // Three unequal scale factors on six independent screen panels.
            glPushMatrix(); glTranslatef(-15+i*6,8,-41.45f); glScalef(4.5f,10,.15f);
            color(i%2?pink:ink); shapes::box(1,1,1); glPopMatrix();
            mediaPanel(portrait_,-15+i*6,8,-41.35f,4.35f,6.2f);
        }
        // Wide tour header and two jumbotrons face the audience.
        mediaPanel(concert_,0,8,-41.1f,16,12);
        box(0,16.3f,-42,37,2,.8f,ink);
        mediaPanel(banner_,0,16.3f,-41.57f,35,1.75f);
        for(float x:{-29.f,29.f}) {
            box(x,7.7f,-31,7.8f,10,.5f,ink);
            mediaPanel(x<0?portrait_:concert_,x,7.7f,-30.73f,6.7f,x<0?9.55f:5.025f);
            for(float dx:{-2.6f,2.6f}) box(x+dx,1.35f,-31,.35f,2.7f,.5f,gold);
        }
        // Static overhead rig and multicolour LED outlines.
        for(float x:{-21.f,21.f}) {
            box(x,8.6f,-26,.4f,17.2f,.4f,ink);
            box(x,17.1f,-34,.4f,.4f,16,gold);
        }
        box(0,17.1f,-26,42,.4f,.4f,gold);
        for(int i=0;i<12;++i) {
            glPushMatrix(); glTranslatef(-19.25f+i*3.5f,16.7f,-26); fixture(); glPopMatrix();
        }
        for(float x:{-1.42f,1.42f}) led(x,1.42f,-17,.12f,.09f,24,pink);
        // Each LED follows an actual polygon edge rather than hovering ahead of it.
        for(int i=0;i<4;++i) {
            float a=pi*i/4,b=pi*(i+1)/4;
            float x0=20*std::cos(a),z0=stageZ+10*std::sin(a);
            float x1=20*std::cos(b),z1=stageZ+10*std::sin(b);
            glPushMatrix(); glTranslatef((x0+x1)/2,1.52f,(z0+z1)/2);
            glRotatef(-std::atan2(z1-z0,x1-x0)*180/pi,0,1,0);
            led(0,0,0,std::hypot(x1-x0,z1-z0),.08f,.10f,eras[i]); glPopMatrix();
        }
        box(0,.7f,-17,3,1.4f,24,ink);
        glPushMatrix(); glTranslatef(0,0,-6); color(purple); prism(4,7,1.4f); glPopMatrix();
        box(0,.7f,5,8,1.4f,5,pink);
        box(0,.7f,1.75f,3,1.4f,2.5f,ink); // Diamond-to-secondary-stage connection.
        // Stage access steps, each rise <= 0.35m.
        for(int i=0;i<4;++i) box(0,.175f*(i+1),9.8f-i*.65f,5,.35f*(i+1),.7f,ink);
        for(float x:{-24.f,24.f}) {
            for(float z:{-36.f,-18.f}) {
                box(x,7,z,.6f,14,.6f,ink); box(x,14,z,5,.4f,.4f,gold);
                for(int i=0;i<4;++i) box(x,9.8f-i*.65f,z+.6f,1.1f,.55f,.7f,ink);
                for(int i=0;i<3;++i) { glPushMatrix(); glTranslatef(x-1.6f+i*1.6f,14.3f,z); fixture(); glPopMatrix(); }
            }
        }
    }
    void seating(bool shift) const {
        // Venue -> bank -> row -> 12 seat composites. Parent moves all descendants.
        for(float side:{-1.f,1.f}) {
            glPushMatrix(); glTranslatef(side*17+(shift && side<0?3.f:0.f),0,-4); glRotatef(side*bankYaw,0,1,0);
            for(int row=0;row<rowCount;++row) {
                glPushMatrix(); glTranslatef(0,row*rowRise,row*rowPitch);
                box(0,.12f-row*.12f,0,13,.24f+row*rowRise,1.7f,ink);
                for(int i=0;i<seatsPerRow;++i) { glPushMatrix(); glTranslatef(-5.5f+i, .24f,0); seat();
                    if((i+row)%3==0) spectator(eras[(i+row)%6]);
                    glPopMatrix(); }
                glPopMatrix();
            } glPopMatrix();
        }
    }
    void entrance() const {
        struct PavilionPlacement { float x,doorAngle; Color paint; };
        constexpr std::array<PavilionPlacement,2> pavilions{{{-22,55,pink},{22,-55,purple}}};
        for(size_t i=0;i<pavilions.size();++i) {
            const auto& p=pavilions[i];
            glPushMatrix(); glTranslatef(p.x,0,32);
            pavilion(p.paint,p.doorAngle,i==0?tickets_:merch_); glPopMatrix();
        }
        // Entrance photo kiosks sit beside the promenade, outside the gate strip.
        for(float x:{-8.f,8.f}) {
            box(x,1.65f,39,.2f,3.3f,.3f,ink);
            box(x,3.1f,39,2.4f,3.1f,.25f,ink);
            mediaPanel(x<0?portrait_:concert_,x,3.1f,39.14f,2.f,x<0?2.85f:1.5f);
        }
        // Perimeter rails leave the full central gate clear.
        for(float x:{-38.5f,38.5f}) for(int z=-46;z<=44;z+=6) {
            box(x, .8f,float(z),.12f,1.6f,.12f,gold);
            box(x,1.25f,float(z)+2.5f,.10f,.10f,5,ink);
        }
        // Static diagonal tower braces and a rear structural truss.
        box(0,15,-43,38,.3f,.3f,gold);
        for(float x:{-24.f,24.f}) for(float z:{-36.f,-18.f}) for(int i=0;i<4;++i) {
            glPushMatrix(); glTranslatef(x,2+i*3,z); glRotatef(25,0,0,1);
            box(0,0,0,.12f,3.2f,.12f,gold); glPopMatrix();
        }
        // Column-major shear x'=x+0.25y: decorative ticket canopy fin.
        glPushMatrix(); glTranslatef(22,5.1f,32);
        const GLfloat shear[]{1,0,0,0, .25f,1,0,0, 0,0,1,0, 0,0,0,1};
        glMultMatrixf(shear); box(0,1,0,1,2,7,gold); glPopMatrix();
    }
    void bracelet() const {
        // Friendship bracelet landmark: vertical ring, 16 individually placed beads.
        box(-13,1,43,9,2,2,ink);
        for(float x:{-16.f,-10.f}) box(x,3,43,.3f,4,.3f,gold);
        glPushMatrix(); glTranslatef(-13,5,43); glRotatef(90,1,0,0);
        color(gold); shapes::torus(3,.13f,24,6); glPopMatrix();
        for(int i=0;i<16;++i) {
            float a=2*pi*i/16;
            glPushMatrix(); glTranslatef(-13+3*std::cos(a),5+3*std::sin(a),43);
            color(eras[i%6]); shapes::sphere(.42f,8,5); glPopMatrix();
        }
    }
    void landscape() const {
        for(float x:{-34.f,34.f}) for(float z:{-40.f,-20.f,0.f,20.f,43.f}) {
            box(x,.12f,z,5,.24f,5,{.26f,.39f,.30f});
            glPushMatrix(); glTranslatef(x, .24f,z); tree(2,2); glPopMatrix();
            glPushMatrix(); glTranslatef(x>0?29:-29,0,z); glRotatef(x>0?90.f:-90.f,0,1,0); bench(); glPopMatrix();
        }
        for(float x:{-7.f,7.f}) for(float z:{18.f,30.f,44.f}) {
            glPushMatrix(); glTranslatef(x,0,z); urn(); glPopMatrix();
        }
    }
    void demonstration(bool order,bool marker) const {
        box(12,1,20,6,2,6,ink); // Grounded exhibit plinth supports both prism orientations.
        glPushMatrix(); glTranslatef(12,2,20);
        // M = T(12,2,20) Ry(90) S(2,1,3); rightmost factor acts first.
        if(order) { glScalef(2,1,3); glRotatef(90,0,1,0); }
        else { glRotatef(90,0,1,0); glScalef(2,1,3); }
        color(gold); prism(4,1,1); glPopMatrix();
        if(marker) { glPushMatrix(); glTranslatef(12,2,18); color({1,0,0}); shapes::sphere(.15f,8,6); glPopMatrix(); }
    }
    void scene(bool order,bool marker,bool shift) const {
        ground();
        glPushMatrix(); glScalef(fit_,fit_,fit_);
        box(0,.025f,30,10,.03f,40,{.78f,.68f,.65f});
        lighting(); stage(); seating(shift); entrance(); bracelet(); landscape(); demonstration(order,marker);
        glPopMatrix();
    }
    void collisions(Context& ctx) const {
        auto solid=[&](float x,float y,float z,float w,float h,float d) {
            ctx.addCollider(fit_*glm::vec3(x-w/2,y-h/2,z-d/2),fit_*glm::vec3(x+w/2,y+h/2,z+d/2));
        };
        for(int i=-9;i<=9;++i) {
            float z=std::abs(float(i))+.5f;
            float half=z<=7.0710678f?20-.8284271f*z:(10-z)*4.8284271f;
            solid(0,.75f,stageZ+i,2*half,1.5f,1);
        }
        solid(0,.7f,-17,3,1.4f,24); solid(0,.7f,1.75f,3,1.4f,2.5f); solid(0,.7f,5,8,1.4f,5);
        // Diamond collider is split into inscribed strips rather than an oversized AABB.
        for(int i=-6;i<=6;++i) solid(0,.7f,-6+i,2*(7-std::abs(i)-.5f),1.4f,1);
        for(int i=0;i<4;++i) solid(0,.175f*(i+1),9.8f-i*.65f,5,.35f*(i+1),.7f);
        solid(12,1,20,6,2,6);
        for(float x:{-22.f,22.f}) {
            solid(x,.15f,32,14,.3f,10); solid(x,1.2f,28.1f,12,2.4f,.25f);
            solid(x,1.1f,33,10,.3f,1.8f);
            for(float dx:{-4.f,4.f}) solid(x+dx,1.4f,34.5f,3,2.8f,.3f);
            for(float dx:{-6.f,6.f}) for(float dz:{-4.f,4.f}) solid(x+dx,2.4f,32+dz,.35f,4.8f,.35f);
        }
        // Row platforms and seat backs in each bank's rotated frame.
        for(float side:{-1.f,1.f}) for(int row=0;row<rowCount;++row) {
            float a=side*bankYaw*pi/180;
            auto local=[&](float x,float y,float z,float w,float h,float d) {
                float wx=side*17+std::cos(a)*x+std::sin(a)*z;
                float wz=-4-std::sin(a)*x+std::cos(a)*z;
                solid(wx,y,wz,std::abs(std::cos(a))*w+std::abs(std::sin(a))*d,h,std::abs(std::sin(a))*w+std::abs(std::cos(a))*d);
            };
            constexpr int segments=6;
            constexpr float segmentWidth=13.f/segments;
            for(int i=0;i<segments;++i)
                local(-6.5f+(i+.5f)*segmentWidth,(row+1)*rowRise/2,row*rowPitch,segmentWidth,(row+1)*rowRise,1.7f);
            for(int i=0;i<seatsPerRow;++i) local(-5.5f+i,row*rowRise+1.18f,row*rowPitch+.26f,.62f,.72f,.12f);
        }
    }

public:
    void init(Context& ctx) override {
        plot_=ctx.plot();
        fit_=std::min(plot_.width/designWidth,plot_.depth/designDepth);
        TextureOptions options; options.repeat=false;
        banner_=ctx.loadTexture("assets/tour-banner.png",options);
        tickets_=ctx.loadTexture("assets/tickets.png",options);
        merch_=ctx.loadTexture("assets/merch.png",options);
        portrait_=ctx.loadTexture("assets/screen-fallback.png",options);
        concert_=portrait_;
        // Photos are optional: the venue still builds and renders without them.
        if(std::filesystem::exists(ctx.assetPath("assets/taylor-portrait.jpg")))
            portrait_=ctx.loadTexture("assets/taylor-portrait.jpg",options);
        if(std::filesystem::exists(ctx.assetPath("assets/eras-concert.jpg")))
            concert_=ctx.loadTexture("assets/eras-concert.jpg",options);
        // Optional capture startup state; interactive M/O/P select the same variants.
        int captureMode=0;
        std::ifstream capture(ctx.assetPath("report/capture-mode.txt"));
        if(capture>>captureMode && captureMode>=0 && captureMode<16) {
            immediate_=(captureMode&8)!=0;
            order_=(captureMode&1)!=0; marker_=(captureMode&2)!=0; parentShift_=(captureMode&4)!=0;
        }
        GLuint first=glGenLists(8);
        for(int i=0;i<8;++i) {
            lists_[i]=first?first+i:0;
            if(lists_[i]) { glNewList(lists_[i],GL_COMPILE); scene(i&1,i&2,i&4); glEndList(); }
        }
        collisions(ctx);
        ctx.log("Static Eras venue; b: benchmark immediate/list, m: vertex marker, o: transform order");
    }
    void onKey(int key) override {
        if(key=='b') immediate_=!immediate_;
        if(key=='m') marker_=!marker_;
        if(key=='o') order_=!order_;
        if(key=='p') parentShift_=!parentShift_;
    }
    void draw(const Context&) const override {
        int variant=(order_?1:0)+(marker_?2:0)+(parentShift_?4:0);
        if(immediate_||!lists_[variant]) scene(order_,marker_,parentShift_);
        else glCallList(lists_[variant]);
    }
};
}
CITYLAB_REGISTER_ZONE(team05::ConcertHall);
