#pragma once
#include "InteriorProps.h"
namespace team17 {
// Pull-through rank branches from the public access road and rejoins it before
// the east service bend. Vehicles face the exit; passengers use a raised island.
class TaxiRank {
public:
    static std::vector<glm::vec2> centerline(){
        std::vector<glm::vec2> v;for(int i=0;i<=12;++i){float t=i/12.f;v.push_back({33+11*t,42.75f+4.45f*t*t*(3-2*t)});}
        v.push_back({62.5f,47.2f});
        for(int i=1;i<=12;++i){float t=i/12.f,u=1-t;
            v.push_back(u*u*u*glm::vec2(62.5f,47.2f)+3*u*u*t*glm::vec2(75,47.2f)+3*u*t*t*glm::vec2(75,39.75f)+t*t*t*glm::vec2(65,39.75f));}
        return v;
    }
    static std::vector<glm::vec4> occupied(){return {{45.5f,47.2f,3.9f,1.70f},{50.5f,47.2f,3.9f,1.70f},{55.5f,47.2f,3.9f,1.70f},{60.5f,47.2f,3.9f,1.70f}};}
    static void draw(const InteriorProps& p){
        const auto path=centerline();
        auto edge=[&](size_t i,float side){auto d=glm::normalize(path[std::min(i+1,path.size()-1)]-path[i?i-1:0]);return path[i]+side*1.6f*glm::vec2(-d.y,d.x);};
        color(.22f,.28f,.30f);
        for(size_t i=1;i<path.size();++i){auto a=edge(i-1,-1),b=edge(i-1,1),c=edge(i,1),d=edge(i,-1);
            face({{a.x,.166f,a.y},{b.x,.166f,b.y},{c.x,.166f,c.y},{d.x,.166f,d.y}});
        }
        // Raised refuge separates waiting passengers from the public through road.
        color(.75f,.73f,.64f);box(53.0f,.19f,44.85f,18,.22f,1.4f);
        color(.91f,.72f,.29f);paint(53,.31f,45.57f,18,.10f);
        for(float x:{45.5f,50.5f,55.5f,60.5f}){
            color(.88f,.84f,.68f);paint(x-2.35f,.18f,47.2f,.08f,3.1f);
            at(x,.17f,47.2f,[]{glRotatef(90,0,1,0);sedan();});
        }
        for(float x:{45.f,50.f,55.f,60.f})direction(x,.181f,47.2f,-90);
        for(size_t i:{size_t(17),size_t(21),size_t(25)}){auto d=path[i]-path[i-1];direction(path[i].x,.181f,path[i].y,std::atan2(-d.x,-d.y)*180/kPi);}
        direction(64,.193f,39.75f,90);direction(30,.193f,39.75f,90);
        // Pedestrians cross the through lanes and reach the island, not the taxi lane.
        color(.94f,.93f,.83f);for(int i=0;i<8;++i)paint(62,.20f,38.25f+i*.82f,2.4f,.38f);
        color(.79f,.77f,.66f);box(58,.055f,37.3f,10,.11f,1.5f);
        // Slim shelter above the waiting island; its columns stand along its edges.
        color(.25f,.39f,.39f);box(55.7f,2.85f,44.85f,9.2f,.16f,1.8f);
        for(float x:{51.4f,60.f}){color(.49f,.47f,.38f);box(x,1.57f,44.4f,.10f,2.7f,.10f);}
        at(54.2f,.30f,44.6f,[]{glRotatef(180,0,1,0);bench();});
        p.signAt("AIRPORT TAXI","PICK-UP / LICENSED TAXIS",55.7f,2.97f,44.85f,8,180);
        p.signAt("AIRPORT TAXI","PICK-UP / LICENSED TAXIS",55.7f,2.97f,45.0f,8,0);
        p.signAt("TAXI PICK-UP","WAIT BEHIND THE KERB",60.0f,1.8f,44.28f,4.4f,180);
        p.signAt("ENTRY / KEEP RIGHT","AIRPORT / CIP / CARGO",-5.2f,2.65f,48.2f,5.4f,0);
        p.signAt("CITY EXIT","GIVE WAY / PUBLIC ROAD",5.4f,2.65f,48.2f,4.8f,180);
        p.signAt("CITY EXIT","FOLLOW RETURN LANE",65.0f,2.4f,37.5f,4.6f,90);
        color(.27f,.37f,.36f);box(65,1.2f,37.5f,.08f,2.4f,.08f);
        color(.27f,.37f,.36f);for(float x:{-5.2f,5.4f})box(x,1.25f,48.2f,.08f,2.5f,.08f);
        direction(-3.0f,.20f,49,0);direction(0,.20f,49,180);
        // Continuous yellow lane boundary; no parking structures along the city edge.
        color(.91f,.71f,.24f);paint(53,.183f,48.73f,20,.10f);
    }
private:
    template<class F>static void at(float x,float y,float z,F fn){MatrixScope m;glTranslatef(x,y,z);fn();}
    static void direction(float x,float y,float z,float yaw){at(x,y,z,[yaw]{glRotatef(yaw,0,1,0);color(.94f,.88f,.66f);paint(0,0,0,.16f,1.1f);face({{0,.001f,-1},{-.43f,.001f,-.25f},{.43f,.001f,-.25f}});});}
    static void sedan(){
        color(.92f,.68f,.18f);box(0,.55f,0,1.70f,.64f,3.9f);box(0,.95f,-.10f,1.48f,.40f,2.2f);
        color(.10f,.25f,.29f);for(int s:{-1,1}){
            face({{s*.755f,.85f,-1.0f},{s*.755f,1.13f,-.75f},{s*.755f,1.13f,.65f},{s*.755f,.85f,.94f}});
            color(.11f,.14f,.15f);for(float z:{-1.2f,1.25f}){MatrixScope m;glTranslatef(s*.85f,.30f,z);glRotatef(90,0,0,1);closedCylinder(.30f,.10f,8);}color(.10f,.25f,.29f);
        }
        face({{-.71f,.86f,1.02f},{.71f,.86f,1.02f},{.64f,1.15f,.72f},{-.64f,1.15f,.72f}});
        color(.92f,.88f,.66f);box(0,1.25f,-.1f,.6f,.18f,.25f);
        for(int s:{-1,1})box(s*.58f,.62f,1.96f,.35f,.15f,.025f);
        color(.16f,.22f,.23f);box(0,.37f,1.98f,1.45f,.1f,.05f);
    }
};
} // namespace team17
