#pragma once
#include "AirportServices.h"
#include <algorithm>
#include <cctype>
#include <vector>
#include <map>
#include <array>
#include "AirportLabels.h"
namespace team17 {
class InteriorProps {
public:
    void initFont(Context& ctx) {
        // Bake complete sign lines into one atlas. One quad per line preserves
        // the original 5x7 lettering without spending geometry on every glyph.
        constexpr int w=1024,h=1024;
        std::vector<unsigned char> pixels(w*h*4,0);
        for(int c=32;c<128;++c) {
            const char* g=glyph(static_cast<char>(std::toupper(c)));
            int baseX=((c-32)%16)*6,baseY=((c-32)/16)*8;
            for(int row=0;row<7;++row)for(int col=0;col<5;++col)if(g[row*5+col]=='1') {
                int index=((baseY+1+6-row)*w+baseX+col)*4;
                for(int k=0;k<4;++k)pixels[index+k]=255;
            }
        }
        int px=1,py=50;
        for(const auto& line:airportLabels()){
            if(line.empty()||line.size()>150)continue;
            int width=int(line.size())*6;
            if(px+width+1>w){px=1;py+=10;}if(py+8>=h)break;
            lines_[line]={px,py,width,8};
            for(size_t k=0;k<line.size();++k){const char* g=glyph(static_cast<char>(std::toupper(static_cast<unsigned char>(line[k]))));
                for(int row=0;row<7;++row)for(int col=0;col<5;++col)if(g[row*5+col]=='1'){
                    int index=((py+1+6-row)*w+px+int(k)*6+col)*4;for(int c=0;c<4;++c)pixels[index+c]=255;
                }
            }px+=width+2;
        }
        TextureOptions options;options.nearest=true;options.mipmaps=false;options.repeat=false;
        font_=ctx.createTexture(w,h,pixels.data(),options);
    }
    void text(const std::string& str,float width,float maxHeight=.40f) const {
        if(str.empty())return;
        const float cell=std::min(width/static_cast<float>(str.size()),maxHeight*6/8),height=cell*8/6;
        const float actualWidth=cell*str.size();
        glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,font_);
        glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.5f);
        glColor3f(.94f,.96f,.88f);glNormal3f(0,0,1);glBegin(GL_QUADS);
        auto line=lines_.find(str);
        if(line!=lines_.end()){
            const auto& r=line->second;float u=r[0]/1024.f,v=r[1]/1024.f,u1=(r[0]+r[2])/1024.f,v1=(r[1]+r[3])/1024.f;
            glTexCoord2f(u,v);glVertex3f(-actualWidth/2,0,0);glTexCoord2f(u1,v);glVertex3f(actualWidth/2,0,0);
            glTexCoord2f(u1,v1);glVertex3f(actualWidth/2,height,0);glTexCoord2f(u,v1);glVertex3f(-actualWidth/2,height,0);
        }else for(size_t k=0;k<str.size();++k) {
            unsigned char c=static_cast<unsigned char>(std::toupper(static_cast<unsigned char>(str[k])));
            if(c<32 || c>127)c=' ';
            int code=c-32;float u=(code%16)*6.0f/1024,v=(code/16)*8.0f/1024;
            float x=-actualWidth*.5f+k*cell;
            glTexCoord2f(u,v);glVertex3f(x,0,0);
            glTexCoord2f(u+6.0f/1024,v);glVertex3f(x+cell,0,0);
            glTexCoord2f(u+6.0f/1024,v+8.0f/1024);glVertex3f(x+cell,height,0);
            glTexCoord2f(u,v+8.0f/1024);glVertex3f(x,height,0);
        }
        glEnd();glPopAttrib();
    }
    void board(const std::string& title,const std::string& detail,float width=4,float height=1.3f) const {
        const float titleWidth=std::min(width*.88f,title.size()*height*.34f*.75f);
        const float detailWidth=std::min(width*.88f,detail.size()*height*.24f*.75f);
        const float boardWidth=std::min(width,std::max(titleWidth,detailWidth)+.5f);
        color(.025f,.09f,.15f);box(0,height*.5f,0,boardWidth,height,.12f);
        {MatrixScope m;glTranslatef(0,height*.60f,.07f);text(title,width*.88f,height*.34f);}
        if(!detail.empty()){MatrixScope m;glTranslatef(0,height*.15f,.071f);text(detail,width*.88f,height*.24f);}
    }
    void signAt(const std::string& title,const std::string& detail,float x,float y,float z,float w=8,float yaw=0) const {
        MatrixScope m;glTranslatef(x,y,z);glRotatef(yaw,0,1,0);board(title,detail,w,.75f);
    }
    static void bag(float r=.8f,float g=.36f,float b=.17f) {
        color(r,g,b);box(0,.42f,0,.46f,.66f,.32f);
        color(.13f,.19f,.21f);box(-.16f,.06f,0,.1f,.12f,.22f);box(.16f,.06f,0,.1f,.12f,.22f);
        glBegin(GL_LINE_STRIP);glVertex3f(-.13f,.75f,0);glVertex3f(-.13f,1.1f,0);glVertex3f(.13f,1.1f,0);glVertex3f(.13f,.75f,0);glEnd();
    }
    static void person(int style=0,bool suitcase=false) {
        const float tint=(style%4)*.09f;
        color(.12f+tint,.22f+tint,.35f+tint);box(0,1.03f,0,.44f,.66f,.25f);
        color(.17f,.19f,.22f);box(-.13f,.36f,0,.15f,.72f,.18f);box(.13f,.36f,0,.15f,.72f,.18f);
        color(.70f,.49f,.34f);{MatrixScope m;glTranslatef(0,1.55f,0);shapes::sphere(.17f,6,4);}
        color(.12f+tint,.22f+tint,.35f+tint);
        for(int side:{-1,1}){MatrixScope m;glTranslatef(side*.27f,1.21f,0);glRotatef(side*12.0f,0,0,1);box(0,-.24f,0,.12f,.48f,.16f);}
        if(style%2){color(.10f,.16f,.19f);box(.33f,1.08f,.16f,.13f,.21f,.025f);}
        if(suitcase){MatrixScope m;glTranslatef(.57f,0,-.10f);bag(.15f+tint,.31f,.43f);}
    }
    static void chair(bool plush=false) {
        color(plush?.57f:.13f,plush?.48f:.26f,plush?.36f:.34f);
        box(0,.46f,0,.64f,.18f,.62f);box(0,.91f,-.27f,.64f,.82f,.14f);
        color(.56f,.60f,.59f);box(0,.21f,0,.12f,.42f,.48f);
        for(int s:{-1,1})box(s*.35f,.68f,0,.06f,.08f,.6f);
    }
    static void table() {
        color(.60f,.40f,.23f);box(0,.76f,0,1.3f,.10f,1.1f);
        color(.49f,.55f,.54f);box(0,.36f,0,.12f,.72f,.12f);
    }
    static void trolley() {
        color(.56f,.63f,.64f);box(0,.23f,0,.6f,.10f,.86f);box(0,.66f,-.38f,.66f,.08f,.08f);
        for(int s:{-1,1})box(s*.27f,.43f,-.38f,.06f,.5f,.06f);
        {MatrixScope m;glTranslatef(0,.28f,0);bag(.36f,.19f,.18f);}
    }
    static void monitor() {
        color(.09f,.16f,.19f);box(0,.25f,0,.08f,.5f,.12f);box(0,.55f,0,.66f,.42f,.08f);
        color(.18f,.50f,.60f);face({{-.285f,.39f,.052f},{.285f,.39f,.052f},{.285f,.71f,.052f},{-.285f,.71f,.052f}});
    }
    void desk(const std::string& title,const std::string& detail,float width=3) const {
        color(.78f,.76f,.67f);box(0,.56f,0,width,1.12f,1.1f);
        color(.33f,.24f,.17f);box(0,1.16f,0,width+.14f,.10f,1.24f);
        {MatrixScope m;glTranslatef(-width*.25f,1.22f,0);monitor();}
        color(.13f,.24f,.29f);box(width*.26f,1.23f,.2f,.5f,.06f,.38f);
        signAt(title,detail,0,1.8f,-.25f,width);
    }
    static void queue(float length=4,float width=2) {
        for(int side:{-1,1})for(int end:{-1,1}) {
            MatrixScope m;glTranslatef(side*width/2,0,end*length/2);
            color(.53f,.59f,.60f);closedCylinder(.06f,1,6);color(.23f,.31f,.35f);shapes::disk(.17f,6);
        }
        color(.13f,.30f,.43f);for(int s:{-1,1})box(s*width/2,.92f,0,.035f,.09f,length);
    }
    static void bin(int type=0) {
        color(type==0?.17f:.48f,type==0?.40f:.37f,.37f);box(0,.46f,0,.48f,.92f,.46f);
        color(.14f,.20f,.22f);box(0,.95f,0,.5f,.08f,.48f);
    }
    static void flowerPlanter() {
        color(.61f,.55f,.43f);box(0,.20f,0,1.4f,.40f,.55f);
        color(.24f,.19f,.13f);box(0,.41f,0,1.22f,.035f,.42f);
        for(int i=0;i<3;++i){float x=(i-1)*.42f,h=.74f+(i%2)*.10f;
            color(.23f,.43f,.30f);box(x,(h+.42f)/2,0,.035f,h-.42f,.035f);
            face({{x,.55f,0},{x-.19f,.63f,.10f},{x-.06f,.68f,0}});
            color(i==1?.92f:.82f,i==1?.72f:.35f,.36f);
            for(int k=0;k<4;++k){float a=k*kPi/2,b=(k+1)*kPi/2;
                face({{x,h,0},{x+.14f*std::cos(a),h+.06f,.14f*std::sin(a)},{x+.14f*std::cos(b),h+.06f,.14f*std::sin(b)}});}
            color(.96f,.81f,.36f);face({{x-.045f,h+.065f,-.045f},{x+.045f,h+.065f,-.045f},{x+.045f,h+.065f,.045f},{x-.045f,h+.065f,.045f}});
        }
    }
    static void plant() {
        color(.55f,.49f,.38f);closedCylinder(.30f,.45f,8);
        color(.23f,.43f,.31f);box(0,.9f,0,.10f,1,.10f);
        for(int s:{-1,1}){MatrixScope m;glTranslatef(0,.9f,0);glRotatef(s*35.0f,0,0,1);box(0,.4f,0,.16f,.9f,.42f);}
    }
private: GLuint font_=0;std::map<std::string,std::array<int,4>> lines_;
};
} // namespace team17
