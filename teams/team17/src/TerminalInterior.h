#pragma once
#include "InteriorProps.h"
#include "Airliner.h"
#include "CipDecor.h"
#include "MainTerminalDecor.h"
#include "TaxiRank.h"
#include "TerminalForecourt.h"
#include "ParkingGarage.h"
#include "AirsideSecurity.h"
#include <array>
#include <algorithm>
#include <cmath>

namespace team17 {
// One shared model supplies visible structure AND walkable collision geometry.
// All coordinates are plot-local metres. Front: +z. Aircraft: -z.
class TerminalInterior {
public:
    static constexpr float kGround=.3f,kUpper=4.3f,kFood=8.3f;
    static constexpr int kCipFloors=6; // reception, business, four two-suite floors
    struct ColliderBox{glm::vec3 minimum,maximum;};
    struct Part{glm::vec3 p,size,tint;int group,level;bool solid;};
    struct Flight{float x,z,base;int direction,group,lower;int steps=20;float width=3.6f,rise=.2f,tread=.5f;};
    static constexpr int kCheckInCount=3;
    static constexpr float kCounterZ=21.5f,kBagWallZ=18.8f,kBodyGateX=-15.8f;
    static std::array<float,3> gateCenters(){return {-12,8,24};}
    static float gateX(int i){return gateCenters()[i];}
    static float counterX(int i){return -5.0f+i*8;}
    static int counterNumber(int i){return i+2;}
    static constexpr float kInformationX=-25.2f,kInformationZ=31.9f;
    static std::vector<Flight> flights(){
        std::vector<Flight> v{{-34,30.5f,.3f,-1,0,0},{32,27.3f,.3f,-1,0,0,20,3.0f},{20,31,4.3f,-1,0,1}};
        for(int f=0;f<kCipFloors-1;++f){
            v.push_back({42.6f,25.8f,.3f+f*4,-1,1,f,10,2.2f,.20f,.50f});
            v.push_back({45.3f,21.3f,2.3f+f*4,1,1,f,10,2.2f,.20f,.50f});
        }return v;
    }
    static std::vector<glm::vec2> diningPositions(){std::vector<glm::vec2> v;
        for(float x:{-35.f,-25.f,-12.f,1.f,12.f,28.f})for(float z:{24.5f,28.5f,32.2f})v.push_back({x,z});return v;}
    static std::vector<glm::vec4> baggageBelts(){
        std::vector<glm::vec4> runs;
        for(int i=0;i<kCheckInCount;++i)runs.push_back({counterX(i)+2.6f,19.5f,1,6.2f});
        runs.push_back({-14.2f,16.5f,56.6f,1});
        return runs;
    }
    static std::array<float,2> reclaimCenters(){return {19.6f,26.4f};}
    static std::vector<glm::vec4> reclaimFeeds(){std::vector<glm::vec4> v;for(float x:reclaimCenters())v.push_back({x,14.9f,1.2f,10.2f});return v;}
    void init(Context& ctx){props_.initFont(ctx);security_.init(ctx);forecourt_.init(ctx);float sx=ctx.plot().width/160,sz=ctx.plot().depth/100;
        for(const auto& b:collisionLayout())ctx.addCollider({b.minimum.x*sx,b.minimum.y,b.minimum.z*sz},{b.maximum.x*sx,b.maximum.y,b.maximum.z*sz});}
    void lighting(glm::vec3 eye)const{
        if(eye.x>=-77&&eye.x<=-48&&eye.z>=6&&eye.z<=40){
            float base=.3f+3.2f*std::clamp(int((eye.y-.3f)/3.2f),0,2);
            const GLfloat pos[]={-68.7f,base+2.7f,24,1},diff[]={.30f,.30f,.26f,1};
            glEnable(GL_LIGHT1);glLightfv(GL_LIGHT1,GL_POSITION,pos);glLightfv(GL_LIGHT1,GL_DIFFUSE,diff);
            glLightf(GL_LIGHT1,GL_LINEAR_ATTENUATION,.06f);glLightf(GL_LIGHT1,GL_QUADRATIC_ATTENUATION,.015f);return;
        }

        if(eye.z<14||eye.z>35||eye.x< -40||eye.x>69)return;
        const GLfloat diff[]={.22f,.23f,.21f,1},ambient[]={.012f,.012f,.010f,1};
        GLfloat positions[4][4]={{-15,3.7f,28,1},{0,7.6f,23,1},{0,11.7f,26,1},{54,10.9f,27,1}};
        if(eye.x>=40)positions[3][1]=3.7f+4*std::clamp(int((eye.y-.3f)/4),0,kCipFloors-1);
        for(int i=0;i<4;++i){auto id=GL_LIGHT1+i;glEnable(id);glLightfv(id,GL_POSITION,positions[i]);glLightfv(id,GL_DIFFUSE,diff);glLightfv(id,GL_AMBIENT,ambient);glLightf(id,GL_LINEAR_ATTENUATION,.045f);glLightf(id,GL_QUADRATIC_ATTENUATION,.012f);}}
    // Highest storey still drawn in a cutaway mode (R): terminal 0..2, CIP 0..5.
    static int topLevel(int cut,int group=0){return visibleLevel(cut,group);}
    // Shell = structure seen from outside: slabs, walls, stairs, glazing, signs.
    void drawMainShell(int cut)const{
        drawParts(0,cut,-1);
        for(auto s:flights())if(s.group==0&&(cut<3||s.lower==0))stairRails(s);
        ceilingStrips(cut);MainTerminalDecor::accents(props_,visibleLevel(cut));exteriorSigns();windows(0,cut);
    }
    // Furniture of one storey. A storey is hidden by the slabs above and below,
    // so the zone draws only the storey the viewer stands on (visibility culling).
    void drawMainFurniture(int level)const{
        drawParts(0,1,level);
        if(level==0){ground();bagGlass();exchangeGlass();}
        else if(level==1){departures();shopGlass();}
        else foodCourt();
    }
    void drawMain(int cut)const{
        drawMainShell(cut);for(int level=0;level<=visibleLevel(cut);++level)drawMainFurniture(level);
    }
    void drawGarage()const{ParkingGarage::draw(props_);security_.garageScreens();}
    void drawSecurity()const{security_.draw(props_);}
    void drawTaxi()const{TaxiRank::draw(props_);}
    void drawForecourt()const{forecourt_.draw(props_);}
    void drawCipShell(int cut)const{
        drawParts(1,cut,-1);CipDecor::frontage(props_,visibleLevel(cut,1));
        for(auto s:flights())if(s.group==1&&(cut<2||s.lower<visibleLevel(cut,1)))stairRails(s);
        CipDecor::ceiling(visibleLevel(cut,1));cipStairGlass(cut);windows(1,cut);
        if(cut==0){label("AP CIP / PRIVATE LOUNGE","RECEPTION / BUSINESS / SUITES",54,24.9f,34.8f,10);
            color(.25f,.39f,.39f);for(float x:{50.f,58.f})box(x,24.9f,34.7f,.08f,.50f,.08f);}
    }
    void drawCipFurniture(int floor)const{
        drawParts(1,1,floor);
        if(floor==0)CipDecor::ground(props_);else if(floor==1)cipBusiness();else CipDecor::suites(props_,floor);
    }
    void drawCip(int cut)const{
        drawCipShell(cut);for(int f=0;f<=visibleLevel(cut,1);++f)drawCipFurniture(f);
    }
    static glm::vec3 bridgeStart(int i){return {-25.0f+i*25,4.3f,7};}
    static glm::vec3 bridgeEnd(int i){return Airliner::turn(i);}
    static glm::vec3 boardingDoor(int i){return Airliner::door(i);}
    static glm::vec3 bridgeTurnApproach(int i){auto b=bridgeEnd(i);return b+glm::normalize(bridgeStart(i)-b)*.65f;}
    static std::vector<glm::vec3> spineWalls(){
        std::vector<glm::vec3> walls;
        for(auto q:std::array<glm::vec2,4>{{{-28,-26.6f},{-23.4f,-1.6f},{1.6f,23.4f},{26.6f,31}}})walls.push_back({(q.x+q.y)/2,7,q.y-q.x});
        for(auto q:std::array<glm::vec2,4>{{{-28,-13.4f},{-10.6f,6.6f},{9.4f,22.6f},{25.4f,31}}})walls.push_back({(q.x+q.y)/2,11,q.y-q.x});
        return walls;
    }
    void drawBridges()const{
        drawParts(2,0);
        color(.12f,.31f,.36f);box(1.5f,6.55f,9,59,.16f,4);
        for(auto q:spineWalls())at(q.x,4.3f,q.y,[q]{bridgeWall(q.z);});
        for(int i=0;i<3;++i){
            auto a=bridgeStart(i),b=bridgeEnd(i),delta=a-b,mid=(a+b)*.5f;
            float horizontal=std::hypot(delta.x,delta.z);
            MatrixScope m;glTranslatef(mid.x,mid.y,mid.z);
            glRotatef(std::atan2(delta.x,delta.z)*180/kPi,0,1,0);
            glRotatef(-std::atan2(delta.y,horizontal)*180/kPi,1,0,0);
            bridge(glm::length(delta),2.8f,0,true,2.5f);
        }
        for(int i=0;i<3;++i){
            auto b=bridgeEnd(i),c=boardingDoor(i);
            // A level side-facing cuff meets the actual door plane, not the fuselage centre.
            at((b.x+c.x)/2,b.y,b.z,[&]{glRotatef(90,0,1,0);bridge(c.x-b.x,1.8f,0,true,1.5f,-1);});
            color(.35f,.56f,.60f);box(b.x-.72f,b.y+.50f,b.z,1.45f,1.0f,.08f);
            at(b.x-.72f,b.y,b.z,[]{bridgeWall(1.45f);});
        }
        for(int i=0;i<3;++i){float x=-25+i*25;label("A0"+std::to_string(i+1),"AIRCRAFT BRIDGE",x,6.5f,10.8f,4);}
    }
    static std::vector<ColliderBox> collisionLayout(){
        std::vector<ColliderBox> out;
        for(const auto& p:parts())if(p.solid)out.push_back({p.p-p.size*.5f,p.p+p.size*.5f});
        // All stairs have 20 cm treads. Paired collision slices are 40 cm,
        // below the host's 45 cm step limit, with continuous walking support.
        for(auto s:flights())for(int i=0;i<s.steps;i+=2){
            int n=2;float z=s.z+s.direction*(i+(n-1)*.5f)*s.tread,top=s.base+(i+n)*s.rise;
            out.push_back({{s.x-s.width/2,top-n*s.rise,z-n*s.tread/2},{s.x+s.width/2,top,z+n*s.tread/2}});
        }
        // Five support slices: 41 cm maximum, below the 45 cm host step limit.
        // Five collision slices: <=26 cm risers, below the host 45 cm step limit; visible ramp remains smooth.
        for(int j=0;j<3;++j){auto a=bridgeStart(j),b=bridgeEnd(j),d=b-a;
            const float halfWidth=1.4f*glm::length(glm::vec2(d.x,d.z))/std::abs(d.z);
            for(int i=0;i<5;++i){auto p=a+d*((i+.5f)/5);float dz=std::abs(d.z)/5;
                out.push_back({{p.x-halfWidth,p.y-.20f,p.z-dz/2},{p.x+halfWidth,p.y,p.z+dz/2}});}
            // Side boxes protect the glass while keeping the centre walking lane clear.
            glm::vec3 right{std::abs(d.z),0,d.x};right=glm::normalize(right)*1.4f;
            for(int side:{-1,1}){float t=side==1?1-2.5f/glm::length(d):1;
                auto p=a+right*float(side),q=a+d*t+right*float(side);
                out.push_back({{std::min(p.x,q.x)-.04f,std::min(p.y,q.y),std::min(p.z,q.z)-.04f},{std::max(p.x,q.x)+.04f,std::max(p.y,q.y)+2.2f,std::max(p.z,q.z)+.04f}});
            }
        }
        for(int i=0;i<3;++i){auto b=bridgeEnd(i),c=boardingDoor(i),p=Airliner::center(i);float y=c.y;
            out.push_back({{b.x,y-.20f,b.z-.9f},{c.x,y,b.z+.9f}}); // level boarding cuff
            out.push_back({{b.x,y,b.z-.94f},{c.x,y+2.05f,b.z-.86f}});
            out.push_back({{b.x+1.5f,y,b.z+.86f},{c.x,y+2.05f,b.z+.94f}}); // open turn from sloped corridor
            out.push_back({{b.x-1.45f,y,b.z-.04f},{b.x,y+2.05f,b.z+.04f}});
            out.push_back({{p.x-1.45f,y-.20f,p.z-4},{p.x+1.1f,y,p.z+8.55f}}); // cabin and threshold
            out.push_back({{p.x-1.5f,y,p.z-4},{p.x-.6f,y+2,p.z+5}}); // occupied left seating bank
            out.push_back({{p.x-1.5f,y,p.z+6.8f},{p.x-.48f,y+2,p.z+8.6f}});
            out.push_back({{p.x+.48f,y,p.z-4},{p.x+1.4f,y+2,p.z+8.6f}}); // occupied right seating bank
            for(float z:{-4.05f,8.55f})out.push_back({{p.x-1.5f,y,p.z+z-.05f},{p.x+1.4f,y+2,p.z+z+.05f}});
        }
        for(float x:gateCenters())for(int side:{-1,1})out.push_back({{x+side*1.4f-.04f,4.3f,11},{x+side*1.4f+.04f,6.5f,14.2f}});
        // One occupied booth volume covers the desk and checkpoint partition to its rear.
        out.push_back({{26.7f,4.3f,28.9f},{28.6f,7.8f,30.65f}});
        // Baggage ports are service openings; passengers enter through the east-side reclaim door.
        out.push_back({{15,.3f,17.9f},{29.9f,4,18.1f}});
        for(float x:reclaimCenters())out.push_back({{x-2.4f,.3f,18.1f},{x+2.4f,1.0f,27}});
        for(int i=0;i<2;++i){float z=30.0f+i*2.7f;out.push_back({{13.7f,.3f,z-.45f},{14.5f,1.7f,z+.45f}});}
        out.push_back({{kInformationX-.7f,.3f,kInformationZ-1.2f},{kInformationX+.7f,1.55f,kInformationZ+1.2f}}); // information desk in the corner west of entry screening
        out.push_back({{34.8f,4.3f,27.86f},{40.2f,6.5f,27.94f}});
        out.push_back({{34.8f,4.3f,31.06f},{40.2f,6.5f,31.14f}});
        out.push_back({{-39.8f,.3f,17.66f},{-28.0f,3.55f,17.74f}}); // glass at final baggage exit only
        // Conservative furniture footprints keep walkers off tables and beds.
        // Dining furniture is decorative; reserve the finite collision budget
        // for the secure perimeter, public vehicle ramps and parked vehicles.
        out.push_back({{-8.8f,.3f,32.9f},{-2.1f,1.4f,33.8f}});
        out.push_back({{-21.6f,8.3f,31.75f},{-15.4f,9.5f,33.75f}});
        // The repeated bed footprints are inaccessible occupied columns on all suite floors.
        for(int i=0;i<2;++i){float x=50.5f+i*10.5f;out.push_back({{x-1.3f,8.3f,22.1f},{x+1.3f,24.3f,24.1f}});}
        for(float x:{-13.f,-7.f,-1.f})out.push_back({{x-.525f,4.3f,25.6f},{x+.525f,6.1f,30.8f}});
        for(auto b:ParkingGarage::collisionLayout())out.push_back({b.a,b.b});
        for(auto b:AirsideSecurity::collisionLayout())out.push_back({b.a,b.b});
        for(float x:{8.0f,11.5f})for(float z:{25.0f,30.0f})out.push_back({{x-.5f,4.3f,z-1.65f},{x+.5f,5.7f,z+1.65f}});
        out.push_back({{13.7f,4.3f,22.2f},{14.3f,5.3f,25.2f}});out.push_back({{13.3f,4.3f,32.1f},{14.1f,5.65f,32.9f}});
        out.push_back({{-24.6f,.3f,18.9f},{-24.4f,3.5f,23.4f}});
        out.push_back({{-15.6f,.3f,18.9f},{-15.4f,3.5f,20.3f}});out.push_back({{-15.6f,.3f,21.7f},{-15.4f,3.5f,23.4f}});
        out.push_back({{-24.6f,.3f,23.2f},{-15.4f,3.5f,23.85f}});
        for(auto q:TaxiRank::occupied())out.push_back({{q.x-q.z/2,.17f,q.y-q.w/2},{q.x+q.z/2,1.50f,q.y+q.w/2}});
        for(float x:{51.4f,60.f})out.push_back({{x-.05f,.30f,44.35f},{x+.05f,2.92f,44.45f}});
        // Merge touching coplanar boxes only when their rectangular union is exact.
        // This changes neither the walkable area nor any collision boundary.
        for(size_t i=0;i<out.size();){bool inside=false;for(size_t j=0;j<out.size();++j)if(i!=j){auto a=out[i],b=out[j];
            if(glm::all(glm::greaterThanEqual(a.minimum,b.minimum))&&glm::all(glm::lessThanEqual(a.maximum,b.maximum))){inside=true;break;}}
            if(inside)out.erase(out.begin()+i);else ++i;
        }
        bool merged=true;while(merged){merged=false;
            for(size_t i=0;i<out.size()&&!merged;++i)for(size_t j=i+1;j<out.size()&&!merged;++j)for(int axis=0;axis<3&&!merged;++axis){
                int b=(axis+1)%3,c=(axis+2)%3;auto a=out[i],d=out[j];auto eq=[](float x,float y){return std::abs(x-y)<.0001f;};
                if(eq(a.minimum[b],d.minimum[b])&&eq(a.maximum[b],d.maximum[b])&&eq(a.minimum[c],d.minimum[c])&&eq(a.maximum[c],d.maximum[c])&&a.minimum[axis]<=d.maximum[axis]+.0001f&&d.minimum[axis]<=a.maximum[axis]+.0001f){
                    out[i]={glm::min(a.minimum,d.minimum),glm::max(a.maximum,d.maximum)};out.erase(out.begin()+j);merged=true;}
            }
        }
        return out;
    }
private:
    InteriorProps props_;AirsideSecurity security_;TerminalForecourt forecourt_;
    template<class F>static void at(float x,float y,float z,F fn){MatrixScope m;glTranslatef(x,y,z);fn();}
    void label(const std::string& a,const std::string& b,float x,float y,float z,float w=5,float yaw=0)const{props_.signAt(a,b,x,y,z,w,yaw);}
    static int visibleLevel(int cut,int group=0){return cut<2?(group==1?kCipFloors-1:2):3-cut;}
    static const std::vector<Part>& parts(){static const auto all=build();return all;}
    static std::vector<Part> build(){
        std::vector<Part> v;int group=0,level=0;
        const glm::vec3 wall{.83f,.81f,.75f},floor{.47f,.46f,.40f},rail{.25f,.39f,.39f};
        auto add=[&](float x,float y,float z,float w,float h,float d,glm::vec3 c,bool solid=true){if(group==1){if(c==wall)c={.83f,.81f,.75f};else if(c==floor){c={.47f,.46f,.40f};if(d<.3f)solid=false;}}v.push_back({{x,y,z},{w,h,d},c,group,level,solid});};
        auto xrayStation=[&](float x,float base,float z){
            add(x,base+.80f,z,6.4f,.24f,1.3f,{.20f,.32f,.35f});
            for(float dx:{-2.6f,2.6f})for(int side:{-1,1})add(x+dx,base+.34f,z+side*.48f,.12f,.68f,.12f,rail,false);
            for(int side:{-1,1})add(x,base+1.52f,z+side*.76f,1.8f,1.2f,.14f,{.57f,.65f,.65f},false);
            add(x,base+2.17f,z,1.8f,.14f,1.66f,{.57f,.65f,.65f},false);
        };
        struct Rect{float x0,x1,z0,z1;};
        auto slab=[&](Rect r,float y,std::vector<Rect> holes){std::vector<Rect> cells{r};
            for(auto h:holes){std::vector<Rect> next;for(auto a:cells){float l=std::max(a.x0,h.x0),r0=std::min(a.x1,h.x1),n=std::max(a.z0,h.z0),s=std::min(a.z1,h.z1);
                if(l>=r0||n>=s){next.push_back(a);continue;}
                if(a.x0<l)next.push_back({a.x0,l,a.z0,a.z1});if(r0<a.x1)next.push_back({r0,a.x1,a.z0,a.z1});
                if(a.z0<n)next.push_back({l,r0,a.z0,n});if(s<a.z1)next.push_back({l,r0,s,a.z1});}cells=next;}
            for(auto a:cells)add((a.x0+a.x1)/2,y-.12f,(a.z0+a.z1)/2,a.x1-a.x0,.24f,a.z1-a.z0,floor);};
        // Segmented wall with a clear opening and an actual lintel at every door.
        // At check-in, solid feed belts already block the low baggage ports.
        auto wallH=[&](float z,float from,float to,float y,float height,std::vector<glm::vec3> doors,bool solid=true){
            std::sort(doors.begin(),doors.end(),[](auto a,auto b){return a.x<b.x;});float cursor=from;
            for(auto door:doors){float l=door.x-door.y/2,r=door.x+door.y/2;
                if(l>cursor)add((cursor+l)/2,y+height/2,z,l-cursor,height,.20f,wall,solid);
                if(height>door.z)add(door.x,y+(height+door.z)/2,z,door.y,height-door.z,.20f,wall,solid && door.z<1.85f && z!=kBagWallZ && z!=14);cursor=r;}
            if(cursor<to)add((cursor+to)/2,y+height/2,z,to-cursor,height,.20f,wall,solid);};
        auto wallV=[&](float x,float from,float to,float y,float height,std::vector<glm::vec3> doors){
            std::sort(doors.begin(),doors.end(),[](auto a,auto b){return a.x<b.x;});float cursor=from;
            for(auto door:doors){float l=door.x-door.y/2,r=door.x+door.y/2;
                if(l>cursor)add(x,y+height/2,(cursor+l)/2,.20f,height,l-cursor,wall);
                if(height>door.z)add(x,y+(height+door.z)/2,door.x,.20f,height-door.z,door.y,wall,door.z<1.85f);cursor=r;}
            if(cursor<to)add(x,y+height/2,(cursor+to)/2,.20f,height,to-cursor,wall);};
        for(level=0;level<3;++level){float y=.3f+4*level;
            std::vector<Rect> holes;
            if(level==1)holes={{-36.2f,-31.8f,20.75f,30.8f},{29.8f,34.2f,17.55f,27.55f}};
            if(level==2)holes={{17.8f,22.2f,21.25f,31.3f}};
            slab({-39.8f,34.8f,14.2f,33.8f},y,holes);
            wallH(34,-40,35,y,3.82f,level==0?std::vector<glm::vec3>{{-18,5,2.9f},{24,3.4f,2.9f}}:std::vector<glm::vec3>{});
            wallH(14,-40,35,y,3.82f,level==0?std::vector<glm::vec3>{{19.6f,1.8f,1.8f},{26.4f,1.8f,1.8f}}:level==1?std::vector<glm::vec3>{{-12,3,2.8f},{8,3,2.8f},{24,3,2.8f}}:std::vector<glm::vec3>{});
            wallV(-40,14,34,y,3.82f,level==0?std::vector<glm::vec3>{{16.5f,1.5f,1.95f}}:std::vector<glm::vec3>{});
            wallV(35,14,34,y,3.82f,level==1?std::vector<glm::vec3>{{29.5f,3.2f,2.8f}}:std::vector<glm::vec3>{});
            // Continuous exterior bands, recessed floor edges: no coplanar strips.
            add(-2.5f,y+3.82f,34.08f,75.4f,.16f,.35f,{.79f,.83f,.79f},false);
            add(-2.5f,y+3.82f,13.92f,75.4f,.16f,.35f,{.79f,.83f,.79f},false);
        }
        level=3;add(-2.5f,12.45f,24,77,.3f,22,{.10f,.30f,.35f},false);
        for(int i=0;i<9;++i)add(-36+i*8,12.83f,24,.16f,.45f,22,{.91f,.63f,.22f},false);
        level=0;add(-18,3.4f,36,14,.20f,4,{.11f,.31f,.36f},false);
        for(int s:{-1,1})add(-18+s*6,1.65f,37,.16f,3.3f,.16f,rail);
        // Ground: publicly accessible west stairs, baggage handling behind check-in.
        wallV(-28,14.2f,kBagWallZ,.3f,3.7f,{{16.5f,1.5f,1.95f}});
        wallV(15,14.2f,34,.3f,3.7f,{});
        std::vector<glm::vec3> bagDoors;
        for(int i=0;i<kCheckInCount;++i)bagDoors.push_back({counterX(i)+2.6f,1.5f,1.8f});
        wallH(kBagWallZ,-28,15,.3f,3.7f,bagDoors);
        for(int i=0;i<kCheckInCount;++i){float x=counterX(i);
            add(x,.88f,kCounterZ,3.4f,1.16f,1.2f,{.75f,.75f,.66f});
        }
        for(auto b:baggageBelts())add(b.x,.90f,b.y,b.z,.30f,b.w,{.15f,.27f,.30f});
        // Screened passengers leave to the EAST, directly into the check-in queues.
        wallV(-24,29,34,.3f,3.7f,{});
        wallV(-15,29,34,.3f,3.7f,{{30.05f,1.9f,2.5f},{32.2f,2,2.8f}});
        wallH(29,-24,-15,.3f,3.7f,{});
        xrayStation(-15,.3f,30.05f);
        // The final outward belt is behind a glass partition, not the bag-drop feeds.
        for(float x:{-39.75f,-35.85f,-31.95f,-28.05f})add(x,1.925f,17.7f,.06f,3.25f,.06f,rail,false);
        for(float y:{.35f,3.55f})add(-33.9f,y,17.7f,11.8f,.06f,.06f,rail,false);
        // The rear feed gallery is staff-only. Passenger entry is on the east side.
        wallH(18,15,29.9f,.3f,3.7f,{{19.6f,1.8f,1.8f},{26.4f,1.8f,1.8f}},false);
        wallV(29.9f,18,28.8f,.3f,3.7f,{{28,1.4f,2.8f}});
        wallH(28.8f,15,29.9f,.3f,3.7f,{{20,2.4f,2.8f},{27.2f,2.4f,2.8f}});
        for(auto b:reclaimFeeds())add(b.x,.85f,b.y,b.z,.20f,b.w,{.20f,.32f,.35f});
        // L1: public landing -> security -> passport -> secure retail/concourse.
        level=1;wallV(-27,14.2f,33.8f,4.3f,3.7f,{{18,3,2.8f},{21,1.9f,2.5f}});wallV(-20,14.2f,33.8f,4.3f,3.7f,{{18,3,2.8f}});
        wallH(16,-19.9f,34.8f,4.3f,3.7f,{{-12,2.6f,2.8f},{8,2.6f,2.8f},{24,2.6f,2.8f}});
        // Arrival passport corridor runs beside the stair; its only hall entry is at the front.
        wallV(26.8f,14.2f,29,4.3f,3.5f,{});
        wallH(29,26.8f,29.8f,4.3f,3.5f,{{29.2f,1.2f,2.7f}},false);
        // Separate carry-on opening: the belt crosses the wall beside the body gate.
        xrayStation(-27,4.3f,21);
        // A real walk-in shop, with three multi-tier shelves and clear aisles.
        wallV(-16,22,33.8f,4.3f,3.0f,{});wallV(4,22,33.8f,4.3f,3.0f,{});
        wallH(22,-16,4,4.3f,3.0f,{{-4,4,2.7f}});
        for(float x:{-13.0f,-7.0f,-1.0f}){
            for(float h:{.35f,.95f,1.55f})add(x,4.3f+h,28.2f,1.05f,.12f,5.2f,{.50f,.40f,.28f},false);
            for(int side:{-1,1})add(x,5.18f,28.2f+side*2.55f,.10f,1.75f,.10f,rail,false);
        }
        // Raised gate links and segmented concourse: final check before each bay.
        group=2;
        add(1.5f,4.18f,9,59,.24f,4,{.49f,.61f,.62f});
        for(float x:gateCenters())add(x,4.18f,12.6f,2.8f,.24f,3.2f,{.49f,.61f,.62f});
        for(float x:{-6.0f,18.0f})add(x,5.4f,9,.12f,2.2f,4,{.36f,.53f,.57f});
        for(auto q:spineWalls())add(q.x,4.7f,q.y,q.z,.8f,.08f,{.35f,.56f,.60f});
        // C I P: ground lounge, first-floor business, upper-floor actual bedrooms.
        group=1;
        for(level=0;level<kCipFloors;++level){float y=.3f+4*level;
            slab({40.2f,67.8f,20.2f,33.8f},y,level?std::vector<Rect>{{41.25f,46.65f,20.3f,26.05f}}:std::vector<Rect>{});
            wallH(34,40,68,y,4.0f,level==0?std::vector<glm::vec3>{{54,4.4f,2.9f}}:std::vector<glm::vec3>{});
            wallH(20,40,68,y,4.0f,{});
            wallV(40,20,34,y,4.0f,level==1?std::vector<glm::vec3>{{29.5f,3.2f,2.8f}}:std::vector<glm::vec3>{});wallV(68,20,34,y,4.0f,{});
        }
        level=kCipFloors;add(54,24.45f,27,30,.3f,16,{.12f,.31f,.34f},false);
        // Gold parapet rim around the CIP roof (Phase 1 covered the whole roof in gold).
        for(int s:{-1,1}){add(54,24.75f,27+s*7.85f,30,.3f,.3f,{.88f,.65f,.26f},false);add(54+s*14.85f,24.75f,27,.3f,.3f,15.4f,{.88f,.65f,.26f},false);}
        level=0;add(54,3.5f,36,10,.2f,4,rail,false);
        // Ground washroom is private; its door opens towards the cafe aisle.
        level=0;wallV(63,20.2f,25,.3f,2.8f,{});wallH(25,63,67.8f,.3f,2.8f,{{65.4f,1.3f,2.5f}});
        // Business-floor meeting room, beside a clear bridge/stair corridor.
        level=1;wallV(58,20.2f,27.8f,4.3f,3.3f,{});wallH(27.8f,58,67.8f,4.3f,3.3f,{{63,1.8f,2.7f}});
        // Two larger suites, each with an actual en-suite bathroom entrance.
        for(level=2;level<kCipFloors;++level){float base=.3f+4*level;
            for(float x:{47.0f,57.5f})wallV(x,20.2f,27.7f,base,4.0f,{});
            for(int i=0;i<2;++i){float x=50.5f+i*10.5f;
                wallH(27.7f,47+i*10.5f,57.5f+i*10.5f,base,4.0f,{{x+1.9f,1.8f,2.6f}});
                wallV(x+3,20.2f,24.3f,base,4.0f,{});wallH(24.3f,x+3,x+7,base,4.0f,{{x+5,1.3f,2.5f}});
            }
        }
        // Inset main stairs and two short return flights per CIP level.
        for(auto s:flights()){
            group=s.group;level=s.lower;
            for(int i=0;i<s.steps;++i){float top=s.base+(i+1)*s.rise;add(s.x,top-s.rise/2,s.z+s.direction*i*s.tread,s.width,s.rise,s.tread,{.58f,.64f,.62f},false);}
            if(s.group==0){level=s.lower+1;float mid=s.z+s.direction*4.75f;
                for(int side:{-1,1})add(s.x+side*2.1f,s.base+4.65f,mid,.08f,1.3f,10.05f,rail);
                add(s.x,s.base+4.65f,s.z-s.direction*.3f,4.2f,1.3f,.08f,rail);
            }
        }
        group=1;
        for(level=0;level<kCipFloors-1;++level)add(43.95f,2.18f+level*4,20.675f,4.9f,.24f,.75f,floor);
        // Clear glazing protects the stacked stair flights. Continuous wall
        // volumes merge vertically; access remains open at every front landing.
        level=1;for(float x:{41.25f,43.95f,46.65f})
            add(x,12.3f,23.6f,.08f,24,4.9f,rail);
        group=2;level=1;add(37.5f,4.18f,29.5f,5.4f,.24f,3.2f,{.49f,.61f,.62f});
        return v;
    }
    // Structure seen from outside: slabs, perimeter walls, roof, bands, canopy, bridges.
    // Everything else (partitions, counters, stairs, belts) belongs to one storey.
    static bool isShellPart(const Part& p){
        auto near=[](float a,float b){return std::abs(a-b)<.02f;};
        if(p.group==2||p.level==(p.group==1?kCipFloors:3))return true;
        if(p.size.y==.24f&&p.tint==glm::vec3(.47f,.46f,.40f))return true;           // floor slab
        if(p.p.z>34.05f||p.p.z<13.95f)return true;                                  // outside the hall
        const bool thinZ=p.size.z<=.21f,thinX=p.size.x<=.21f;
        if(p.group==0)return (thinZ&&(near(p.p.z,34)||near(p.p.z,14)))||(thinX&&(near(p.p.x,-40)||near(p.p.x,35)));
        return (thinZ&&(near(p.p.z,34)||near(p.p.z,20)))||(thinX&&(near(p.p.x,40)||near(p.p.x,68)));
    }
    // storey = -2: every part (Phase 1 behaviour); -1: shell only; n >= 0: inside parts of storey n.
    static void drawParts(int group,int cut,int storey=-2){for(const auto& p:parts()){
        if(p.group!=group)continue;
        if(storey==-1&&!isShellPart(p))continue;
        if(storey>=0&&(isShellPart(p)||p.level!=storey))continue;
        if(p.group==1&&p.size.y==24&&p.size.x==.08f)continue;
        if(cut>1&&p.tint.x==.58f&&p.size.y==.2f&&p.level>=visibleLevel(cut,group))continue;
        if(p.level==(group==1?kCipFloors:3)){if(cut)continue;}else if(p.level>visibleLevel(cut,group))continue;
        color(p.tint.x,p.tint.y,p.tint.z);
        bool outer=p.group<2 && p.size.z==.20f && p.size.y>2.9f && (p.p.z==34 || (p.group==0&&p.p.z==14)||(p.group==1&&p.p.z==20));
        if(p.group==0&&p.level==1&&p.p.z==22&&p.size.y==3.0f){
            color(.42f,.31f,.21f);box(p.p.x,4.75f,p.p.z,p.size.x,.90f,p.size.z);
            color(.25f,.39f,.39f);box(p.p.x,7.2f,p.p.z,p.size.x,.20f,p.size.z);
        }else if(outer)facadeWall(p);else{
            // A full-height partition ends inside or just under the slab above: its top is never seen.
            FaceCull::skipTop=cut==0&&p.group<2&&p.size.y>=2.5f&&std::min(p.size.x,p.size.z)<=.25f;
            box(p.p.x,p.p.y,p.p.z,p.size.x,p.size.y,p.size.z);FaceCull::skipTop=false;
        }
        if(p.group==0&&p.tint.x==.47f&&p.size.y==.24f&&p.level>0){
            color(.80f,.79f,.71f);face({{p.p.x-p.size.x/2,p.p.y-.123f,p.p.z-p.size.z/2},{p.p.x+p.size.x/2,p.p.y-.123f,p.p.z-p.size.z/2},{p.p.x+p.size.x/2,p.p.y-.123f,p.p.z+p.size.z/2},{p.p.x-p.size.x/2,p.p.y-.123f,p.p.z+p.size.z/2}});
        }
        if(p.group==0&&p.tint.x==.47f&&p.size.y==.24f){
            float x0=p.p.x-p.size.x/2,x1=p.p.x+p.size.x/2,z0=p.p.z-p.size.z/2,z1=p.p.z+p.size.z/2,y=p.p.y+.132f;
            color(.40f,.40f,.35f);glNormal3f(0,1,0);glBegin(GL_QUADS);
            for(float x=std::ceil(x0/4)*4;x<x1-.02f;x+=4){glVertex3f(x,y,z0);glVertex3f(x+.018f,y,z0);glVertex3f(x+.018f,y,z1);glVertex3f(x,y,z1);}
            for(float z=std::ceil(z0/4)*4;z<z1-.02f;z+=4){glVertex3f(x0,y,z);glVertex3f(x1,y,z);glVertex3f(x1,y,z+.018f);glVertex3f(x0,y,z+.018f);}glEnd();
        }
    }}
    struct Window {float x,y,z;int group,level,side;float width=2;};
    static std::vector<Window> facadeWindows(){
        std::vector<Window> w;
        auto row=[&](int group,int level,int side,std::initializer_list<float> xs){
            for(float x:xs)w.push_back({x,2.2f+4*level,side>0?34.0f:group?20.0f:14.0f,group,level,side});};
        row(0,0,1,{-13,-6,1,8,29});row(0,1,1,{-34,-23,-11,1,9,25});row(0,2,1,{-27,-14,-1,12,28});
        row(0,1,-1,{-35});row(0,2,-1,{27});
        row(1,0,1,{44,58,65});row(1,1,1,{46,56,63});row(1,2,1,{49,56,63});
        row(1,0,-1,{60.5f});row(1,1,-1,{65});row(1,2,-1,{52,62.5f});
        for(int f=3;f<kCipFloors;++f){row(1,f,1,{49,56,63});row(1,f,-1,{52,62.5f});}
        w.push_back({-18.5f,10.2f,34,0,2,1,6});return w;
    }
    // Render both wall skins around each opening. The original solid wall collider
    // remains continuous because glazing is a physical passenger boundary.
    static void facadeWall(const Part& p){
        struct R{float l,r,b,t;};
        std::vector<R> cells{{p.p.x-p.size.x/2,p.p.x+p.size.x/2,p.p.y-p.size.y/2,p.p.y+p.size.y/2}};
        std::vector<R> holes;
        for(auto w:facadeWindows())if(w.group==p.group&&w.level==p.level&&std::abs(w.z-p.p.z)<.01f){
            R h{w.x-w.width/2,w.x+w.width/2,w.y-.875f,w.y+.875f};
            if(h.l<p.p.x-p.size.x/2||h.r>p.p.x+p.size.x/2)continue;
            holes.push_back(h);std::vector<R> next;
            for(auto a:cells){float l=std::max(a.l,h.l),r=std::min(a.r,h.r),b=std::max(a.b,h.b),t=std::min(a.t,h.t);
                if(l>=r||b>=t){next.push_back(a);continue;}
                if(a.l<l)next.push_back({a.l,l,a.b,a.t});if(r<a.r)next.push_back({r,a.r,a.b,a.t});
                if(a.b<b)next.push_back({l,r,a.b,b});if(t<a.t)next.push_back({l,r,t,a.t});}cells=next;
        }
        float f=p.p.z+.1f,k=p.p.z-.1f;
        for(auto a:cells){face({{a.l,a.b,f},{a.r,a.b,f},{a.r,a.t,f},{a.l,a.t,f}});face({{a.r,a.b,k},{a.l,a.b,k},{a.l,a.t,k},{a.r,a.t,k}});}
        for(auto h:holes){face({{h.l,h.b,k},{h.l,h.b,f},{h.l,h.t,f},{h.l,h.t,k}});face({{h.r,h.b,f},{h.r,h.b,k},{h.r,h.t,k},{h.r,h.t,f}});
            face({{h.l,h.b,k},{h.r,h.b,k},{h.r,h.b,f},{h.l,h.b,f}});face({{h.l,h.t,f},{h.r,h.t,f},{h.r,h.t,k},{h.l,h.t,k}});}
    }
    static void windows(int group,int cut){
        for(int level=0;level<=visibleLevel(cut,group);++level){MatrixScope floorFrame;glTranslatef(0,4.0f*level,0);
            for(auto w:facadeWindows())if(w.group==group&&w.level==level){
                MatrixScope module;glTranslatef(w.x,w.y-4.0f*level,w.z+w.side*.12f);if(w.side<0)glRotatef(180,0,1,0);glScalef(w.width/2,1,1);windowModule();
            }
        }
    }
    static void ceilingStrips(int cut){
        if(cut==0){color(.80f,.79f,.71f);face({{-39.8f,12.06f,14.2f},{34.8f,12.06f,14.2f},{34.8f,12.06f,33.8f},{-39.8f,12.06f,33.8f}});}

        glPushAttrib(GL_LIGHTING_BIT|GL_CURRENT_BIT);const GLfloat glow[]={.40f,.39f,.28f,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,glow);
        color(.82f,.82f,.68f);for(int level=0;level<=visibleLevel(cut);++level)for(float x:{-26.0f,-8.0f,10.0f,28.0f})for(float z:{20.0f,30.0f})paint(x,3.99f+4*level,z,5,.14f);
        glPopAttrib();
    }
    static void stairRails(Flight s){
        for(int side:{-1,1}){
            MatrixScope m;glTranslatef(s.x+side*(s.width/2+.1f),s.base+s.steps*s.rise/2+.95f,s.z+s.direction*(s.steps-1)*s.tread/2);
            glRotatef(s.direction>0?-21.8f:21.8f,1,0,0);color(.19f,.34f,.38f);box(0,0,0,.07f,.07f,s.steps*std::hypot(s.rise,s.tread)+.03f);
        }
        for(int i=0;i<s.steps;++i){color(.89f,.71f,.25f);paint(s.x,s.base+(i+1)*s.rise+.023f,s.z+s.direction*i*s.tread,s.width,.045f);}
    }
    // Draw signs and arrowheads ABOVE their route; never across a doorway at eye level.
    static void arrow(float x,float y,float z,float yaw,glm::vec3 c,float length=1.5f){
        MatrixScope m;glTranslatef(x,y,z);glRotatef(yaw,0,1,0);glDisable(GL_LIGHTING);color(c.x,c.y,c.z);
        paint(0,.008f,0,.16f,length);glNormal3f(0,1,0);glBegin(GL_TRIANGLES);glVertex3f(0,.018f,-length*.9f);glVertex3f(-.48f,.018f,-length*.3f);glVertex3f(.48f,.018f,-length*.3f);glEnd();glEnable(GL_LIGHTING);
    }
    void ground()const{
        for(int i=0;i<kCheckInCount;++i){float x=counterX(i);
            at(x,.3f,kCounterZ,[&,i]{
                color(.43f,.31f,.21f);box(0,1.23f,0,3.55f,.10f,1.3f);at(-.9f,1.28f,0,[]{InteriorProps::monitor();});
                color(.14f,.27f,.30f);box(.9f,1.3f,.15f,.45f,.06f,.35f);
                label("CHECK-IN "+std::to_string(counterNumber(i)),i==0?"ECONOMY":"BUSINESS / PRIORITY",0,2.1f,-.1f,4.5f);
                at(0,0,3.2f,[]{InteriorProps::queue(3.4f,4);});
                if(i%2==1)at(0,0,-1.4f,[]{InteriorProps::person(0);});
            });
            at(x+2.6f,1.06f,20.5f,[i]{InteriorProps::bag(.18f+i*.06f,.32f,.43f);});
        }
        for(float x:{-32.5f,-41.8f})at(x,1.06f,16.5f,[]{InteriorProps::bag(.74f,.32f,.16f);});
        MainTerminalDecor::checkInBackdrop(props_);
        at(kInformationX,.3f,kInformationZ,[&]{glRotatef(-90,0,1,0);MainTerminalDecor::desk(props_,"INFORMATION","PASSENGER ASSISTANCE",2.2f);});
        for(int i=0;i<2;++i)at(14.1f,.3f,30.0f+i*2.7f,[&]{glRotatef(-90,0,1,0);
            color(.58f,.65f,.64f);box(0,.7f,0,.65f,1.4f,.6f);at(0,1.25f,0,[]{InteriorProps::monitor();});
            label("SELF CHECK-IN","PRINT BOARDING PASS",0,1.95f,0,2.1f);
        });
        exchange();
        entrySecurity();
        label("ENTRY SECURITY","BAGGAGE / BODY CHECK",-18,3.2f,33.2f,8);
        MainTerminalDecor::groundSeating(props_);
        label("AFTER CHECK-IN","DEPARTURES / LEVEL 1",-34,3.15f,31.8f,7);
        // Gold: screening -> check-in. Blue: only the onward route after check-in.
        arrow(-18,.325f,33.3f,0,{.96f,.69f,.13f},.55f);arrow(-17.6f,.325f,32.2f,-90,{.96f,.69f,.13f});
        arrow(-14,.325f,32.5f,-90,{.96f,.69f,.13f});
        for(int i=0;i<kCheckInCount;++i)arrow(counterX(i),.325f,25.1f,0,{.96f,.69f,.13f});
        label("CHECK-IN 2-4 / BAG DROP","BEFORE DEPARTURES UPSTAIRS",-5,3.2f,31.3f,9,0);
        label("DEPARTURES / SECURITY","AFTER CHECK-IN / WEST STAIR",-5,3.2f,31.15f,9,180);
        for(float x:{-16.0f,-23.0f,-29.0f})arrow(x,.325f,28.4f,90,{.20f,.65f,.96f});
        arrow(-30,.325f,30.5f,180,{.20f,.65f,.96f});arrow(-32,.325f,31.5f,90,{.20f,.65f,.96f});
        label("BAGGAGE RECLAIM","AFTER PASSPORT",30.05f,3.2f,28,3.5f,90);
        for(int i=0;i<2;++i)at(reclaimCenters()[i],0,23,[&,i]{carousel(i+1);});
        reclaimLoading();
        label("NOTHING TO DECLARE","GREEN CHANNEL",20,3.2f,28.65f,4.4f,180);
        label("GOODS TO DECLARE","RED CHANNEL",27.2f,3.2f,28.65f,4.4f,180);
        for(auto p:std::array<glm::vec3,7>{{{32,28.5f,90},{30.5f,28,90},{28.8f,28,90},{23,25,180},{23,27.8f,90},{20,28.4f,180},{24,32,180}}})arrow(p.x,.325f,p.y,p.z,{.15f,.75f,.58f});
        arrow(27.2f,.325f,28.2f,180,{.85f,.25f,.18f});
        at(17.3f,.3f,32,[&]{glRotatef(90,0,1,0);MainTerminalDecor::desk(props_,"GROUND TRANSPORT","TAXI / BUS / CAR RENTAL",2.2f);});
        label("ARRIVALS EXIT","MEETING / GROUND TRANSPORT",24,3.2f,33.7f,7,180);
        at(30,.3f,31,[]{InteriorProps::trolley();});
        // Greenery stays in wall-side pockets, outside kiosk queues and circulation.
        at(14.35f,.3f,27.75f,[]{InteriorProps::plant();});
        at(-24.65f,.3f,29.65f,[]{InteriorProps::plant();});
        at(-38.6f,.3f,32.8f,[]{InteriorProps::plant();});
        at(-10.5f,.3f,33.45f,[]{InteriorProps::flowerPlanter();});
        at(-37,.3f,32,[]{InteriorProps::bin();});
    }
    static void screeningBeltDetails(float x,float base,float z){
        color(.08f,.15f,.18f);box(x,base+.94f,z,6.3f,.035f,1.18f);
        for(int side:{-1,1}){color(.57f,.65f,.65f);box(x,base+1.01f,z+side*.66f,6.4f,.10f,.055f);}
        for(float dx:{-2.1f,2.3f}){
            color(.69f,.75f,.72f);box(x+dx,base+.99f,z,.88f,.055f,.85f);
            for(int side:{-1,1}){box(x+dx+side*.43f,base+1.05f,z,.045f,.12f,.85f);box(x+dx,base+1.05f,z+side*.41f,.88f,.12f,.045f);}
        }
        at(x+2.3f,base+1.02f,z,[]{glScalef(.68f,.68f,.68f);InteriorProps::bag(.22f,.35f,.48f);});
    }
    void entrySecurity()const{
        at(kBodyGateX,.3f,32.2f,[]{glRotatef(90,0,1,0);
            color(.55f,.66f,.66f);box(-1.05f,1.15f,0,.12f,2.3f,.5f);box(1.05f,1.15f,0,.12f,2.3f,.5f);box(0,2.35f,0,2.2f,.14f,.5f);
        });
        screeningBeltDetails(-15,.3f,30.05f);
        at(-17.4f,.3f,31.1f,[]{InteriorProps::person(0);});
        label("LUGGAGE X-RAY","PLACE BAGS / TRAYS",-18.3f,3.1f,29.6f,4);
        label("COLLECT LUGGAGE","AFTER BODY SCREENING",-12.6f,2.85f,30.05f,3.2f,90);
        label("BODY SCREENING","EXIT TO CHECK-IN HALL",kBodyGateX,3.1f,32.2f,5,-90);
    }
    void bagGlass()const{
        glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);glDisable(GL_TEXTURE_2D);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_FALSE);
        glColor4f(.26f,.64f,.74f,.22f);glBegin(GL_QUADS);
        glVertex3f(-39.8f,.35f,17.7f);glVertex3f(-28.0f,.35f,17.7f);glVertex3f(-28.0f,3.55f,17.7f);glVertex3f(-39.8f,3.55f,17.7f);
        glEnd();glPopAttrib();
    }
    void departures()const{
        // Both detector and document reader face east, matching the west-to-east path.
        label("SECURITY SCREENING","BOARDING PASS REQUIRED",-27,7.2f,18,7,-90);
        at(-25.8f,4.3f,18,[]{glRotatef(-90,0,1,0);
            color(.60f,.68f,.67f);box(-.95f,1.15f,0,.12f,2.3f,.5f);box(.95f,1.15f,0,.12f,2.3f,.5f);box(0,2.35f,0,2,.15f,.5f);
        });
        screeningBeltDetails(-27,4.3f,21);
        label("LUGGAGE X-RAY","PLACE BAGS / TRAYS",-29.2f,6.85f,21,3.2f,-90);
        label("COLLECT LUGGAGE","AFTER BODY SCREENING",-24.6f,6.85f,21,3.2f,90);
        label("PASSPORT CONTROL","ALL PASSPORTS / CITIZENS",-20,7.2f,18,7,-90);
        at(-22,4.3f,25,[&]{MainTerminalDecor::desk(props_,"PASSPORT","DOCUMENT READER",2.5f);});
        at(-24,4.3f,15.3f,[]{InteriorProps::person(0);});
        label("DUTY FREE","WALK-IN SHOP / CHECKOUT",-4,7.2f,21.9f,10,180);
        MainTerminalDecor::shopProducts(props_);
        at(1,4.3f,24,[&]{glRotatef(180,0,1,0);MainTerminalDecor::desk(props_,"CHECKOUT","PAY HERE",2.4f);});
        for(int i=0;i<3;++i){float x=gateX(i);
            at(x-2.4f,4.3f,17.8f,[&,i]{MainTerminalDecor::desk(props_,"GATE A0"+std::to_string(i+1),"FINAL DOCUMENT CHECK",2.2f);});
            for(int side:{-1,1}){color(.24f,.45f,.47f);box(x+side*1.25f,5.15f,16,.14f,1.7f,.6f);color(.20f,.80f,.43f);box(x+side*1.25f,6.05f,16,.16f,.10f,.15f);}
            label("A0"+std::to_string(i+1),"BOARDING / SCAN PASS",x,7.2f,16.15f,5);

            arrow(x,4.325f,18.8f,0,{.20f,.65f,.96f});
        }
        for(float x:{-33.0f,-30.0f,-24.0f,-17.0f,-9.0f,0.0f,9.0f,18.0f})arrow(x,4.325f,18, -90,{.20f,.65f,.96f});
        for(float z:{20.0f,23.0f,27.0f,30.0f})arrow(16,4.325f,z,180,{.96f,.69f,.13f});
        waitingLounge();
        label("FOOD COURT - LEVEL 2","EAST STAIR / TABLES / CAFE",20,7.2f,32.5f,9);
        at(27.75f,4.3f,30,[&]{MainTerminalDecor::desk(props_,"PASSPORT","ARRIVALS",1.5f);});
        label("ARRIVAL PASSPORT","CHECK DOCUMENTS FIRST",27.75f,7.0f,30,3.0f);
        label("TO ARRIVALS STAIRS","AFTER PASSPORT CHECK",29.2f,7.0f,29,3.0f);
        label("BAGGAGE DOWN","STAIRS TO RECLAIM",32,7.0f,17.0f,4,-90);
        for(auto p:std::array<glm::vec3,4>{{{25,31.5f,-90},{29.2f,27,0},{28.4f,22,0},{28.4f,17,-90}}})arrow(p.x,4.325f,p.y,p.z,{.15f,.75f,.58f});
    }
    void waitingLounge()const{
        for(float x:{8.0f,11.5f})for(float z:{25.0f,30.0f}){
            MainTerminalDecor::rug(x,4.314f,z,1.4f,3.6f);
            at(x,4.3f,z,[]{glRotatef(-90,0,1,0);MainTerminalDecor::bench();});
        }
        at(4.18f,4.3f,27.5f,[&]{glRotatef(90,0,1,0);color(.03f,.08f,.10f);box(0,2.3f,0,4.6f,2.3f,.14f);
            color(.12f,.36f,.48f);face({{-2.1f,1.3f,.08f},{2.1f,1.3f,.08f},{2.1f,3.3f,.08f},{-2.1f,3.3f,.08f}});
            at(0,2.6f,.09f,[&]{props_.text("AP AIRPORT TV",3.8f,.35f);});
            color(.68f,.83f,.83f);face({{-1.8f,1.55f,.09f},{1.5f,1.55f,.09f},{.6f,2.3f,.09f},{-1.1f,2.0f,.09f}});
        });
        at(4.18f,4.3f,31.7f,[&]{glRotatef(90,0,1,0);color(.025f,.09f,.15f);box(0,2.45f,0,2.8f,1.15f,.12f);
            int i=0;for(const char* row:{"AP101 A01 ON TIME","AP203 A02 BOARDING","AP305 A03 ON TIME"})at(0,2.75f-.32f*i++,.07f,[&]{props_.text(row,2.55f,.25f);});
        });
        at(14,4.3f,23.7f,[&]{glRotatef(-90,0,1,0);color(.44f,.36f,.24f);box(0,.9f,0,3,.14f,.60f);
            color(.18f,.29f,.33f);box(0,.43f,-.15f,2.8f,.86f,.1f);for(float x:{-1.0f,0.0f,1.0f})box(x,1.05f,-.19f,.24f,.20f,.06f);
            label("CHARGING / WI-FI","DEPARTURES  A01 A02 A03",0,2.5f,-.22f,4.5f);
        });
        at(13.7f,4.3f,32.5f,[&]{glRotatef(180,0,1,0);color(.69f,.76f,.75f);box(0,.6f,0,.72f,1.2f,.65f);color(.15f,.38f,.47f);box(0,1.0f,.34f,.43f,.34f,.025f);label("WATER","REFILL",0,1.7f,0,1.6f);});
        label("WAITING LOUNGE","TV / WATER / CHARGING",9,7.2f,32.8f,7,180);
        at(6,4.3f,33.45f,[]{InteriorProps::flowerPlanter();});
    }
    void exchange()const{
        color(.69f,.75f,.73f);box(-24.5f,1.9f,21.1f,.2f,3.2f,4.4f);
        box(-15.5f,1.9f,19.6f,.2f,3.2f,1.4f);box(-15.5f,1.9f,22.55f,.2f,3.2f,1.7f);box(-15.5f,3.15f,21,.2f,.7f,1.4f);
        box(-20.15f,1.9f,23.3f,1.1f,3.2f,.2f);box(-24.1f,1.9f,23.3f,.8f,3.2f,.2f);box(-16.05f,1.9f,23.3f,1.1f,3.2f,.2f);
        box(-20,3.2f,23.3f,9,.6f,.2f);box(-20,.75f,23.3f,9,.9f,.2f);
        color(.16f,.32f,.36f);box(-20,3.55f,21.1f,9.2f,.12f,4.6f);
        for(float x:{-22.2f,-18.1f})at(x,.3f,23.4f,[&]{
            color(.42f,.32f,.23f);box(0,.94f,0,3.0f,.1f,.7f);at(-.7f,1.0f,-.5f,[]{InteriorProps::monitor();});
            color(.15f,.28f,.32f);box(.8f,1.0f,.10f,.45f,.05f,.3f);
            for(int side:{-1,1})box(side*1.5f,2.05f,-.1f,.06f,1.9f,.06f);
            at(0,.35f,.36f,[&]{props_.board("BUY / SELL","USD EUR IRR",2.7f,.55f);});
        });
        at(-15.5f,.3f,20.3f,[]{glRotatef(-90,0,1,0);color(.25f,.41f,.43f);box(.6f,1.2f,0,1.2f,2.4f,.07f);});
        at(-20,3.28f,23.5f,[&]{props_.board("CURRENCY EXCHANGE","",8,.55f);});
        label("STAFF ONLY","EXCHANGE",-15.3f,2.9f,21,2.5f,90);
    }
    static void exchangeGlass(){GlassScope glass;glColor4f(.32f,.65f,.73f,.16f);glBegin(GL_QUADS);
        for(float x:{-22.2f,-18.1f}){glVertex3f(x-1.45f,1.65f,23.32f);glVertex3f(x+1.45f,1.65f,23.32f);glVertex3f(x+1.45f,2.75f,23.32f);glVertex3f(x-1.45f,2.75f,23.32f);}glEnd();}
    void foodCourt()const{
        MainTerminalDecor::foodCourt(props_,diningPositions());
        for(float x:{-27.f,-14.f,0.f,12.f})arrow(x,8.325f,22,-90,{.20f,.65f,.96f});
    }
    static void shopGlass(){GlassScope glass;glColor4f(.37f,.65f,.68f,.13f);
        for(auto a:std::array<glm::vec2,2>{{{-16,-6},{-2,4}}})face({{a.x,5.2f,22.01f},{a.y,5.2f,22.01f},{a.y,7.1f,22.01f},{a.x,7.1f,22.01f}});
    }
    static void cipStairGlass(int cut){float top=.3f+4*(visibleLevel(cut,1)+1);
        for(float x:{41.25f,43.95f,46.65f}){
            color(.25f,.39f,.39f);box(x,(top+.3f)/2,21.15f,.08f,top-.3f,.08f);box(x,(top+.3f)/2,26.05f,.08f,top-.3f,.08f);
        }
        GlassScope glass;glColor4f(.32f,.58f,.60f,.10f);
        for(float x:{41.25f,43.95f,46.65f})face({{x,.3f,21.15f},{x,.3f,26.05f},{x,top,26.05f},{x,top,21.15f}});
    }
    void cipBusiness()const{CipDecor::business(props_);}
    void carousel(int n)const{
        // An 8 x 4.8 m racetrack: continuous belt around a recessed central island.
        color(.46f,.55f,.54f);box(0,.70f,0,2.9f,.28f,3.2f);
        for(int side:{-1,1}){
            for(int i=0;i<6;++i){color(i%2?.20f:.25f,.32f,.35f);box(side*1.925f,.91f,-1.6f+(i+.5f)*3.2f/6,.95f,.08f,3.2f/6);}
            color(.48f,.57f,.57f);box(side*2.37f,.64f,0,.06f,.62f,3.2f);
        }
        for(int end:{-1,1})for(int i=0;i<8;++i){
            float a=i*kPi/8,b=(i+1)*kPi/8;
            auto point=[&](float r,float t,float y){return glm::vec3{r*std::cos(t),y,end*(1.6f+r*std::sin(t))};};
            auto oa=point(2.4f,a,.95f),ob=point(2.4f,b,.95f),ia=point(1.45f,a,.95f),ib=point(1.45f,b,.95f);
            color(i%2?.20f:.25f,.32f,.35f);glNormal3f(0,1,0);glBegin(GL_QUADS);
            for(auto q:(end>0?std::array<glm::vec3,4>{ob,oa,ia,ib}:std::array<glm::vec3,4>{oa,ob,ib,ia}))glVertex3f(q.x,q.y,q.z);
            glEnd();color(.48f,.57f,.57f);glNormal3f(std::cos((a+b)/2),0,end*std::sin((a+b)/2));glBegin(GL_QUADS);
            glVertex3f(oa.x,.33f,oa.z);glVertex3f(ob.x,.33f,ob.z);glVertex3f(ob.x,.95f,ob.z);glVertex3f(oa.x,.95f,oa.z);glEnd();
        }
        for(int i=0;i<3;++i)at(i==2?-1.85f:1.85f,.97f,-1.0f+i*1.05f,[i]{InteriorProps::bag(.22f+i*.20f,.31f,.43f);});
        label("RECLAIM 0"+std::to_string(n),n==1?"AP101 / BAGGAGE":"AP203 / BAGGAGE",0,3.0f,0,4.1f);
    }
    void reclaimLoading()const{
        for(auto b:reclaimFeeds()){
            color(.08f,.15f,.18f);box(b.x,.965f,b.y,b.z-.10f,.025f,b.w-.10f);
            for(int side:{-1,1}){color(.54f,.61f,.60f);box(b.x+side*.63f,.98f,b.y,.055f,.12f,b.w);}
            at(b.x,.99f,10.5f,[]{glScalef(.68f,.68f,.68f);InteriorProps::bag(.65f,.32f,.20f);});
            color(.46f,.53f,.53f);box(b.x,.5f,10.2f,2.4f,.2f,1.8f);
        }
        label("BAGGAGE LOADING","STAFF ONLY / TO RECLAIM",23,3.0f,11,7,180);
    }
    static void glassPane(float length){
        glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_FALSE);
        glColor4f(.32f,.61f,.70f,.15f);glBegin(GL_QUADS);glVertex3f(-length/2,.8f,0);glVertex3f(length/2,.8f,0);glVertex3f(length/2,2.18f,0);glVertex3f(-length/2,2.18f,0);glEnd();glPopAttrib();
    }
    static void bridgeWall(float length){
        color(.73f,.80f,.79f);for(int i=0;i<=static_cast<int>(length/2);++i)box(-length/2+i*2,1.3f,0,.08f,1.8f,.08f);
        glassPane(length);
    }
    static void bridge(float length,float width,float floorTop,bool includeFloor=true,float openTail=0,int openSide=1){
        if(includeFloor){color(.52f,.64f,.65f);box(0,floorTop-.12f,0,width,.24f,length);}
        color(.12f,.31f,.36f);box(0,2.25f,0,width+(includeFloor?.2f:0),.16f,length);
        for(int side:{-1,1}){
            float opening=side==openSide?openTail:0,wallLength=length-opening;
            color(.35f,.56f,.60f);box(side*width/2,.40f,opening/2,.08f,.8f,wallLength);
            for(float z=-length/2+opening;z<=length/2+.01f;z+=2){color(.73f,.80f,.79f);box(side*width/2,1.3f,z,.08f,1.8f,.08f);}
            at(side*width/2,0,opening/2,[wallLength]{glRotatef(90,0,1,0);glassPane(wallLength);});
        }
    }
    void exteriorSigns()const{
        label("AP INTERNATIONAL AIRPORT","CHECK-IN / DEPARTURES",-18,3.4f,36.1f,12);
        label("BAGGAGE OUT","STAFF ONLY / AIRSIDE",-40.2f,2.5f,16.5f,5,-90);
        at(37.5f,4.3f,29.5f,[]{glRotatef(90,0,1,0);bridge(5.4f,3.2f,0,false);});
        label("CIP CONNECTION","PASS CHECK",34.8f,7.2f,29.5f,6,-90);
        // Gates link the rear facade to the elevated spine without a ground detour.
        for(float x:gateCenters())at(x,4.3f,12.6f,[]{bridge(3.2f,2.8f,0,false);});
    }
};
} // namespace team17
