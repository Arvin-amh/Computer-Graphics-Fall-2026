#pragma once
#include "AirportGeometry.h"
#include <algorithm>
#include <array>
namespace team17 {
struct RunwayAccess {
    using Quad=std::vector<glm::vec3>;
    static constexpr float kEdge=-33,kSurface=.05f;
    static std::vector<Quad> taxiSurfaces(){
        std::vector<Quad> out;
        // Taxiway parallel to runway, joined without overlapping the aircraft apron.
        out.push_back({{-40,kSurface,-31.5f},{59,kSurface,-31.5f},{59,kSurface,-22.5f},{-40,kSurface,-22.5f}});
        // A curved runway entry. Clip every cell at the exact runway edge.
        for(int i=0;i<18;++i){float a=kPi/2+kPi*i/18,b=kPi/2+kPi*(i+1)/18;
            Quad q;for(auto p:std::array<glm::vec2,4>{{{2,a},{10,a},{10,b},{2,b}}})q.push_back({-40+p.x*std::cos(p.y),kSurface,-33+p.x*std::sin(p.y)});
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
        color(.45f,.51f,.50f);for(auto q:taxiSurfaces()){if(glm::cross(q[1]-q[0],q[2]-q[0]).y<0)std::reverse(q.begin(),q.end());face(q);}
        color(.94f,.76f,.27f);paint(9,(.08f)+.0125f,-27,97,.14f);
        glNormal3f(0,1,0);glBegin(GL_QUAD_STRIP);
        for(int i=0;i<=25;++i){float a=kPi/2+(kPi-.37f)*i/25;for(float r:{5.93f,6.07f})glVertex3f(-40+r*std::cos(a),.08f,-33+r*std::sin(a));}glEnd();
        paint(-61,(.08f)+.0125f,-31.15f,.14f,3.7f);
        // Two solid holding bars and two broken bars on the taxiway side.
        auto hold=[](float x,float z,float yaw,float width){MatrixScope m;glTranslatef(x,.085f,z);glRotatef(yaw,0,1,0);
            for(float dz:{-.24f,-.08f})paint(0,(0)+.0125f,dz,width,.06f);
            for(float dz:{.08f,.24f})for(float dx=-width/2+.25f;dx<width/2;dx+=.7f)paint(dx,(0)+.0125f,dz,.40f,.06f);};
        hold(-45.65f,-31,-19.47f,7.8f);hold(-61,-31.6f,0,16);
    }
};
} // namespace team17
