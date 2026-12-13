#include "render/scene.h"
#include "world/terrain.h"
#include "core/config.h"
#include "objects/catalog.h"
#include "objects/art.h"
#include "objects/motion.h"
#include <algorithm>
#include <array>
#include <cmath>

float perspective(const Landscape& l,SpawnZone zone,float y) {
    if(l.type==LandscapeType::Empty || l.type==LandscapeType::Space || zone==SZ::Space) return 1.f;
    if(zone==SZ::Air) return .85f+.25f*std::clamp((y-.19f)/.31f,0.f,1.f);
    if(l.type==LandscapeType::Coast) {
        bool water=zone==SZ::Water || zone==SZ::Surface;
        float lo=water?SeaHorizon+.07f:BeachHorizon+.07f, hi=water?BeachHorizon-.07f:.91f;
        return .72f+.55f*std::clamp((y-lo)/(hi-lo),0.f,1.f);
    }
    if((openGround(l.type) || l.type==LandscapeType::Desert) && zone==SZ::Ground)
        return .72f+.55f*std::clamp((y-OpenGroundFar)/(OpenGroundNear-OpenGroundFar),0.f,1.f);
    return .72f+.55f*std::clamp((y-.52f)/.38f,0.f,1.f);
}

// Soft contact shadows and stylized water reflections, not collision geometry.
static void contactEffect(const Landscape& l,SpawnZone zone,Vector2 p,float scale,float alpha,int w,int h,float t) {
    if(l.type==LandscapeType::Empty || l.type==LandscapeType::Space || zone==SZ::Space || zone==SZ::Air || zone==SZ::Water) return;
    if(zone==SZ::Surface) {
        if((l.type==LandscapeType::River || l.type==LandscapeType::Swamp) && l.season==Season::Winter) return;
        if(l.type!=LandscapeType::Coast && l.type!=LandscapeType::River && l.type!=LandscapeType::Swamp) return;
        for(int i=0;i<3;i++) {
            float y=p.y+scale/h*(.32f+i*.12f);
            float x=p.x+scale/w*.08f*std::sin(t*3+i);
            float radius=scale*(.48f-i*.10f);
            // Keep the entire ripple within a conservative water boundary.
            float edge=radius/w;
            if(l.type==LandscapeType::Coast && y+.004f>BeachHorizon) continue;
            if(l.type==LandscapeType::River) {
                float k=(y-.52f)/.03f, center=.5f+.13f*std::sin(k*.36f+l.a[0]);
                if(y>.97f || std::abs(x-center)+edge>.035f+k*.009f) continue;
            }
            if(l.type==LandscapeType::Swamp && (y>=LakeY+LakeRY || std::abs(x-LakeX)+edge>lakeEdge(y+.004f))) continue;
            DrawEllipse(int(x*w),int(y*h),radius,std::max(1.f,scale*.045f),Fade(RAYWHITE,alpha*(.22f-i*.05f)));
        }
        return;
    }
    float strength=l.daytime==Daytime::Night?.12f:.24f;
    if(l.weather!=Weather::Clear) strength*=.65f;
    float offset=l.daytime==Daytime::Morning?-.18f:l.daytime==Daytime::Evening?.18f:0.f;
    DrawEllipse(int(p.x*w+scale*offset),int(p.y*h+scale*.65f),scale*.55f,scale*.12f,Fade(BLACK,alpha*strength));
}

void drawObjects(const std::vector<Obj>& objects,const Landscape& land,int w,int h,float clock) {
    struct RenderItem { const Obj* object; Vector2 position; };
    std::array<RenderItem,100> order{};
    size_t count=0;
    for(const auto& o:objects) order[count++]={&o,motionPosition(o,land)};
    std::stable_sort(order.begin(),order.begin()+count,[](const RenderItem& a,const RenderItem& b) {
        return a.position.y<b.position.y;
    });
    if(land.type==LandscapeType::Swamp) BeginScissorMode(0,0,w,std::max(0,h-StatusHeight));
    for(size_t i=0;i<count;i++) {
        const auto& o=*order[i].object;
        float a=std::min({1.f, o.age/.3f, (o.life-o.age)/.35f});
        float scale=std::min(w, h)*o.size*(.55f+.45f*std::min(1.f, o.age/.3f));
        Vector2 p=order[i].position;
        const auto zone=catalog[o.kind].zone;
        scale*=perspective(land,zone,p.y);
        // Reserve room for the sprite and its contact shadow above the status strip.
        if(land.type==LandscapeType::Swamp && zone!=SZ::Air && zone!=SZ::Space)
            scale=std::min(scale,std::max(1.f,(h-StatusHeight-p.y*h)/1.1f));
        contactEffect(land,zone,p,scale,a,w,h,clock);
        Obj future=o;
        future.motionAge+=.025f;
        float dx=motionPosition(future,land).x-p.x;
        float facing=dx<0?-1.f:1.f;
        // These sprites are drawn facing left; symmetric/front-facing art stays fixed.
        switch(o.kind) {
            case 8: case 27: facing=-facing; break;
            case 7: case 20: case 22: case 25: case 29: case 35:
            case 36: case 37: case 38: case 39: case 40: case 41:
            case 42: case 43: case 44: case 45: case 50: case 51:
            case 52: case 53: case 54: case 56: case 59: case 60:
            case 63: case 64: case 67: case 68: case 69: case 70: case 71: break;
            default: facing=1.f; break;
        }
        art(o.kind, p.x*w, p.y*h, scale, a, clock+o.phase,
            facing,o.motionAge*o.speed*9.f);
    }
    if(land.type==LandscapeType::Swamp) EndScissorMode();
}
