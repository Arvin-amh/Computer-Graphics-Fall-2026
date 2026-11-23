#pragma once
#include "InteriorProps.h"
#include "ParkingGarage.h"
namespace team17 {
// Landside streets, pedestrian paving and gardens share one metre-scale plan.
// Low outdoor landscape furniture is decorative; the finite collision budget
// remains assigned to buildings, garage ramps and the secure airside boundary.
class TerminalForecourt {
public:
    static constexpr float kRoadBack=38.25f,kRoadFront=44.25f,kPedestrianX=4.2f;
    static std::vector<glm::vec4> layBys(){return {{-30.5f,37.15f,9,2.2f},{14.5f,37.15f,11,2.2f}};}
    static std::vector<glm::vec2> bayCars(){return {{-30,37.15f},{14.5f,37.15f}};}
    static std::vector<glm::vec4> roads(){std::vector<glm::vec4> v{{6.55f,41.25f,122.9f,6},{-1.5f,47.125f,6,5.75f},{-51.6f,37.125f,6.6f,2.25f}};for(auto q:layBys())v.push_back(q);return v;}
    static std::vector<glm::vec2> trees(){return {{-58,47.5f},{-43,47.5f},{-24,47.5f},{-12,47.5f},{13,47.5f},{28,47.5f}};}
    static std::vector<glm::vec3> seats(){return {{-35,35.0f,0},{-5,35.0f,0},{10,35.0f,0},{31,35.0f,0},{-43,46.15f,180},{-24,46.15f,180},{13,46.15f,180}};}
    void init(Context& ctx){
        constexpr int n=128;std::vector<unsigned char> pixels(n*n*4);
        for(int y=0;y<n;++y)for(int x=0;x<n;++x){int row=y/16,u=(x+(row%2)*16)%32;
            int noise=(x*17+y*29+x*y*3)%11,stone=148+((x/32+row*3)%4)*4+noise;
            bool joint=y%16<2||u<2;int k=(y*n+x)*4;
            pixels[k]=joint?94:stone;pixels[k+1]=joint?96:stone-4;pixels[k+2]=joint?88:stone-17;pixels[k+3]=255;
        }
        TextureOptions opt;opt.repeat=true;opt.mipmaps=true;opt.nearest=false;stone_=ctx.createTexture(n,n,pixels.data(),opt);
    }
    void draw(const InteriorProps& p)const{
        // One aligned two-way street and a T junction. Quads meet at edges.
        color(.20f,.26f,.28f);for(auto q:roads())paint(q.x,.16f,q.y,q.z,q.w);
        for(int side:{-1,1}){
            float x=side<0?-4.5f:1.5f;
            glBegin(GL_TRIANGLE_FAN);glNormal3f(0,1,0);glVertex3f(x,.16f,44.25f);
            for(int i=0;i<=10;++i){float a=kPi*i/20;
                glVertex3f(x+side*1.5f*(1-std::sin(a)),.16f,45.75f-1.5f*std::cos(a));}glEnd();
        }
        // Warm stone promenade: terminal -> marked crossings -> garden walk.
        paving(12,36.125f,112,4.25f);
        for(auto q:std::vector<glm::vec4>{{-30.5f,45,49,1.5f},{18,45,30,1.5f},{-40,49.2f,70,1.2f},{19,49.2f,28,1.2f},{kPedestrianX,47.125f,1.6f,5.75f},{-6,46.125f,1.5f,2.25f},{-4.875f,46.5f,.75f,1.5f},{3.25f,46.5f,3.5f,1.5f}})paving(q.x,q.y,q.z,q.w);
        color(.86f,.83f,.74f);for(float z:{34.3f,35.4f,36.5f,37.6f})paint(12,.227f,z,112,.035f);
        for(float x=-43;x<=68;x+=3.5f)paint(x,.228f,36.125f,.028f,4.1f);
        // Paving joints stop at the two vehicle lay-bys.
        color(.27f,.33f,.34f);for(auto q:layBys())paint(q.x,.229f,q.y,q.z,q.w);
        color(.88f,.79f,.51f);for(float x:{-18.f,kPedestrianX,24.f}){
            paint(x,.231f,36.1f,.35f,3.7f);paint(x,.231f,45,.35f,1.3f);
        }
        // Kerb faces and caps, with level gaps at pedestrian crossings.
        for(auto q:std::vector<glm::vec2>{{-44,-36},{-25.5f,-19.5f},{-16.5f,2.7f},{5.7f,8.5f},{20.5f,22.5f},{25.5f,60.5f},{63.5f,68}})kerb(q.x,q.y,38.20f);
        kerb(-54.9f,-6,44.3f);kerb(6,32,44.3f);
        for(auto q:layBys())kerb(q.x-q.z/2,q.x+q.z/2,q.y-q.w/2-.03f);
        color(.91f,.73f,.27f);for(float x=-49;x<=64;x+=5)if(x< -8||x>7)paint(x,.174f,41.25f,2.5f,.11f);
        for(float x:{-18.f,kPedestrianX,24.f}){
            color(.95f,.94f,.84f);for(int i=0;i<8;++i)paint(x,.24f,38.55f+i*.75f,2.6f,.34f);
        }
        // A separate stem crossing links the garden walks without crossing the
        // mouth of the vehicle turn. The gate and give-way line precede it.
        color(.95f,.94f,.84f);for(int i=0;i<9;++i)paint(-4.2f+i*.7f,.24f,46.5f,.32f,1.4f);
        color(.88f,.79f,.51f);paint(-6,.232f,45.75f,.25f,1.5f);paint(2.85f,.232f,46.5f,2.7f,.25f);
        color(.93f,.91f,.80f);for(int i=0;i<4;++i)paint(-3.1f,.18f,47.7f+i*.18f,2.3f,.11f);
        for(float x:{9.f,24.f,41.f,59.f})arrow(x,42.75f,-90);
        for(float x:{-43.f,-25.f,13.f,32.f,63.f})arrow(x,39.75f,90);
        // Lay-bys have dashed separators, blue trim and clear passenger-side exits.
        for(auto q:layBys()){
            color(.85f,.85f,.74f);for(float x=q.x-q.z/2+.5f;x<q.x+q.z/2;x+=1.4f)paint(x,.24f,38.15f,.7f,.09f);
            color(.18f,.47f,.51f);paint(q.x,.242f,q.y-q.w/2+.13f,q.z,.15f);
        }
        // Landscape islands occupy spare frontage, never the gate, crossings or taxi rank.
        for(auto q:trees()){
            color(.66f,.65f,.55f);box(q.x,.16f,47.65f,5,.32f,2.0f);
            color(.17f,.34f,.25f);paint(q.x,.325f,47.65f,4.7f,1.7f);
            at(q.x,.33f,q.y,[&]{tree(7.5f+(int(-q.x)%3)*.4f);});
            // Three small flowering accents use coloured petals, not leaf spheres.
            for(int i=0;i<3;++i){float x=q.x-1.6f+i*1.6f;
                color(.68f,.72f,.38f);face({{x-.15f,.34f,47.0f},{x,.65f,47.0f},{x+.15f,.34f,47.0f}});
                color(.87f,.66f,.43f);face({{x-.18f,.59f,46.98f},{x+.18f,.59f,46.98f},{x,.80f,46.98f}});
            }
        }
        // Retain the authored recursive-tree example, now tall and in a garden.
        at(-70,.05f,47.2f,[]{glScalef(1.8f,1.8f,1.8f);treeBranch(3,1.5f);});
        for(auto q:seats()){
            color(.57f,.59f,.53f);paint(q.x,.233f,q.y,3.4f,1.5f);
            at(q.x,.24f,q.y,[&]{glRotatef(q.z,0,1,0);bench();});
        }
        // Arrival canopy pairs with the existing departures entrance canopy.
        color(.13f,.32f,.35f);box(24,3.18f,35.25f,7,.15f,2.5f);
        for(float x:{21.2f,26.8f})box(x,1.7f,36.2f,.10f,2.96f,.10f);
        p.signAt("ARRIVALS / PICK-UP","",24,3.3f,36.52f,6.5f,0);
        for(auto q:bayCars())at(q.x,.24f,q.y,[]{glRotatef(-90,0,1,0);ParkingGarage::drawCar(0);});
        for(float x:{-32.f,13.f}){color(.18f,.31f,.32f);box(x,.64f,35.0f,.45f,.8f,.45f);color(.08f,.15f,.17f);paint(x,1.05f,35.0f,.3f,.2f);}
        for(float x:{-47.f,-8.f,9.f,32.f})lamp(x,44.6f);
        for(float x:{-38.f,-25.f,-21.f,-15.f,-6.f,8.f,22.f,28.f,66.f})at(x,.22f,37.85f,[]{bollard();});
        p.signAt("DEPARTURES / DROP-OFF","SHORT STAY ONLY",-35.6f,1.7f,37.3f,5.8f,180);
        p.signAt("ARRIVALS / PICK-UP","KEEP PEDESTRIAN ROUTE CLEAR",20.6f,1.7f,37.3f,6,180);
        p.signAt("DEPARTURES / DROP-OFF","SHORT STAY ONLY",-35.6f,1.7f,37.45f,5.8f,0);
        p.signAt("ARRIVALS / PICK-UP","KEEP PEDESTRIAN ROUTE CLEAR",20.6f,1.7f,37.45f,6,0);
        for(float x:{-35.6f,20.6f}){color(.23f,.36f,.37f);box(x,1.0f,37.3f,.07f,1.6f,.07f);}
    }
private:
    GLuint stone_=0;
    void paving(float x,float z,float w,float d)const{
        glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_TEXTURE_BIT);glDisable(GL_LIGHTING);glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,stone_);glColor3f(.94f,.93f,.88f);
        glBegin(GL_QUADS);glNormal3f(0,1,0);glTexCoord2f(0,0);glVertex3f(x-w/2,.22f,z-d/2);glTexCoord2f(0,d/.8f);glVertex3f(x-w/2,.22f,z+d/2);
        glTexCoord2f(w/.8f,d/.8f);glVertex3f(x+w/2,.22f,z+d/2);glTexCoord2f(w/.8f,0);glVertex3f(x+w/2,.22f,z-d/2);glEnd();glPopAttrib();
    }
    template<class F>static void at(float x,float y,float z,F f){MatrixScope m;glTranslatef(x,y,z);f();}
    static void kerb(float a,float b,float z){
        color(.62f,.65f,.59f);face({{a,.16f,z},{b,.16f,z},{b,.28f,z},{a,.28f,z}});
        color(.87f,.86f,.76f);paint((a+b)/2,.28f,z,b-a,.12f);
    }
    static void arrow(float x,float z,float yaw){at(x,.18f,z,[&]{glRotatef(yaw,0,1,0);color(.93f,.90f,.77f);paint(0,0,0,.16f,1.0f);face({{0,0,-.95f},{-.37f,0,-.25f},{.37f,0,-.25f}});});}
    static void tree(float height){
        color(.31f,.25f,.18f);closedCylinder(.14f,height*.62f,6);
        const glm::vec2 rings[]={{.45f,.34f},{.60f,1.15f},{.77f,1.65f},{.93f,1.10f},{1,.05f}};
        for(int j=0;j<4;++j){color(.16f+j*.018f,.34f+j*.018f,.25f+j*.006f);
            for(int k=0;k<7;++k){float a=2*kPi*k/7,b=2*kPi*(k+1)/7;
                std::vector<glm::vec3> q{{rings[j].y*std::cos(a),height*rings[j].x,rings[j].y*std::sin(a)},
                    {rings[j].y*std::cos(b),height*rings[j].x,rings[j].y*std::sin(b)},
                    {rings[j+1].y*std::cos(b),height*rings[j+1].x,rings[j+1].y*std::sin(b)},
                    {rings[j+1].y*std::cos(a),height*rings[j+1].x,rings[j+1].y*std::sin(a)}};std::reverse(q.begin(),q.end());face(q);
            }
        }
    }
    static void lamp(float x,float z){
        color(.21f,.33f,.34f);for(int s:{-1,1})face({{x+s*.04f,.22f,z-.04f},{x+s*.04f,4.4f,z-.04f},{x+s*.04f,4.4f,z+.04f},{x+s*.04f,.22f,z+.04f}});
        face({{x-.04f,.22f,z-.04f},{x+.04f,.22f,z-.04f},{x+.04f,4.4f,z-.04f},{x-.04f,4.4f,z-.04f}});
        face({{x+.04f,.22f,z+.04f},{x-.04f,.22f,z+.04f},{x-.04f,4.4f,z+.04f},{x+.04f,4.4f,z+.04f}});
        color(.30f,.42f,.42f);paint(x,4.4f,z+.3f,.50f,.9f);
        glPushAttrib(GL_LIGHTING_BIT|GL_CURRENT_BIT);const GLfloat glow[]={.38f,.33f,.20f,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,glow);
        color(.92f,.86f,.63f);paint(x,4.39f,z+.3f,.38f,.75f);glPopAttrib();
    }
};
} // namespace team17
