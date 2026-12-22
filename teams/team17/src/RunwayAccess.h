#pragma once
#include "AirportGeometry.h"
#include <algorithm>
#include <array>
namespace team17 {
struct RunwayAccess {
    using Quad=std::vector<glm::vec3>;
    static constexpr float kRunwayCenter=-40,kRunwayWidth=16,kEdge=kRunwayCenter+kRunwayWidth/2;
    static constexpr float kTaxiCenter=-24,kTaxiFront=-16.5f,kTurnStart=kTaxiCenter+7,kLineZ=-26,kEntryX=-30,kSurface=.05f;
    static std::vector<Quad> taxiSurfaces(){
        std::vector<Quad> out;
        // Taxiway parallel to runway, joined without overlapping the aircraft apron.
        out.push_back({{kEntryX,kSurface,kEdge},{59,kSurface,kEdge},{59,kSurface,kTaxiFront},{kEntryX,kSurface,kTaxiFront}});
        // A curved runway entry. Clip every cell at the exact runway edge.
        for(int i=0;i<18;++i){float a=kPi/2+kPi*i/18,b=kPi/2+kPi*(i+1)/18;
            Quad q;for(auto p:std::array<glm::vec2,4>{{{2,a},{10,a},{10,b},{2,b}}})q.push_back({kEntryX+p.x*std::cos(p.y),kSurface,kEdge+p.x*std::sin(p.y)});
            Quad clipped;for(size_t j=0;j<q.size();++j){auto p=q[j],n=q[(j+1)%q.size()];bool pi=p.z>=kEdge,ni=n.z>=kEdge;
                if(pi)clipped.push_back(p);if(pi!=ni)clipped.push_back(p+(n-p)*((kEdge-p.z)/(n.z-p.z)));}
            float area=0;for(size_t j=0;j<clipped.size();++j){auto p=clipped[j],n=clipped[(j+1)%clipped.size()];area+=p.x*n.z-p.z*n.x;}
            if(clipped.size()>=3&&std::abs(area)>.0001f)out.push_back(clipped);
        }
        // Hangar apron: a separate tapered connection ending at the same edge.
        out.push_back({{-71,kSurface,-29.3f},{-69,kSurface,kEdge},{-53,kSurface,kEdge},{-51,kSurface,-29.3f}});
        return out;
    }
    static void draw(){
        // Lead-in lines: the curve every aircraft follows to its stand and back out (Paths.h).
        color(.94f,.76f,.27f);for(float x:{-21.9f,3.1f,28.1f}){
            paint(x,.0925f,kLineZ+8.25f,.12f,2.5f);
            for(int k=0;k<16;++k){float a=kPi*k/32,b=kPi*(k+1)/32;
                glm::vec3 p{x-7*(1-std::cos(a)),.0925f,kLineZ+7-7*std::sin(a)},q{x-7*(1-std::cos(b)),.0925f,kLineZ+7-7*std::sin(b)};
                auto d=glm::normalize(q-p),n=glm::vec3(-d.z,0,d.x)*.06f;face({p-n,p+n,q+n,q-n});
            }
        }

        color(.45f,.51f,.50f);for(auto q:taxiSurfaces()){if(glm::cross(q[1]-q[0],q[2]-q[0]).y<0)std::reverse(q.begin(),q.end());face(q);}
        color(.94f,.76f,.27f);paint(5,(.08f)+.0125f,kLineZ,70,.14f);
        glNormal3f(0,1,0);glBegin(GL_QUAD_STRIP);
        // Both U-turns of the taxi circuit, as far as the runway edge.
        for(int i=0;i<=20;++i){float a=kPi/2+(kPi/2-.143f)*i/20;for(float r:{6.93f,7.07f})glVertex3f(kEntryX+r*std::cos(a),.08f,kLineZ-7+r*std::sin(a));}glEnd();
        glBegin(GL_QUAD_STRIP);for(int i=0;i<=20;++i){float a=.143f+(kPi/2-.143f)*i/20;for(float r:{6.93f,7.07f})glVertex3f(40+r*std::cos(a),.08f,kLineZ-7+r*std::sin(a));}glEnd();
        paint(-61,(.08f)+.0125f,(-29.3f+kEdge)/2,.14f,-29.3f-kEdge);
        // Two solid holding bars and two broken bars on the taxiway side.
        auto hold=[](float x,float z,float yaw,float width){MatrixScope m;glTranslatef(x,.085f,z);glRotatef(yaw,0,1,0);
            for(float dz:{-.24f,-.08f})paint(0,(0)+.0125f,dz,width,.06f);
            for(float dz:{.08f,.24f})for(float dx=-width/2+.25f;dx<width/2;dx+=.7f)paint(dx,(0)+.0125f,dz,.40f,.06f);};
        hold(kEntryX-7.5f,kEdge+2.6f,-17.8f,7.8f);hold(-61,kEdge+1.4f,0,16);
    }
};
} // namespace team17
