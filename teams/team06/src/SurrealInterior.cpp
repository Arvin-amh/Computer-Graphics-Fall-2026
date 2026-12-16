#include "GalleryGeometry.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace team06 {
namespace {
constexpr float kPi = 3.14159265359f;
constexpr Vec kBlack{0.028f, 0.023f, 0.028f};
constexpr Vec kIvory{0.89f, 0.85f, 0.73f};
constexpr Vec kRed{0.43f, 0.012f, 0.029f};
constexpr Vec kWood{0.20f, 0.075f, 0.042f};

void point(const Vec& p) { glVertex3f(p.x, p.y, p.z); }

void face(const Vec& a, const Vec& b, const Vec& c, const Vec& d) {
    const Vec n = glm::normalize(glm::cross(b - a, c - a));
    glNormal3f(n.x, n.y, n.z);
    point(a); point(b); point(c); point(d);
}

void ellipsoid(const Vec& center, const Vec& scale, const Vec& tint) {
    MatrixFrame frame;
    glTranslatef(center.x, center.y, center.z);
    glScalef(scale.x, scale.y, scale.z);
    color(tint);
    citylab::shapes::sphere(1, 8, 4);
}

// A closed tapered segment follows an arbitrary 3D direction.
void limb(const Vec& a, const Vec& b, float r0, float r1, const Vec& tint) {
    const Vec axis = glm::normalize(b - a);
    const Vec u = glm::normalize(glm::cross(axis, std::abs(axis.y) < 0.9f ? Vec{0,1,0} : Vec{1,0,0}));
    const Vec v = glm::cross(axis, u);
    const auto rim = [&](const Vec& p, float r, int i) {
        const float angle = 2 * kPi * (i % 6) / 6;
        return p + r * (std::cos(angle) * u + std::sin(angle) * v);
    };
    color(tint);
    glBegin(GL_QUADS);
    for (int i = 0; i < 6; ++i)
        face(rim(a,r0,i), rim(a,r0,i+1), rim(b,r1,i+1), rim(b,r1,i));
    glEnd();
    glBegin(GL_TRIANGLES);
    glNormal3f(-axis.x,-axis.y,-axis.z);
    for (int i = 0; i < 6; ++i) { point(a); point(rim(a,r0,i+1)); point(rim(a,r0,i)); }
    glNormal3f(axis.x,axis.y,axis.z);
    for (int i = 0; i < 6; ++i) { point(b); point(rim(b,r1,i)); point(rim(b,r1,i+1)); }
    glEnd();
}

void cushion(const Vec& center, const Vec& size) {
    constexpr std::array<glm::vec2,8> outline{{
        {-0.38f,-0.5f},{0.38f,-0.5f},{0.5f,-0.38f},{0.5f,0.38f},
        {0.38f,0.5f},{-0.38f,0.5f},{-0.5f,0.38f},{-0.5f,-0.38f}
    }};
    const auto corner = [&](int ring,int i) {
        const float extent = ring == 1 ? 1.0f : 0.91f;
        const auto p = outline[i % 8];
        return center + Vec{p.x * size.x * extent, (ring - 1) * size.y * 0.5f, p.y * size.z * extent};
    };
    color(kBlack);
    glBegin(GL_QUADS);
    for (int ring=0;ring<2;++ring)
        for(int i=0;i<8;++i)
            face(corner(ring,i),corner(ring+1,i),corner(ring+1,i+1),corner(ring,i+1));
    glEnd();
    glBegin(GL_TRIANGLES);
    for(int ring : {0,2}) {
        glNormal3f(0,ring==0 ? -1.0f : 1.0f,0);
        const Vec middle = center + Vec{0,(ring-1)*size.y*0.5f,0};
        for(int i=0;i<8;++i) {
            point(middle);
            point(corner(ring,ring==0 ? i : i+1));
            point(corner(ring,ring==0 ? i+1 : i));
        }
    }
    glEnd();
}
} // namespace

void velvetCurtain(float width, float height) {
    const int folds = static_cast<int>(std::ceil(width / 0.55f));
    const float pitch = width / folds;
    // Each pleat is a closed triangular prism, with its ridge toward the visitor.
    for(int i=0;i<folds;++i) {
        const float x = -width*0.5f+i*pitch;
        const Vec a{x,0,0}, b{x+pitch,0,0}, c{x+pitch*0.5f,0,0.28f};
        const Vec up{0,height,0};
        glBegin(GL_QUADS);
        color(kRed * (0.72f+0.07f*(i%3)));
        face(a,c,c+up,a+up);
        color(kRed * (1.13f+0.05f*(i%2)));
        face(c,b,b+up,c+up);
        color(kRed*0.55f);
        face(b,a,a+up,b+up);
        glEnd();
        glBegin(GL_TRIANGLES);
        glNormal3f(0,-1,0); point(a);point(b);point(c);
        glNormal3f(0,1,0); point(a+up);point(c+up);point(b+up);
        glEnd();
    }
    block({0,height+0.10f,0.06f},{width+0.1f,0.23f,0.42f},kRed*0.7f);
}

void chevronFloor(float width, float depth) {
    constexpr int columns = 12;
    constexpr int stripes = 26;
    const float dx = width/columns;
    const float dz = depth/stripes;
    glBegin(GL_QUADS);
    glNormal3f(0,1,0);
    for(int row=0;row<stripes;++row) {
        color(row%2 ? kIvory : kBlack);
        for(int column=0;column<columns;++column) {
            const float x0 = -width*0.5f+column*dx, x1=x0+dx;
            const float shift0 = column%2 ? dz*0.80f : 0;
            const float shift1 = column%2 ? 0 : dz*0.80f;
            const float z0=-depth*0.5f+row*dz;
            const float a=std::min(depth*0.5f,z0+shift0), b=std::min(depth*0.5f,z0+shift1);
            const float c=std::min(depth*0.5f,z0+dz+shift1), d=std::min(depth*0.5f,z0+dz+shift0);
            point({x0,0,a});point({x0,0,d});point({x1,0,c});point({x1,0,b});
        }
    }
    glEnd();
}

void loungeChair() {
    block({0,0.21f,0},{1.24f,0.18f,1.22f},kWood);
    cushion({0,0.49f,0.05f},{1.17f,0.36f,1.23f});
    {
        MatrixFrame back;
        glTranslatef(0,1.0f,-0.46f);
        glRotatef(-8,1,0,0);
        cushion({0,0,0},{1.24f,1.0f,0.29f});
    }
    for(float side : {-1.0f,1.0f}) {
        cushion({side*0.69f,0.73f,0},{0.27f,0.48f,1.31f});
        block({side*0.69f,0.92f,0.02f},{0.29f,0.07f,1.33f},kWood);
        for(float z : {-0.43f,0.43f})
            block({side*0.48f,0.14f,z},{0.11f,0.28f,0.11f},kWood);
    }
}

void loungeTable() {
    block({0,0.66f,0},{1.22f,0.09f,1.02f},kWood);
    block({0,0.24f,0},{0.94f,0.07f,0.76f},kWood);
    for(float x : {-0.43f,0.43f}) for(float z : {-0.33f,0.33f})
        block({x,0.34f,z},{0.075f,0.64f,0.075f},palette::bronze*0.6f);
    limb({0,0.71f,0},{0,0.95f,0},0.12f,0.055f,palette::glaze);
    ellipsoid({0,1.07f,0},{0.16f,0.16f,0.16f},palette::olive);
}

void figureSculpture() {
    constexpr Vec stone{0.79f,0.77f,0.68f};
    // An original faceted, draped figure, modelled from an asymmetric torso profile.
    constexpr std::array<Vec,8> rings{{
        {0.35f,0.0f,0.27f},{0.30f,0.40f,0.24f},{0.37f,0.93f,0.25f},
        {0.24f,1.20f,0.19f},{0.37f,1.56f,0.22f},{0.43f,1.78f,0.21f},
        {0.14f,1.91f,0.13f},{0.13f,2.02f,0.12f}
    }};
    const auto at = [&](int row,int side) {
        const float a=2*kPi*(side%8)/8;
        const auto p=rings[row];
        return Vec{0.07f*std::sin(p.y*2)+p.x*std::cos(a),p.y,p.z*std::sin(a)};
    };
    color(stone);
    glBegin(GL_QUADS);
    for(int row=0;row<7;++row) for(int i=0;i<8;++i)
        face(at(row,i),at(row+1,i),at(row+1,i+1),at(row,i+1));
    glEnd();
    glBegin(GL_TRIANGLES);
    for(int row : {0,7}) {
        glNormal3f(0,row==0 ? -1.0f : 1.0f,0);
        Vec center{0.07f*std::sin(rings[row].y*2),rings[row].y,0};
        for(int i=0;i<8;++i) {
            point(center);point(at(row,row==0 ? i : i+1));point(at(row,row==0 ? i+1 : i));
        }
    }
    glEnd();
    ellipsoid({-0.08f,2.22f,0.01f},{0.22f,0.29f,0.22f},stone);
    block({-0.08f,2.21f,0.235f},{0.065f,0.10f,0.065f},stone);
    limb({-0.39f,1.73f,0},{-0.50f,1.24f,0.07f},0.11f,0.085f,stone);
    limb({-0.50f,1.24f,0.07f},{0.15f,1.48f,0.28f},0.085f,0.065f,stone);
    limb({0.40f,1.73f,0},{0.50f,1.24f,0.12f},0.11f,0.085f,stone);
    limb({0.50f,1.24f,0.12f},{0.12f,0.88f,0.29f},0.085f,0.06f,stone);
}

void uncannyTree() {
    constexpr Vec bark{0.38f,0.34f,0.32f};
    constexpr std::array<Vec,5> spine{{{0,0,0},{0.10f,1.35f,0.07f},
        {-0.05f,2.8f,0},{0.17f,4.0f,-0.05f},{0.02f,5.25f,0.03f}}};
    for(int i=0;i<4;++i) limb(spine[i],spine[i+1],0.19f-i*0.028f,0.16f-i*0.028f,bark);
    for(int i=0;i<8;++i) {
        const float side=i%2 ? 1.0f : -1.0f;
        const float y=1.6f+i*0.40f;
        const Vec root{0.05f,y,0}, elbow{side*(1.45f+0.13f*(i%3)),y+0.32f,(i%3-1)*0.45f};
        const Vec tip{side*(2.9f+0.17f*(i%3)),y+0.70f,(i%3-1)*0.73f};
        limb(root,elbow,0.095f,0.050f,bark);
        limb(elbow,tip,0.050f,0.012f,bark);
        limb(elbow,elbow+Vec{side*0.63f,0.86f,0.21f},0.039f,0.009f,bark);
    }
    for(int i=0;i<4;++i) {
        const float a=i*kPi*0.5f;
        limb({0,0.19f,0},{0.60f*std::cos(a),0.015f,0.60f*std::sin(a)},0.15f,0.035f,bark);
    }
    ellipsoid({0.02f,5.48f,0.05f},{0.48f,0.64f,0.45f},{0.76f,0.63f,0.62f});
    ellipsoid({0.19f,5.39f,0.34f},{0.23f,0.25f,0.17f},{0.48f,0.28f,0.30f});
}

void narrowingGallery() {
    constexpr int columns=16, rows=24;
    constexpr float depth=17.0f;
    // Only the tile coordinates bend. The walking surface stays level.
    const auto tile = [&](int column,int row) {
        const float u=static_cast<float>(column)/columns, v=static_cast<float>(row)/rows;
        const float trough=std::exp(-std::pow((u-0.62f)/0.23f,2));
        const float left=-9.2f+7.2f*v, right=9.2f-7.2f*v;
        const float warped=(u-0.5f)*(1-0.24f*std::sin(kPi*v)*trough*4*u*(1-u))+0.5f;
        const float x=left+(right-left)*warped;
        const float bend=2.7f*std::sin(kPi*u)*trough*std::sin(2*kPi*v);
        return Vec{x,0.0f,-depth*v+bend};
    };
    glBegin(GL_QUADS);
    glNormal3f(0,1,0);
    for(int row=0;row<rows;++row) for(int column=0;column<columns;++column) {
        const float u=(column+0.5f)/columns, v=(row+0.5f)/rows;
        const float shade=1.0f-0.65f*std::exp(-std::pow((u-0.62f)/0.23f,2)-std::pow((v-0.54f)/0.24f,2));
        color((row+column)%2 ? kIvory*shade : kBlack);
        point(tile(column,row));point(tile(column+1,row));
        point(tile(column+1,row+1));point(tile(column,row+1));
    }
    glEnd();
    // A continuous striped shell narrows and sags above the flat optical floor.
    constexpr int bands=64, roofColumns=10;
    const auto roof = [&](int column,int band) {
        const float u=static_cast<float>(column)/roofColumns, t=static_cast<float>(band)/bands;
        const float chevron=(column%2 ? 0.95f : 0.0f)*std::sin(kPi*t);
        const float v=std::clamp(t+chevron/depth,0.0f,1.0f);
        const float height=5.8f-2.6f*v-1.20f*std::sin(kPi*v)*(1-std::pow(2*u-1,2));
        const float left=-9.2f+7.2f*v;
        return Vec{left+(-2*left)*u,height,-depth*v};
    };
    glBegin(GL_QUADS);
    for(int band=0;band<bands;++band) {
        color(band%2 ? kIvory : kBlack);
        for(int column=0;column<roofColumns;++column)
            face(roof(column,band),roof(column+1,band),roof(column+1,band+1),roof(column,band+1));
        for(int column : {0,roofColumns}) {
            const Vec a=roof(column,band), b=roof(column,band+1);
            if(column==0) face({a.x,0,a.z},a,b,{b.x,0,b.z});
            else face({b.x,0,b.z},b,a,{a.x,0,a.z});
        }
    }
    glEnd();
    // Closed outer partitions isolate the room from the bright gallery.
    // The straight left partition reaches both hall walls, with a side doorway.
    block({-9.75f,3.2f,-9.97f},{0.35f,6.4f,21.14f},kBlack);
    block({-9.75f,3.2f,3.24f},{0.35f,6.4f,0.48f},kBlack);
    block({-9.75f,4.75f,1.8f},{0.35f,3.3f,2.4f},kBlack);
    // Close the short gap at the lining's front edge without tilting the partition.
    block({-9.475f,3.2f,-0.08f},{0.90f,6.4f,0.18f},kBlack);
    block({0.85f,3.2f,-17.55f},{21.55f,6.4f,0.25f},kBlack);
    block({0.85f,6.5f,-9.55f},{21.55f,0.20f,19.7f},kBlack);
    // The shell edges share the floor boundary; no open cracks show the gallery.
    block({0,1.42f,-17.35f},{3.6f,2.84f,0.15f},kBlack);
    block({0,1.30f,-17.24f},{1.12f,2.60f,0.10f},kRed*0.60f);
    block({0.36f,1.22f,-17.16f},{0.06f,0.06f,0.06f},palette::bronze);
}

void texturedBlock(const Vec& center, const Vec& size, GLuint texture, float repeats) {
    MatrixFrame frame;
    glTranslatef(center.x,center.y,center.z);
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D,texture);
    glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
    glColor3f(1,1,1);
    citylab::shapes::box(size.x,size.y,size.z,repeats);
    glPopAttrib();
}

void facetedCeiling() {
    constexpr std::array<Vec,5> tones{{
        {0.75f,0.45f,0.20f},{0.53f,0.20f,0.10f},{0.88f,0.75f,0.48f},
        {0.91f,0.88f,0.75f},{0.65f,0.40f,0.23f}
    }};
    constexpr int columns=10,rows=6;
    constexpr float width=53.1f,depth=24.1f,top=8.12f;
    for(int row=0;row<rows;++row) for(int column=0;column<columns;++column) {
        const float x=-width*0.5f+column*width/columns;
        const float z=-12.15f+row*depth/rows;
        const std::array<Vec,4> corners{{{x,top,z},{x+width/columns,top,z},
            {x+width/columns,top,z+depth/rows},{x,top,z+depth/rows}}};
        const Vec low{x+width/columns*(0.36f+0.09f*((row+column)%3)),
            7.20f+0.15f*((column*3+row)%4),z+depth/rows*(0.40f+0.13f*(column%2))};
        glBegin(GL_TRIANGLES);
        for(int side=0;side<4;++side) {
            color(tones[(side+column*2+row*3)%tones.size()]);
            const Vec a=corners[side],b=corners[(side+1)%4];
            const Vec n=glm::normalize(glm::cross(b-a,low-a));
            glNormal3f(n.x,n.y,n.z);
            point(a);point(b);point(low);
        }
        glEnd();
        glBegin(GL_QUADS);
        color(tones[2]);
        face(corners[3],corners[2],corners[1],corners[0]);
        glEnd();
        if(column%3==1 && row%3==1) {
            MatrixFrame fixture;
            glTranslatef(low.x,low.y-0.01f,low.z);
            glRotatef(180,1,0,0);
            glScalef(0.19f,0.10f,0.19f);
            ceramicVessel(9,palette::bronze,palette::sand);
            glTranslatef(0,1.61f,0);
            glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
            glDisable(GL_LIGHTING);
            color({1.0f,0.95f,0.77f});
            citylab::shapes::disk(0.30f,9);
            glPopAttrib();
        }
    }
}

void wallVortex() {
    constexpr float radius=2.8f, thickness=0.54f;
    // A rectangular wall surrounding a circular opening, front, back and returns.
    std::array<float,44> angles{};
    for(int i=0;i<40;++i) angles[i]=2*kPi*i/40;
    int next=40;
    for(float x : {-13.5f,10.5f}) for(float y : {-3.9f,4.5f}) {
        float a=std::atan2(y,x);
        angles[next++]=a<0 ? a+2*kPi : a;
    }
    std::sort(angles.begin(),angles.end());
    const auto circle = [&](float a,float z) { return Vec{radius*std::cos(a),radius*std::sin(a),z}; };
    const auto border = [&](float a,float z) {
        const float c=std::cos(a),s=std::sin(a);
        const float tx=std::abs(c)<0.00001f ? 1e6f : (c>0 ? 10.5f : -13.5f)/c;
        const float ty=std::abs(s)<0.00001f ? 1e6f : (s>0 ? 4.5f : -3.9f)/s;
        return Vec{std::min(tx,ty)*c,std::min(tx,ty)*s,z};
    };
    color(palette::limestone);
    glBegin(GL_QUADS);
    for(std::size_t i=0;i<angles.size();++i) {
        const float a=angles[i],b=angles[(i+1)%angles.size()];
        const Vec ca=circle(a,0),cb=circle(b,0),oa=border(a,0),ob=border(b,0);
        constexpr Vec back{0,0,-thickness};
        face(ca,oa,ob,cb);
        face(cb+back,ob+back,oa+back,ca+back);
        face(oa,oa+back,ob+back,ob);
        face(cb,cb+back,ca+back,ca);
    }
    glEnd();
    constexpr int rings=12, sectors=40;
    const auto funnel = [&](int ring,int sector) {
        const float t=static_cast<float>(ring)/rings;
        const float a=2*kPi*(sector%sectors)/sectors+0.32f*t;
        const float r=radius*(1-0.95f*t);
        return Vec{r*std::cos(a)+0.45f*t*t,r*std::sin(a)-0.35f*t*t,-3.4f*t};
    };
    glBegin(GL_QUADS);
    for(int ring=0;ring<rings;++ring) for(int i=0;i<sectors;++i) {
        const float fade=std::pow(1-static_cast<float>(ring)/rings,1.8f);
        color((ring+i)%2 ? kIvory*fade : kBlack);
        face(funnel(ring,i),funnel(ring,i+1),funnel(ring+1,i+1),funnel(ring+1,i));
    }
    glEnd();
    color(kBlack);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0,0,1);
    point({0.45f,-0.35f,-3.4f});
    for(int i=0;i<=sectors;++i) point(funnel(rings,i));
    glEnd();
}

void framedImage(GLuint texture, float width, float height) {
    block({0,0,-0.05f},{width+0.18f,height+0.18f,0.12f},kBlack);
    if(!texture) return;
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D,texture);
    glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
    glColor3f(1,1,1);
    glBegin(GL_QUADS);
    glNormal3f(0,0,1);
    glTexCoord2f(0,0);glVertex3f(-width*0.5f,-height*0.5f,0.02f);
    glTexCoord2f(1,0);glVertex3f(width*0.5f,-height*0.5f,0.02f);
    glTexCoord2f(1,1);glVertex3f(width*0.5f,height*0.5f,0.02f);
    glTexCoord2f(0,1);glVertex3f(-width*0.5f,height*0.5f,0.02f);
    glEnd();
    glPopAttrib();
}
} // namespace team06
