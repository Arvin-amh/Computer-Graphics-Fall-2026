#include "Layout.h"
#include <cmath>
namespace team15 {
void customWindow(float w,float h) {
    box(0,0,0,w,h,.15f,navy);
    box(0,0,.10f,w-.22f,h-.22f,.10f,glass);
    box(0,0,.18f,.12f,h,.12f,ivory);
    box(0,0,.18f,w,.10f,.12f,ivory);
}
void customLamp() {
    cylinder(0,0,0,.35f,.22f,steel);
    cylinder(0,.22f,0,.12f,3.5f,navy,8);
    box(.45f,3.6f,0,1.1f,.16f,.22f,navy);
    box(.85f,3.48f,0,.52f,.15f,.35f,white);
}
namespace {
void terminalDoor() {
    constexpr float hingeX=-.95f;
    constexpr float angle=32;
    // Swap the first two operations to reproduce the report experiment.
    constexpr bool swapDoorTransforms=false;
    glPushMatrix();
    if (swapDoorTransforms) {
        glRotatef(angle,0,1,0); // R
        glTranslatef(hingeX,0,0); // T(p)
    } else {
        glTranslatef(hingeX,0,0); // T(p)
        glRotatef(angle,0,1,0); // R
    }
    glTranslatef(-hingeX,0,0); // T(-p)
    box(0,0,0,1.9f,2.45f,.13f,navy);
    box(0,.14f,.073f,1.63f,2.03f,.04f,glass);
    box(.68f,-.20f,.126f,.08f,.35f,.1f,steel);
    glPopMatrix();
}

void facadeClock() {
    // A four-metre clock mounted on the central entrance bay.
    box(0,0,-.13f,4.45f,4.27f,.28f,navy);
    for (const float x : {-2.17f,2.17f}) box(x,0,.04f,.085f,4.16f,.10f,steel);
    place(0,0,.05f); glRotatef(90,1,0,0); color(steel);
    citylab::shapes::cylinder(2.07f,.25f,40); endPlace();
    place(0,0,.297f); glRotatef(90,1,0,0); color(white);
    citylab::shapes::cylinder(1.92f,.045f,40); endPlace();
    // Seat the hour marks just inside the front of the clock face.
    for (int i=0;i<12;++i) {
        place(0,0,.372f); glRotatef(i*30.f,0,0,1);
        box(0,1.67f,0,i%3 ? .064f : .11f,.24f,.065f,navy);
        endPlace();
    }
    for (const float angle : {-58.f,38.f}) {
        place(0,0,.415f); glRotatef(angle,0,0,1);
        const float length=angle<0 ? 1.51f : 1.10f;
        box(0,length/2,0,.105f,length,.075f,navy);
        endPlace();
    }
    place(0,0,.339f); glRotatef(90,1,0,0); color(steel);
    citylab::shapes::cylinder(.16f,.13f,16); endPlace();
}

void terminal() {
    box(0,.15f,0,52,.3f,28,ivory);
    // Ground floor has a real central opening facing the plaza.
    box(-15,2,13.7f,22,3.7f,.6f,ivory);
    box(15,2,13.7f,22,3.7f,.6f,ivory);
    box(0,3.65f,13.7f,8,1,.6f,navy);
    box(-25.7f,2,0,.6f,3.7f,27,ivory);
    box(25.7f,2,0,.6f,3.7f,27,ivory);
    box(-15,2,-13.7f,22,3.7f,.6f,ivory);
    box(15,2,-13.7f,22,3.7f,.6f,ivory);
    box(0,3.65f,-13.7f,8,1,.6f,navy);
    box(0,.16f,-14.55f,8,.28f,1.3f,paving);
    plane(0,.31f,0,7.5f,27.7f,paving);
    for(int floor=0;floor<2;++floor) {
        place(0,2.0f+floor*4.0f,0);
        if(floor==1) box(0,0,0,52,3.7f,28,ivory);
        for(int i=0;i<10;++i) {
            float x=-22.5f+5*i;
            const bool central=std::abs(x)<5;
            if (!central) {
                place(x,0,14.06f); customWindow(4.45f,3.05f); endPlace();
            }
            if (floor==1 || !central) {
                place(x,0,-14.06f,180); customWindow(3.8f,2.5f); endPlace();
            }
        }
        for(int side: {-1,1}) for(int j=0;j<4;++j) {
            place(side*26.05f,0,-9+6*j,side*90.0f); customWindow(3.8f,2.5f); endPlace();
        }
        endPlace();
    }
    box(0,4,0,52.5f,.45f,28.5f,navy);
    box(0,8.2f,0,53,.65f,29,navy);
    box(0,8.65f,0,50,.25f,26,steel);
    for (const float x : {-19.f,19.f}) {
        box(x,8.94f,0,4.6f,.34f,12,navy);
        box(x,9.14f,0,4.25f,.10f,11.6f,glass);
        for (int j=-2;j<=2;++j) box(x,9.21f,j*2,4.25f,.04f,.12f,ivory);
    }
    box(0,8.95f,0,15,.35f,5,navy);
    box(0,6.10f,14.11f,10.5f,4.2f,.26f,glass);
    for (const float x : {-5.16f,-3.58f,3.58f,5.16f})
        box(x,6.10f,14.29f,.13f,4.24f,.18f,navy);
    place(0,6.73f,14.48f); facadeClock(); endPlace();
    for (const float side : {-1.f,1.f}) {
        for (int i=0;i<6;++i)
            box(side*(5+4.0f*i),4.24f,14.29f,.13f,7.42f,.21f,steel);
    }
    place(-2.97f,1.57f,13.97f); terminalDoor(); endPlace();
    box(2.98f,1.57f,13.97f,1.9f,2.45f,.13f,navy);
    box(2.98f,1.71f,14.047f,1.63f,2.03f,.04f,glass);
    for (const float x : {-4.f,4.f}) box(x,1.62f,13.94f,.17f,2.7f,.32f,navy);
    box(0,.18f,15.25f,8.1f,.30f,3.4f,paving);
    box(0,.08f,17.15f,8.3f,.14f,.4f,paving);
    place(-9,2.23f,-7.46f);
    box(0,0,0,5.6f,.67f,.16f,navy);
    lettering("TICKETS",.086f,.085f,white);
    endPlace();
    for (const float x : {10.f,15.f,20.f}) {
        box(x,.60f,-8,3,.14f,.62f,wood);
        box(x,.99f,-8.28f,3,.53f,.12f,wood);
        for (const float dx : {-1.f,1.f}) box(x+dx,.37f,-8,.17f,.4f,.58f,steel);
    }
    box(0,3.25f,16,12,.35f,4,navy);
    box(0,3.39f,18.02f,11.4f,.56f,.13f,navy);
    place(0,3.39f,18.02f); lettering("RAILWAY STATION",.074f,.071f,white); endPlace();
    for (const float x : {-3.f,0.f,3.f}) box(x,3.058f,16.6f,1.5f,.05f,.18f,white);
    for (const float side : {-1.f,1.f}) {
        // These columns are outside the entrance steps and bear on their own plinths.
        box(side*5.4f,.15f,17.3f,.67f,.30f,.67f,paving);
        cylinder(side*5.4f,.30f,17.3f,.22f,2.79f,steel);
    }
    for(int i=0;i<3;++i) {
        box(-9+3*i,.8f,-8,2.5f,1.0f,1.1f,navy);
        box(-9+3*i,1.45f,-8,2.4f,.3f,1.2f,paving);
    }
}
void terminalWings(float halfWidth) {
    const float width=halfWidth-26;
    for (const float side : {-1.f,1.f}) {
        const float center=side*(26+width/2);
        box(center,.15f,0,width,.30f,28,ivory);
        box(center,4.04f,0,width,7.48f,27.8f,ivory);
        box(center,4,0,width,.34f,28.4f,navy);
        box(center,8.20f,0,width,.65f,28.9f,navy);
        box(center,8.63f,0,width-.35f,.23f,27.2f,steel);
        for (int i=0;i<7;++i) {
            const float x=side*(26+(i+.5f)*width/7);
            for (const float y : {2.05f,6.04f}) {
                place(x,y,14.02f); customWindow(width/7-.41f,2.80f); endPlace();
                place(x,y,-14.02f,180); customWindow(width/7-.64f,2.52f); endPlace();
            }
            box(x-width/14,4.14f,14.28f,.15f,7.28f,.28f,steel);
        }
    }
}

void controlTower() {
    box(0,.08f,0,9,.16f,9,ivory);
    for (const float side : {-1.f,1.f}) {
        box(side*2.52f,3.4f,3.75f,2.96f,6.6f,.5f,ivory);
        box(side*3.75f,3.4f,0,.5f,6.6f,7,ivory);
        box(side*1.05f,1.26f,4.03f,.10f,2.2f,.15f,navy);
    }
    box(0,3.4f,-3.75f,8,6.6f,.5f,ivory);
    box(0,4.55f,3.75f,2.08f,4.30f,.5f,ivory);
    place(0,3.70f,4.04f); customWindow(1.9f,2.15f); endPlace();
    box(0,2.51f,4.06f,2.14f,.15f,.18f,navy);
    box(0,2.49f,4.35f,2.48f,.18f,.85f,navy);
    box(0,.10f,4.58f,2.50f,.19f,.40f,paving);
    box(0,6.99f,0,12,.59f,12,navy);
    box(0,8.5f,0,11,2.5f,11,steel);
    for(int side=0;side<4;++side) {
        place(0,8.5f,0,90.0f*side);
        for(int i=-1;i<=1;++i) { place(i*3.5f,0,5.55f); customWindow(3.2f,2); endPlace(); }
        endPlace();
    }
    box(0,10,0,12,.5f,12,navy);
    cylinder(0,10.25f,0,.12f,2.5f,steel);
    box(0,12,0,2,.12f,.12f,steel);
}
}
void drawStation(const Layout& l) {
    place(0,.02f,l.terminalZ());
    glScalef(1,1,Layout::terminalDepthScale);
    terminal();
    terminalWings(l.terminalHalfWidth());
    endPlace();
    place(l.towerX(),.02f,l.towerZ()); controlTower(); endPlace();
    for (const float side : {-1.f,1.f}) {
        place(side*13,.04f,l.z(.64f),side>0 ? 180.f : 0.f);
        customLamp();
        endPlace();
    }
}
}
