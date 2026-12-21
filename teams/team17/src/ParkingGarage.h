#pragma once
#include "InteriorProps.h"
namespace team17 {
// Three decks: secure ground workshop/parking, two public decks. Vehicle and
// protected pedestrian ramps never open into the secure ground accommodation.
class ParkingGarage {
public:
    struct Solid{glm::vec3 a,b;};
    struct Ramp{float x,base;};
    struct Parked{float x,z,base,yaw;int style;};
    static std::vector<Parked> parkedCars(){return {{-73.2f,17.5f,3.5f,90,1},{-63,25,3.5f,0,2},{-73.2f,29.5f,3.5f,90,3},{-73.2f,17.5f,6.7f,90,2}};}
    static std::vector<glm::vec2> columnCenters(){std::vector<glm::vec2> v;
        for(float z:{11.f,18.f,26.f,35.8f})for(float x:{-75.75f,-61.75f})v.push_back({x>-62&&z>35?-63.3f:x,z});return v;}
    static std::vector<Ramp> ramps(){return {{-51.6f,.3f},{-58.2f,3.5f}};}
    static float rampHeight(float z,float base){float start=base<1?38.f:33.f,end=base<1?16.f:12.f;return base+3.2f*std::clamp((start-z)/(start-end),0.f,1.f);}
    static std::vector<Solid> collisionLayout(){
        std::vector<Solid> v;auto box=[&](float x0,float y0,float z0,float x1,float y1,float z1){v.push_back({{x0,y0,z0},{x1,y1,z1}});};
        box(-76,0,10.5f,-61.5f,.3f,36);box(-54.9f,0,38,-48.3f,.3f,40);
        for(float y:{3.5f,6.7f}){box(-76,y-.24f,10.5f,-61.5f,y,36);box(-61.5f,y-.24f,y<4?10.5f:6.f,-48.3f,y,y<4?16.f:12.f);}
        box(-76,6.46f,6,-61.5f,6.7f,12);
        box(-61.5f,3.26f,33,-54.9f,3.5f,36);
        // Main facades are breathable steel screens above an opaque service plinth.
        box(-76.1f,.3f,6,-75.9f,7.85f,36);
        box(-76,3.5f,10.4f,-48.3f,6.7f,10.6f);box(-76,6.7f,5.9f,-48.3f,7.85f,6.1f);
        box(-76,.3f,10.4f,-69,3.5f,10.6f);box(-63,.3f,10.4f,-61.5f,3.5f,10.6f);
        box(-76,.3f,35.9f,-54.9f,7.85f,36.1f); // front guard also encloses the P1-to-P2 turning landing
        box(-61.6f,.3f,10.5f,-61.4f,3.5f,16);
        box(-61.6f,.3f,16,-61.4f,7.85f,33);box(-61.6f,.3f,33,-61.4f,3.5f,36);
        box(-48.4f,.3f,9.5f,-48.2f,7.85f,38);box(-48.4f,6.7f,6,-48.2f,7.85f,9.5f);
        box(-55.0f,.3f,16,-54.8f,7.85f,38);
        for(auto r:ramps())for(int i=0;i<8;++i){float from=r.base<1?16.f:12.f,to=r.base<1?38.f:33.f;float z0=from+i*(to-from)/8,z1=from+(i+1)*(to-from)/8,top=rampHeight(z0,r.base);
            box(r.x-3.3f,top-.4f,z0,r.x+3.3f,top,z1);
        }
        for(auto c:parkedCars()){float hx=c.yaw==0?.85f:1.95f,hz=c.yaw==0?1.95f:.85f;
            box(c.x-hx,c.base,c.z-hz,c.x+hx,c.base+1.5f,c.z+hz);
        }return v;
    }
    static void drawCar(int variant){car(variant);}
    static void draw(const InteriorProps& p){
        color(.40f,.45f,.42f);box(-68.75f,.15f,23.25f,14.5f,.3f,25.5f);box(-51.6f,.15f,39,6.6f,.3f,2);
        for(float y:{3.5f,6.7f}){
            color(.40f,.45f,.44f);box(-68.75f,y-.12f,y<4?23.25f:21.f,14.5f,.24f,y<4?25.5f:30.f);
            box(-54.9f,y-.12f,y<4?13.25f:9.f,13.2f,.24f,y<4?5.5f:6.f);
        }
        box(-58.2f,3.38f,34.5f,6.6f,.24f,3);
        // Closed secure ground front and sides; only the rear 6 m vehicle door opens.
        color(.73f,.74f,.66f);box(-65.45f,1.9f,36,21.1f,3.2f,.2f);
        box(-76,1.9f,23.25f,.2f,3.2f,25.5f);box(-61.5f,1.9f,23.25f,.2f,3.2f,25.5f);
        box(-72.5f,1.9f,10.5f,7,3.2f,.2f);box(-62.25f,1.9f,10.5f,1.5f,3.2f,.2f);
        color(.23f,.35f,.37f);box(-66,3.18f,10.4f,6.2f,.25f,.4f);
        for(int level=0;level<3;++level){float base=.3f+level*3.2f;
            color(.23f,.36f,.38f);box(-65.45f,base+1.12f,35.95f,21.1f,.14f,.15f);
            for(auto q:columnCenters()){float x=q.x,z=q.y;
                color(.55f,.59f,.56f);box(x,base+1.5f,z,.35f,3.0f,.35f);
                color(.88f,.67f,.23f);box(x,base+.40f,z,.39f,.8f,.39f);
                color(.19f,.26f,.27f);box(x,base+.43f,z+.20f,.4f,.16f,.025f);
            }
            markings(base,level);
            p.signAt(level==0?"G":level==1?"P1":"P2",level==0?"SERVICE ONLY":"PUBLIC PARKING",-75.52f,base+1.35f,25,3.1f,90);
            color(.66f,.18f,.14f);box(-61.7f,base+1.05f,17,.22f,.55f,.18f);

        }
        for(auto r:ramps()){
            color(.38f,.43f,.42f);float y0=r.base,y1=r.base+3.2f,near=r.base<1?38.f:33.f,far=r.base<1?16.f:12.f;
            face({{r.x-3.3f,y0,near},{r.x+3.3f,y0,near},{r.x+3.3f,y1,far},{r.x-3.3f,y1,far}});
            face({{r.x-3.3f,y1-.24f,far},{r.x+3.3f,y1-.24f,far},{r.x+3.3f,y0-.24f,near},{r.x-3.3f,y0-.24f,near}});
            // A 1.2 m walkway, protected by a handrail, accompanies each 5.4 m carriageway.
            for(int i=0;i<11;++i){float z=far+1+i*(near-far-2)/10,y=rampHeight(z,r.base);
                color(.86f,.75f,.43f);paint(r.x+.6f,y+.015f,z,.10f,.95f);
            }
            color(.75f,.77f,.68f);face({{r.x-3.3f,y0+.018f,near},{r.x-2.1f,y0+.018f,near},{r.x-2.1f,y1+.018f,far},{r.x-3.3f,y1+.018f,far}});
            for(float x:{r.x-3.25f,r.x-2.05f,r.x+3.25f}){
                color(.25f,.38f,.39f);glBegin(GL_LINES);glVertex3f(x,y0+1,near);glVertex3f(x,y1+1,far);glEnd();
                for(int i=0;i<5;++i){float z=far+i*(near-far)/4,y=rampHeight(z,r.base);box(x,y+.5f,z,.06f,1,.06f);}
            }
            p.signAt(r.base<1?"PUBLIC PARKING P1 / P2":"P2 / UPPER DECK","2.6 M CLEARANCE / KEEP RIGHT",r.x+0.5f,r.base+2.65f,near+.5f,5.2f);
        }
        // The second ramp is reached FROM P1 through the east opening at z=33..36.
        // Paint the actual vehicle turns, rather than suggesting a ground-level
        // entrance into the elevated platform. Front screening stays at z=36.
        color(.86f,.75f,.43f);paint(-63.1f,3.525f,34.3f,4.2f,.10f);
        auto guide=[](float x,float z,float radius,bool upper){
            for(int i=0;i<12;++i){float a=kPi*i/24,b=kPi*(i+1)/24;
                auto point=[&](float t){float px=upper?x+radius*std::cos(t):x+radius*std::sin(t);
                    float pz=upper?z-radius*std::sin(t):z+radius*std::cos(t);
                    return glm::vec3{px,(upper&&pz<=12?6.7f:rampHeight(pz,3.5f))+.025f,pz};};
                auto p=point(a),q=point(b),d=glm::normalize(q-p),n=glm::vec3(-d.z,0,d.x)*.05f;
                face({p-n,p+n,q+n,q-n});
            }
        };
        guide(-61,30.9f,3.4f,false);guide(-62.1f,13.5f,4.5f,true);
        paint(-65.4f,6.725f,9,6.6f,.10f);
        p.signAt("P2 / UPPER DECK","PUBLIC PARKING",-61.65f,5.0f,31.6f,2.4f,-90);
        glPushAttrib(GL_LIGHTING_BIT|GL_CURRENT_BIT);const GLfloat glow[]={.26f,.25f,.18f,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,glow);
        color(.84f,.83f,.70f);for(float y:{3.24f,6.44f})for(float z:{19.f,29.f})paint(-68.7f,y,z,4,.12f);glPopAttrib();
        // Service vehicles: compact tugs, charging/recovery bench, marked workcell.
        for(float z:{20.f,26.f}){MatrixScope m;glTranslatef(-73.2f,.3f,z);glRotatef(90,0,1,0);glScalef(.78f,.78f,.78f);serviceTruck(0);}
        color(.22f,.36f,.39f);box(-62.3f,.95f,29,1.2f,1.3f,7);
        color(.56f,.45f,.29f);box(-62.3f,1.67f,29,1.3f,.12f,7.1f);
        p.signAt("AIRPORT SERVICE GARAGE","AIRSIDE ENTRANCE ONLY",-68,2.4f,35.7f,11,180);
        p.signAt("SERVICE VEHICLES","AUTHORISED AIRSIDE STAFF",-66,2.45f,10.25f,6,180);
        p.signAt("PUBLIC PARKING","P1 / P2 VIA INDEPENDENT RAMPS",-68,7.95f,36.15f,13);
        for(auto c:parkedCars()){MatrixScope m;glTranslatef(c.x,c.base,c.z);glRotatef(c.yaw,0,1,0);car(c.style);}
        // North and west screening gives an open parking structure a finished facade.
        color(.26f,.39f,.40f);for(float y:{4.5f,6.1f,7.7f}){
            box(-76,y,23.25f,.10f,.09f,25.5f);box(-62.15f,y,10.5f,27.7f,.09f,.10f);
        }
        for(float x:{-61.5f,-54.9f,-48.3f})for(float z:{16.f,27.f,38.f}){color(.26f,.39f,.40f);box(x,4.08f,x==-61.5f&&z==38?35.9f:z,.10f,7.55f,.10f);}
    }
private:
    static void markings(float y,int floor){
        color(.89f,.86f,.72f);for(float z:{16.f,19.f,22.f,25.f,28.f,31.f,34.f}){
            paint(-73.2f,y+.015f,z,4.8f,.08f);
        }
        color(.89f,.86f,.72f);for(float z:{16.f,22.f,28.f,34.f})paint(-63.f,y+.015f,z,2.6f,.08f);
        for(int side:{-1,1})paint(-63.f+side*1.3f,y+.015f,25,.08f,18);
        color(.88f,.69f,.25f);for(float z:{18.f,24.f,30.f})paint(-68.7f,y+.015f,z,.1f,2.3f);
        if(floor==1){color(.24f,.50f,.59f);paint(-73.2f,y+.017f,32.5f,4.6f,2.7f);}
        color(.25f,.30f,.29f);for(float z:{17.5f,20.5f,23.5f,26.5f,29.5f,32.5f})paint(-71.75f,y+.02f,z,.15f,1.6f);paint(-61.75f,y+.02f,25,.15f,18);
    }
    static void car(int variant){
        const glm::vec3 tints[]={{.42f,.49f,.50f},{.24f,.35f,.40f},{.69f,.66f,.54f},{.47f,.34f,.28f}};auto c=tints[variant%4];
        color(c.x,c.y,c.z);box(0,.55f,0,1.7f,.6f,3.9f);box(0,.98f,-.1f,1.45f,.43f,2.0f);
        color(.08f,.23f,.28f);for(int s:{-1,1})face({{s*.735f,.90f,-1},{s*.735f,1.17f,-.72f},{s*.735f,1.17f,.68f},{s*.735f,.90f,.96f}});
        face({{-.70f,.90f,1.01f},{.70f,.90f,1.01f},{.63f,1.17f,.7f},{-.63f,1.17f,.7f}});
        for(int s:{-1,1})for(float z:{-1.2f,1.25f}){MatrixScope m;glTranslatef(s*.85f,.3f,z);glRotatef(90,0,0,1);color(.09f,.12f,.13f);closedCylinder(.29f,.1f,6);}
    }
};
} // namespace team17
