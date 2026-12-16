#include "Layout.h"
#include "Details.h"

namespace team15 {
void drawGround(const Layout& l) {
    constexpr Color lawn{.46f,.53f,.39f};
    constexpr Color gravel{.58f,.58f,.54f};
    constexpr Color joint{.66f,.64f,.59f};
    plane(0,.01f,0,l.w,l.d,grass);

    // A continuous entrance axis passes through the concourse to the platforms.
    plane(0,.027f,l.z(.71f),l.w*.74f,l.d*.27f,paving);
    plane(0,.038f,l.z(.27f),l.gate,l.d*.73f,paving);
    const float apronFront=l.terminalZ()-14*Layout::terminalDepthScale;
    const float apronBack=l.platformZ()+Layout::halfPlatformDepth;
    plane(l.x(.12f),.03f,(apronFront+apronBack)/2,l.w*.56f,apronFront-apronBack,paving);
    plane(l.towerX(),.034f,l.z(.63f),4.2f,l.d*.26f,paving);
    plane(l.towerX()/2,.036f,l.z(.72f),l.towerX(),4.2f,paving);

    // Quiet lawn panels and flush cross paths subdivide the outer grounds.
    const int rowCount=5;
    const float bayDepth=l.d*.90f/rowCount;
    for (const float side : {-1.f,1.f}) {
        const float inner=l.w*.345f, outer=l.w*.5f;
        const float band=(outer-inner)/2;
        for (int bay=0;bay<rowCount;++bay) {
            const float z=l.z(-.84f)+(bay+.5f)*bayDepth;
            for (int strip=0;strip<2;++strip)
                plane(side*(inner+(strip+.5f)*band),.021f,z,band-1.25f,bayDepth-1.45f,
                      (bay+strip)%2 ? lawn : grass);
            plane(side*(inner+outer)/2,.022f,z+bayDepth/2,outer-inner,.9f,gravel);
        }

        // Two trees on each side frame the station without filling the plaza.
        for (const float z : {l.z(.50f),l.z(.82f)}) {
            const float x=side*l.x(.70f);
            box(x,.11f,z,4,.22f,4,paving);
            box(x,.235f,z,3.65f,.08f,3.65f,lawn);
            place(x,.275f,z,side*38);
            drawLandscapeTree();
            endPlace();
        }
        for (const float x : {side*l.x(.41f),side*l.x(.61f)})
            plane(x,.029f,l.z(.71f),.07f,l.d*.265f,joint);
        for (const float x : {side*l.x(.45f),side*l.x(.61f)})
            plane(x,.019f,l.z(-.16f),1.1f,l.d*.47f,gravel);
    }
    for (int i=-3;i<=3;++i)
        plane(i*l.w*.083f,.030f,l.z(.80f),.055f,l.d*.175f,joint);
    plane(0,.018f,l.z(-.91f),l.w*.97f,3.4f,gravel);
    // Flush joints divide the plaza, lawns and rear apron into small bays.
    for (int i=-4;i<=4;++i) {
        const float x=i*l.w/9;
        plane(x,.017f,0,.23f,l.d,gravel);
        if (i>=-3 && i<=3) plane(x,.032f,l.z(.71f),.07f,l.d*.27f,joint);
        if (i>=-2 && i<=3) plane(x,.033f,(apronFront+apronBack)/2,.08f,apronFront-apronBack,joint);
    }
    for (int i=-2;i<=2;++i)
        plane(0,.016f,i*l.d/6,l.w,.55f,gravel);
    for (const float z : {l.z(.54f),l.z(.85f)})
        plane(0,.032f,z,l.w*.74f,.07f,joint);

    // Site walls join the wings to the rear enclosure, leaving the street gate free.
    for (const auto& wall : l.boundaries()) {
        constexpr float cap=.12f;
        box(wall.x,(Layout::boundaryHeight-cap)/2,wall.z,
            wall.width,Layout::boundaryHeight-cap,wall.depth,paving);
        box(wall.x,Layout::boundaryHeight-cap/2,wall.z,
            wall.width,cap,wall.depth,navy);
    }

}
}
