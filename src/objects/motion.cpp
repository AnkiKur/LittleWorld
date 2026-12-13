#include "objects/motion.h"
#include "objects/catalog.h"
#include "world/terrain.h"

// Motion profiles are independent of artwork and compatibility weights.
enum class Motion { Walk, Hop, Crawl, Fly, Flutter, Swim, Float, Drive, Drift, Rise, Still };
static Motion motionFor(int k) {
    const auto& d=catalog[k];
    if(k==23) return Motion::Rise;
    if(d.zone==SZ::Space) return Motion::Drift;
    if(d.zone==SZ::Air) return d.category==OC::Insect?Motion::Flutter:Motion::Fly;
    if(d.zone==SZ::Water) return Motion::Swim;
    if(d.zone==SZ::Surface) return Motion::Float;
    if(d.category==OC::Vehicle) return Motion::Drive;
    if(k==1 || k==24 || k==27 || k==56) return Motion::Hop;
    if(k==47 || k==52 || k==53 || k==55 || k==58 || k==59 || k==60) return Motion::Crawl;
    if(d.category==OC::Animal) return Motion::Walk;
    return Motion::Still;
}

// Reflect a continuous path at its limits, without teleporting at edges.
static float reflectPath(float v,float lo,float hi) {
    float span=hi-lo;
    float q=std::fmod(v-lo,2*span);
    if(q<0) q+=2*span;
    return lo+(q<=span?q:2*span-q);
}
static Vector2 terrainMotionPosition(const Obj& o,const Landscape& l) {
    const float t=o.motionAge, v=o.speed*o.direction;
    float x=o.x,y=o.y;
    const auto m=motionFor(o.kind);
    const auto zone=catalog[o.kind].zone;
    switch(m) {
        case Motion::Walk: x+=v*.035f*t; y-=.008f*std::abs(std::sin(t*8)); break;
        case Motion::Hop: x+=v*.045f*t; y-=.045f*std::abs(std::sin(t*4)); break;
        case Motion::Crawl: x+=v*.015f*t; break;
        case Motion::Fly: x+=v*.085f*t; y+=.035f*std::sin(t*2); break;
        case Motion::Flutter: x+=v*.045f*t+.025f*std::sin(t*5); y+=.045f*std::sin(t*4); break;
        case Motion::Swim: x+=v*.045f*t; y+=.015f*std::sin(t*3); break;
        case Motion::Float: x+=v*.025f*t; y+=.006f*std::sin(t*3); break;
        case Motion::Drive: x+=v*.075f*t; break;
        case Motion::Drift: x+=v*.025f*t; y+=.035f*std::sin(t*.7f); break;
        case Motion::Rise: y-=.075f*o.speed*t; break;
        case Motion::Still: y-=.006f*std::abs(std::sin(t*2)); break;
    }
    if(l.type==LandscapeType::Empty || zone==SZ::Space) {
        return {reflectPath(x,.10f,.90f),m==Motion::Rise?std::max(.10f,y):reflectPath(y,.15f,.90f)};
    }
    if(zone==SZ::Air) return {reflectPath(x,.13f,.87f),reflectPath(y,.19f,.50f)};
    if(l.type==LandscapeType::River && (zone==SZ::Water || zone==SZ::Surface)) {
        y=reflectPath(o.y+v*.025f*t,.69f,.88f);
        float i=(y-.52f)/.03f;
        return {.5f+.13f*std::sin(i*.36f+l.a[0]),y};
    }
    if(l.type==LandscapeType::Swamp && (zone==SZ::Water || zone==SZ::Surface))
        {
        y=reflectPath(y,LakeWaterFar,LakeWaterNear);
        float edge=lakeEdge(y)*.75f;
        return {reflectPath(x,LakeX-edge,LakeX+edge),y};
    }
    if(l.type==LandscapeType::Coast && (zone==SZ::Water || zone==SZ::Surface))
        return {reflectPath(x,.13f,.87f),reflectPath(y,SeaHorizon+.05f,BeachHorizon-.05f)};
    if(l.type==LandscapeType::Coast) return {reflectPath(x,.13f,.87f),std::clamp(y,BeachHorizon+.025f,.94f)};
    if(l.type==LandscapeType::Village && zone==SZ::Road) {
        y=reflectPath(o.y+v*.035f*t,.72f,.89f);
        return {.50f+(o.x-.50f)*(y-.64f)/.24f,y};
    }
    if(l.type==LandscapeType::River || l.type==LandscapeType::Swamp) {
        if(l.type==LandscapeType::Swamp && o.y>=LakeFront)
            return {reflectPath(x,.10f,.90f),std::clamp(y,LakeFront,LakeBankNear)};
        y=std::clamp(y,l.type==LandscapeType::Swamp?LakeBankFar:.57f,
                     l.type==LandscapeType::Swamp?LakeBankNear:.94f);
        return bankPosition(l,x,y,o.x<.5f?false:true);
    }
    if((openGround(l.type) || l.type==LandscapeType::Desert) && zone==SZ::Ground)
        return {reflectPath(x,.13f,.87f),std::clamp(y,OpenGroundHorizon+.025f,OpenGroundNear)};
    return {reflectPath(x,.13f,.87f),std::max(.55f,std::min(y,.90f))};
}

Vector2 motionPosition(const Obj& o,const Landscape& l) {
    Vector2 p=terrainMotionPosition(o,l);
    const int w=GetScreenWidth(), h=GetScreenHeight();
    if(w<=0 || h<=StatusHeight+ObjectBottomPadding) return p;
    // Keep the center inside the playable area, reserving room for artwork.
    // On the narrow lake shore preserve terrain placement; rendering fits the sprite.
    const float reserve=std::min(w,h)*o.size*.65f;
    const float bottom=float(h-StatusHeight-ObjectBottomPadding);
    const float limit=std::max(0.f,(bottom-reserve)/h);
    if(l.type==LandscapeType::Swamp || l.type==LandscapeType::River)
        p.y=std::min(p.y,bottom/h);
    else p.y=std::min(p.y,limit);
    return p;
}
