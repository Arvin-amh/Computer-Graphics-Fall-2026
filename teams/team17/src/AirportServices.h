#pragma once
#include "AirportGeometry.h"
#include <string>
namespace team17 {
// Small authored bitmap alphabet, drawn as quads in the local XY sign plane.
inline const char* glyph(char c) {
    switch(c) {
    case 'A':return "01110100011000111111100011000110001";
    case 'B':return "11110100011000111110100011000111110";
    case 'C':return "01111100001000010000100001000001111";
    case 'E':return "11111100001000011110100001000011111";
    case 'F':return "11111100001000011110100001000010000";
    case 'G':return "01111100001000010111100011000101111";
    case 'H':return "10001100011000111111100011000110001";
    case 'I':return "11111001000010000100001000010011111";
    case 'L':return "10000100001000010000100001000011111";
    case 'N':return "10001110011010110011100011000110001";
    case 'O':return "01110100011000110001100011000101110";
    case 'P':return "11110100011000111110100001000010000";
    case 'R':return "11110100011000111110101001001010001";
    case 'S':return "01111100001000001110000010000111110";
    case 'T':return "11111001000010000100001000010000100";
    case 'U':return "10001100011000110001100011000101110";
    case 'V':return "10001100011000110001100010101000100";
    case 'Y':return "10001100010101000100001000010000100";
    case 'D':return "11110100011000110001100011000111110";
    case 'J':return "00111000100001000010000101001001100";
    case 'K':return "10001100101010011000101001001010001";
    case 'M':return "10001110111010110101100011000110001";
    case 'Q':return "01110100011000110001101011001001101";
    case 'W':return "10001100011000110101101011101110001";
    case 'X':return "10001100010101000100010101000110001";
    case 'Z':return "11111000010001000100010001000011111";
    case '0':return "01110100011001110101110011000101110";
    case '4':return "00010001100101010010111110001000010";
    case '5':return "11111100001000011110000010000111110";
    case '6':return "01110100001000011110100011000101110";
    case '7':return "11111000010001000100010000100001000";
    case '8':return "01110100011000101110100011000101110";
    case '9':return "01110100011000101111000010000101110";
    case '-':return "00000000000000011111000000000000000";
    case ':':return "00000001000010000000001000010000000";
    case '/':return "00001000100001000100010000100010000";
    case '1':return "00100011000010000100001000010001110";
    case '2':return "01110100010000100010001000100011111";
    case '3':return "11110000010000101110000010000111110";
    default:return "00000000000000000000000000000000000";
    }
}
inline void lettering(const std::string& text,float pixel) {
    MatrixScope m;glTranslatef(-static_cast<float>(text.size())*3.0f*pixel,0,0);
    glNormal3f(0,0,1);glBegin(GL_QUADS);
    for(size_t k=0;k<text.size();++k) {
        const char* g=glyph(text[k]);
        for(int row=0;row<7;++row) for(int col=0;col<5;++col) if(g[row*5+col]=='1') {
            float x=(k*6+col)*pixel,y=(6-row)*pixel;
            glVertex3f(x,y,0);glVertex3f(x+pixel*.84f,y,0);
            glVertex3f(x+pixel*.84f,y+pixel*.84f,0);glVertex3f(x,y+pixel*.84f,0);
        }
    }
    glEnd();
}
inline void sign(const std::string& text,float x,float y,float z,float pixel=.16f) {
    const float textHeight=7*pixel;
    color(.06f,.18f,.23f);box(x,y+textHeight*.5f,z,text.size()*pixel*6+.7f,textHeight+.35f,.16f);
    MatrixScope m;glTranslatef(x,y,z+.09f);color(.97f,.79f,.36f);lettering(text,pixel);
}
inline void wheels(float halfWidth,float front,float back) {
    for(int side:{-1,1}) for(float axle:{front,back}) {
        MatrixScope m;glTranslatef(side*halfWidth,.39f,axle);glRotatef(-side*90.0f,0,0,1);
        color(.08f,.12f,.14f);shapes::cylinder(.38f,.23f,8);
    }
}
inline void serviceTruck(int type=0) {
    // type 0 baggage tractor, 1 cargo truck, 2 fuel tanker, 3 airside bus.
    const float length=type==0?3.3f:5.6f;
    color(.87f,.68f,.20f);box(0,.65f,0,1.85f,.45f,length);
    color(.87f,.90f,.83f);box(0,1.45f,length*.32f,1.8f,1.35f,1.5f);
    color(.06f,.25f,.31f);box(0,1.69f,length*.32f+.76f,1.55f,.65f,.04f);
    box(-.92f,1.7f,length*.32f,.03f,.7f,1.05f);box(.92f,1.7f,length*.32f,.03f,.7f,1.05f);
    color(.94f,.83f,.46f);for(int s:{-1,1}) box(s*.65f,.9f,length/2+.02f,.28f,.17f,.06f);
    wheels(1.02f,length*.3f,-length*.3f);
    if(type==1) {
        color(.68f,.76f,.76f);box(0,1.65f,-.8f,1.9f,1.6f,3.2f);
        color(.17f,.33f,.38f);for(int i=0;i<5;++i) box(-.97f,1.6f,-2+i*.6f,.04f,1.45f,.06f);
    } else if(type==2) {
        MatrixScope m;glTranslatef(0,1.65f,-.8f);glRotatef(90,1,0,0);
        color(.79f,.83f,.79f);shapes::cylinder(.88f,3.1f,12);
    } else if(type==3) {
        color(.85f,.88f,.79f);box(0,1.6f,-.6f,1.9f,1.65f,4.2f);
        color(.07f,.29f,.35f);for(int side:{-1,1}) for(int i=0;i<5;++i) box(side*.96f,1.95f,-2.1f+i*.72f,.04f,.7f,.55f);
    }
}
inline void baggageCart() {
    color(.26f,.39f,.41f);box(0,.62f,0,1.55f,.22f,2.4f);wheels(.85f,.75f,-.75f);
    color(.81f,.63f,.32f);for(int i=0;i<3;++i) box(0,.99f,-.7f+i*.7f,1.1f,.5f,.56f);
    color(.35f,.43f,.42f);box(0,.6f,1.65f,.12f,.12f,.9f);
}
inline void passengerStairs() {
    color(.91f,.87f,.72f);box(0,.52f,0,1.8f,.22f,4.3f);
    for(int i=0;i<8;++i) {color(.81f,.83f,.75f);box(0,.68f+i*.19f,-1.65f+i*.4f,1.65f,.18f,.43f);}
    color(.19f,.35f,.38f);
    for(int side:{-1,1}) {MatrixScope m;glTranslatef(side*.88f,1.9f,0);glRotatef(-25,1,0,0);box(0,0,0,.09f,.09f,3.7f);}
    wheels(1.01f,1.2f,-1.2f);
}
inline void coveredCorridor(float length,float width=2.4f) {
    color(.58f,.66f,.63f);box(0,1.65f,0,width,.22f,length);
    color(.11f,.32f,.39f);box(0,3.65f,0,width+.2f,.20f,length+.2f);
    color(.28f,.50f,.54f);for(int s:{-1,1}) box(s*width/2,2.7f,0,.08f,1.8f,length);
    for(int i=0;i<=static_cast<int>(length/2);++i) for(int s:{-1,1}) {
        color(.83f,.85f,.78f);box(s*width/2,2.7f,-length/2+i*2,.10f,2.05f,.12f);
    }
    for(float z:{-length*.3f,length*.3f}) {color(.50f,.58f,.57f);box(0,.78f,z,.35f,1.55f,.35f);}
}
inline void cipLounge(bool showRoof=true) {
    color(.34f,.37f,.33f);box(0,.15f,0,22.6f,.3f,14.4f);
    color(.89f,.86f,.74f);
    box(-11.35f,2.5f,0,.3f,5,15);box(11.35f,2.5f,0,.3f,5,15);box(0,2.5f,-7.35f,23,5,.3f);
    facadeWithDoor(23,5,7.28f);
    for(int i=0;i<6;++i) {if(i==2 || i==3)continue;MatrixScope m;glTranslatef(-9.2f+i*3.7f,2.2f,7.5f);windowModule();}
    if(showRoof){color(.12f,.30f,.34f);box(0,5.1f,0,25,.35f,17);
    color(.88f,.65f,.26f);box(0,5.4f,0,25,.15f,17);}
    color(.17f,.36f,.39f);box(0,3.25f,9.4f,10,.2f,4);
    for(int s:{-1,1}) box(s*4.6f,1.6f,10.2f,.16f,3.2f,.16f);
    sign("CIP",0,5.7f,8.6f,.23f);
    for(int i=0;i<3;++i) {if(i==1)continue;MatrixScope m;glTranslatef(-7+i*7,0,5);bench();}
}
inline void airportHotel() {
    color(.89f,.86f,.76f);box(0,.15f,0,25.6f,.3f,16.2f);
    box(-12.85f,7.1f,0,.3f,14.2f,17);box(12.85f,7.1f,0,.3f,14.2f,17);
    facadeWithDoor(26,14.1f,8.3f);
    box(0,7.05f,-8.3f,26,14.1f,.3f);
    for(int floor=0;floor<4;++floor) {
        MatrixScope level;glTranslatef(0,2+3.3f*floor,0);
        for(int side:{-1,1}) for(int i=0;i<6;++i) {
            if(floor==0 && side==1 && (i==2 || i==3))continue;
            MatrixScope window;glTranslatef(-10+i*4,0,side*8.55f);if(side<0)glRotatef(180,0,1,0);windowModule();
        }
        color(.82f,.80f,.69f);box(0,1.3f,0,26.4f,.22f,17.4f);
    }
    color(.11f,.29f,.34f);box(0,14.3f,0,27.5f,.4f,18.5f);
    color(.85f,.63f,.26f);for(int i=0;i<5;++i)box(-10+i*5,14.8f,0,.18f,.6f,18.5f);
    color(.14f,.34f,.39f);box(0,3.0f,10.4f,11,.25f,4.5f);
    for(int side:{-1,1})box(side*5,1.45f,11.8f,.18f,2.9f,.18f);
    sign("HOTEL",0,15.1f,9.3f,.24f);
}
} // namespace team17
