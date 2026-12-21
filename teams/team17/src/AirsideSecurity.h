#pragma once
#include "InteriorProps.h"
namespace team17 {
class AirsideSecurity {
public:
    struct Run{float x0,z0,x1,z1;};
    struct Solid{glm::vec3 a,b;};
    static constexpr float kCargoGateX=74,kCargoGateZ=28,kCargoGateWidth=7;
    // On the grass in front of the garage, clear of the baggage-train lane at z 7.9.
    static constexpr float kServiceZ=9.5f;
    // The cargo forecourt is inside airside. Its checkpoint crosses the straight
    // east road beside CIP, leaving the truck bays and their turning aisle open.
    static std::vector<Run> runs(){return {{-79,-49,79,-49},{-79,-49,-79,kServiceZ},{79,-49,79,kCargoGateZ},
        {-79,kServiceZ,-69,kServiceZ},{-63,kServiceZ,-44,kServiceZ},{-44,kServiceZ,-44,19},{-44,19,-40,19},
        {35,14,35,18},{35,18,70.5f,18},{70.5f,18,70.5f,kCargoGateZ},{77.5f,kCargoGateZ,79,kCargoGateZ}};}
    static std::vector<Solid> collisionLayout(){std::vector<Solid> v;for(auto r:runs())v.push_back({{std::min(r.x0,r.x1)-.10f,0,std::min(r.z0,r.z1)-.10f},{std::max(r.x0,r.x1)+.10f,3.2f,std::max(r.z0,r.z1)+.10f}});return v;}
    void init(Context& ctx){
        constexpr int n=64;std::vector<unsigned char> rgba(n*n*4,0);
        for(int y=0;y<n;++y)for(int x=0;x<n;++x)if((x+y)%16<2||(x-y+64)%16<2){int k=(y*n+x)*4;rgba[k]=125;rgba[k+1]=151;rgba[k+2]=151;rgba[k+3]=255;}
        TextureOptions t;t.repeat=true;t.nearest=false;t.mipmaps=true;texture_=ctx.createTexture(n,n,rgba.data(),t);
    }
    void mesh(glm::vec3 a,glm::vec3 b,float height)const{
        glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);glDisable(GL_CULL_FACE);glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,texture_);
        glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.35f);glColor3f(.78f,.84f,.82f);
        float u=glm::length(b-a)/.65f,v=height/.65f;
        glBegin(GL_QUADS);glTexCoord2f(0,0);glVertex3f(a.x,a.y,a.z);glTexCoord2f(u,0);glVertex3f(b.x,b.y,b.z);
        glTexCoord2f(u,v);glVertex3f(b.x,b.y+height,b.z);glTexCoord2f(0,v);glVertex3f(a.x,a.y+height,a.z);glEnd();glPopAttrib();
    }
    void draw(const InteriorProps& p)const{
        for(auto r:runs()){
            glm::vec3 a{r.x0,.22f,r.z0},b{r.x1,.22f,r.z1};auto d=b-a;float len=glm::length(d);int n=int(std::ceil(len/3.8f));
            color(.38f,.45f,.43f);box((a.x+b.x)/2,.10f,(a.z+b.z)/2,std::max(.16f,std::abs(d.x)),.20f,std::max(.16f,std::abs(d.z)));
            mesh(a,b,2.55f);
            color(.46f,.57f,.57f);for(int i=0;i<=n;++i){auto q=a+d*(float(i)/n);post(q.x,q.z);
                glm::vec3 lean=glm::vec3(d.z,0,-d.x)/len*.24f;
                glBegin(GL_LINES);glVertex3f(q.x,2.8f,q.z);glVertex3f(q.x+lean.x,3.15f,q.z+lean.z);glEnd();
            }
            glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT);glDisable(GL_LIGHTING);color(.46f,.57f,.57f);glBegin(GL_LINES);
            for(float y:{.6f,2.72f,3.02f}){glVertex3f(a.x,y,a.z);glVertex3f(b.x,y,b.z);}glEnd();glPopAttrib();
        }
        gate(p,-66,kServiceZ,6,"SERVICE GARAGE","AIRPORT STAFF ONLY");
        gate(p,kCargoGateX,kCargoGateZ,kCargoGateWidth,"CARGO / AIRSIDE","CONTROLLED VEHICLE ACCESS",true);
    }
    void garageScreens()const{
        mesh({-76,.3f,6},{-76,.3f,10.5f},3.2f);
        mesh({-76,3.5f,6},{-76,3.5f,36},4.35f);mesh({-76,3.5f,10.5f},{-48.3f,3.5f,10.5f},3.2f);mesh({-76,6.7f,6},{-48.3f,6.7f,6},1.15f);
        // Follow the actual front wall; a diagonal panel here cuts across the
        // public P1 aisle and visually seals the only connection to the P2 ramp.
        mesh({-76,3.5f,36},{-54.9f,3.5f,36},4.35f);mesh({-61.5f,3.5f,16},{-61.5f,3.5f,33},4.35f);
        // Beside the ramps the screen starts at the service fence: in front of it
        // the baggage trains drive under the P2 deck, which keeps only its parapet.
        // It ends at the last column (z 38): cars enter the ramp just south of it.
        mesh({-48.3f,.3f,kServiceZ},{-48.3f,.3f,38},7.55f);mesh({-48.3f,6.7f,6},{-48.3f,6.7f,kServiceZ},1.15f);
        mesh({-54.9f,.3f,16},{-54.9f,.3f,38},7.55f);
    }
private:
    GLuint texture_=0;
    static void post(float x,float z){
        // Galvanised open square tube: four sides, with its bottom embedded in concrete.
        float h=.0375f;
        face({{x-h,.05f,z-h},{x+h,.05f,z-h},{x+h,2.85f,z-h},{x-h,2.85f,z-h}});
        face({{x+h,.05f,z+h},{x-h,.05f,z+h},{x-h,2.85f,z+h},{x+h,2.85f,z+h}});
        face({{x-h,.05f,z+h},{x-h,.05f,z-h},{x-h,2.85f,z-h},{x-h,2.85f,z+h}});
        face({{x+h,.05f,z-h},{x+h,.05f,z+h},{x+h,2.85f,z+h},{x+h,2.85f,z-h}});
    }
    void gate(const InteriorProps& p,float x,float z,float width,const char* name,const char* detail,bool alongRoad=false)const{
        for(int s:{-1,1}){color(.25f,.39f,.40f);box(x+s*(width/2+.18f),1.8f,z,.22f,3.6f,.22f);
            // Beside CIP the leaves fold along the road shoulders; they must not
            // occupy the traffic lanes, the loading bays, or the neighbouring plot.
            if(alongRoad)mesh({x+s*(width/2+.18f),.22f,z-width/2-.3f},{x+s*(width/2+.18f),.22f,z-.3f},2.7f);
            else {float center=x+s*(width*.75f+.35f);mesh({center-width/4,.22f,z-.17f},{center+width/4,.22f,z-.17f},2.7f);}
            color(.87f,.68f,.25f);box(x+s*(width/2+.45f),.6f,z+.45f,.30f,1.2f,.30f);
        }
        color(.25f,.39f,.40f);box(x,3.65f,z,width+.6f,.16f,.24f);
        p.signAt(name,detail,x,3.83f,z+.08f,width+1);p.signAt(name,detail,x,3.83f,z-.08f,width+1,180);
        color(.91f,.73f,.30f);for(int i=0;i<7;++i)paint(x-width/2+i*width/7,.025f,z+.55f,.35f,.14f);
        // Raised barrier arm makes the model's open gate state unambiguous.
        MatrixScope m;glTranslatef(x-width/2-.25f,1.2f,z+.45f);glRotatef(82,0,0,1);
        color(.90f,.83f,.65f);box(width*.4f,0,0,width*.8f,.11f,.11f);
    }
};
} // namespace team17
