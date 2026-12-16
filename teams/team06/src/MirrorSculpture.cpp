#include "GalleryGeometry.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace team06 {
namespace {
constexpr float pi=3.14159265359f;
constexpr Vec origin{0,2.1f,-6.0f};
struct Sample { Vec p,n; };
Sample buildSample(int i,int j) {
    const float t=i/48.0f,a=-0.94f*pi+1.92f*pi*t,b=2*pi*(j%8)/8;
    const float width=0.008f+0.40f*std::pow(std::sin(pi*t),0.65f);
    const float thick=0.008f+0.18f*std::sin(pi*t);
    const Vec outward{-std::sin(a),std::cos(a),0};
    const Vec center{1.30f*std::sin(a),1.93f-1.65f*std::cos(a)+0.25f*t,0};
    return {center+outward*(width*std::cos(b))+Vec{0,0,thick*std::sin(b)},
            glm::normalize(outward*(std::cos(b)/width)+Vec{0,0,std::sin(b)/thick})};
}
const Sample& sample(int i,int j) {
    static const auto mesh=[] {
        std::array<Sample,49*8> vertices{};
        for(int ring=0;ring<=48;++ring) for(int side=0;side<8;++side)
            vertices[ring*8+side]=buildSample(ring,side);
        return vertices;
    }();
    return mesh[i*8+j%8];
}
}

GLuint makeMirrorMap(citylab::Context& context, GLuint portrait) {
    (void)sample(0,0); // Cache the fixed mesh during init, alongside its reflection map.
    constexpr int width=512,height=256;
    std::vector<unsigned char> pixels(width*height*4);
    GLint pw=0,ph=0;
    glPushAttrib(GL_TEXTURE_BIT);
    glBindTexture(GL_TEXTURE_2D,portrait);
    glGetTexLevelParameteriv(GL_TEXTURE_2D,0,GL_TEXTURE_WIDTH,&pw);
    glGetTexLevelParameteriv(GL_TEXTURE_2D,0,GL_TEXTURE_HEIGHT,&ph);
    std::vector<unsigned char> photo(static_cast<std::size_t>(pw)*ph*4);
    if(pw>0 && ph>0) glGetTexImage(GL_TEXTURE_2D,0,GL_RGBA,GL_UNSIGNED_BYTE,photo.data());
    glPopAttrib();
    // One-bounce CPU rays from the sculpture center to the static room envelope.
    // This approximation excludes self-reflections and exact per-point parallax.
    for(int y=0;y<height;++y) for(int x=0;x<width;++x) {
        const float longitude=2*pi*((x+0.5f)/width-0.5f);
        const float latitude=pi*((y+0.5f)/height-0.5f);
        const Vec d{std::cos(latitude)*std::cos(longitude),std::sin(latitude),
                    std::cos(latitude)*std::sin(longitude)};
        float distance=1e6f;
        int side=-1;
        const std::array<float,6> planes{-26.5f,26.5f,0.18f,7.6f,-12.1f,11.8f};
        for(int plane=0;plane<6;++plane) {
            const int axis=plane/2;
            if(std::abs(d[axis])<1e-6f) continue;
            const float hit=(planes[plane]-origin[axis])/d[axis];
            if(hit>0 && hit<distance) {distance=hit;side=plane;}
        }
        const Vec p=origin+d*distance;
        const float portraitHalfWidth=ph>0 ? 2.05f*pw/ph : 0.0f;
        Vec color{0.72f,0.67f,0.55f};
        if(side==2) {
            const bool dark=p.x<-5 ? (static_cast<int>(std::floor((p.z+0.7f*std::abs(std::fmod(p.x,3.6f)-1.8f))/0.9f))&1)
                                    : ((static_cast<int>(std::floor(p.x))+static_cast<int>(std::floor(p.z)))&1);
            color=dark ? Vec{0.025f} : Vec{0.90f,0.87f,0.76f};
        } else if(side==3) {
            constexpr std::array<Vec,3> roof{{{0.76f,0.45f,0.21f},{0.40f,0.15f,0.07f},{0.91f,0.87f,0.72f}}};
            const int cell=std::abs(static_cast<int>(std::floor(p.x/2))+static_cast<int>(std::floor(p.z/2)));
            color=roof[cell%3];
        } else if(side==0 || (side==4 && p.x<-5)) {
            color=Vec{0.49f,0.015f,0.03f}*(0.65f+0.35f*std::abs(std::sin((side==0 ? p.z : p.x)*11)));
        } else if(side==4 && std::abs(p.x)<portraitHalfWidth && p.y>1.35f && p.y<5.45f && !photo.empty()) {
            const int px=std::clamp(static_cast<int>((p.x+portraitHalfWidth)/(2*portraitHalfWidth)*pw),0,pw-1);
            const int py=std::clamp(static_cast<int>((p.y-1.35f)/4.1f*ph),0,ph-1);
            const std::size_t index=(static_cast<std::size_t>(py)*pw+px)*4;
            color=Vec{photo[index],photo[index+1],photo[index+2]}/255.0f;
        } else if(side==1 || (side==4 && p.x>5)) color=Vec{0.025f};
        const std::size_t index=(y*width+x)*4;
        for(int channel=0;channel<3;++channel) pixels[index+channel]=static_cast<unsigned char>(std::clamp(color[channel],0.0f,1.0f)*255);
        pixels[index+3]=255;
    }
    return context.createTexture(width,height,pixels.data());
}

void mirrorSculpture(GLuint texture,const Vec& camera) {
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D,texture);
    glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
    glColor3f(0.94f,0.96f,1.0f);
    const auto emitFace = [&](const std::array<Sample,4>& corners,int count) {
        std::array<glm::vec2,4> uv{};
        float minimum=1,maximum=0;
        for(int k=0;k<count;++k) {
            Vec incident=corners[k].p-camera;
            if(glm::dot(incident,incident)<1e-8f) incident={0,0,1};
            const Vec reflected=glm::reflect(glm::normalize(incident),corners[k].n);
            uv[k]={std::atan2(reflected.z,reflected.x)/(2*pi)+0.5f,
                   std::asin(std::clamp(reflected.y,-1.0f,1.0f))/pi+0.5f};
            minimum=std::min(minimum,uv[k].x);maximum=std::max(maximum,uv[k].x);
        }
        for(int k=0;k<count;++k) {
            if(maximum-minimum>0.5f && uv[k].x<0.5f) uv[k].x+=1;
            glTexCoord2f(uv[k].x,uv[k].y);
            glNormal3f(corners[k].n.x,corners[k].n.y,corners[k].n.z);
            glVertex3f(corners[k].p.x,corners[k].p.y,corners[k].p.z);
        }
    };
    glBegin(GL_QUADS);
    for(int i=0;i<48;++i) for(int j=0;j<8;++j)
        emitFace({sample(i,j),sample(i,j+1),sample(i+1,j+1),sample(i+1,j)},4);
    glEnd();
    glBegin(GL_TRIANGLES);
    for(int end : {0,48}) for(int j=1;j<7;++j)
        emitFace({sample(end,0),sample(end,end==0 ? j+1 : j),sample(end,end==0 ? j : j+1),{}},3);
    glEnd();
    glPopAttrib();
}
}
