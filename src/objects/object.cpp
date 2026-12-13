#include "objects/object.h"
#include "core/helpers.h"
#include "objects/catalog.h"
#include "objects/motion.h"
#include "world/terrain.h"

int objectWeight(int k,const Landscape& l) {
    const auto& d=catalog[k];
    if(l.type==LandscapeType::Empty) return 1;
    if(l.season==Season::Winter && !d.winterAllowed) return 0;
    // Snowman and sled require winter outside the unrestricted empty scene.
    if((k==79 || k==80) && l.season!=Season::Winter) return 0;
    if(l.season==Season::Winter && (l.type==LandscapeType::River || l.type==LandscapeType::Swamp)
        && (d.zone==SZ::Water || d.zone==SZ::Surface)) return 0;
    return d.weights[static_cast<int>(l.type)];
}
int chooseObject(const Landscape& l) {
    int total=0;
    for(int k=0;k<OBJECT_COUNT;k++) total+=objectWeight(k,l);
    if(total==0) return -1;
    int ticket=GetRandomValue(1,total);
    for(int k=0;k<OBJECT_COUNT;k++) {
        ticket-=objectWeight(k,l);
        if(ticket<=0) return k;
    }
    return -1;
}

// Coordinates follow the terrain drawn by background().
Vector2 spawnPosition(int k,const Landscape& l) {
    const auto zone=catalog[k].zone;
    if(l.type==LandscapeType::Empty || zone==SZ::Space) return {R(.13f,.87f),R(.19f,.81f)};
    if(zone==SZ::Air) return {R(.13f,.87f),R(.23f,.48f)};
    if(l.type==LandscapeType::Coast) {
        if(zone==SZ::Water || zone==SZ::Surface) return {R(.13f,.87f),R(SeaHorizon+.07f,BeachHorizon-.07f)};
        return {R(.13f,.87f),R(BeachHorizon+.07f,.91f)};
    }
    if(l.type==LandscapeType::River) {
        if(zone==SZ::Water || zone==SZ::Surface) {
            float y=R(.79f,.86f), i=(y-.52f)/.03f;
            return {.5f+.13f*std::sin(i*.36f+l.a[0]),y};
        }
        float y=R(.59f,.91f);
        return bankPosition(l,R(.06f,.94f),y,GetRandomValue(0,1)!=0);
    }
    if(l.type==LandscapeType::Swamp) {
        if(zone==SZ::Water || zone==SZ::Surface) {
            float y=R(LakeWaterFar,LakeWaterNear), edge=lakeEdge(y)*.75f;
            return {R(LakeX-edge,LakeX+edge),y};
        }
        // Broad foreground shore, plus both side banks.
        if(GetRandomValue(0,2)!=0) return {R(.10f,.90f),R(LakeFront,LakeBankNear)};
        return bankPosition(l,R(.06f,.94f),R(LakeBankFar,LakeFront),GetRandomValue(0,1)!=0);
    }
    if(l.type==LandscapeType::City) return {R(.13f,.87f),zone==SZ::Road?.87f:.79f};
    if(l.type==LandscapeType::Village && zone==SZ::Road) return {R(.46f,.54f),.88f};
    if((openGround(l.type) || l.type==LandscapeType::Desert) && zone==SZ::Ground)
        return {R(.13f,.87f),R(OpenGroundFar,OpenGroundNear)};
    return {R(.13f,.87f),R(.77f,.87f)};
}

// Fade objects that no longer belong to the scene; do not resurrect them.
void reconcileObjects(std::vector<Obj>& objects,const Landscape& l,bool moved) {
    for(auto& o:objects) {
        if(objectWeight(o.kind,l)==0) o.life=std::min(o.life,o.age+.35f);
        else if(moved && l.type!=LandscapeType::Empty) {
            Vector2 p=spawnPosition(o.kind,l); o.x=p.x; o.y=p.y; o.motionAge=0;
        }
    }
}

void fadeObjects(std::vector<Obj>& objects) {
    for (auto &o:objects)o.life=std::min(o.life, o.age+.35f);
}
void reanchorObjects(std::vector<Obj>& objects,const Landscape& land) {
    for(auto& o:objects) {
        Vector2 p=motionPosition(o,land); o.x=p.x; o.y=p.y; o.motionAge=0;
    }
}
Obj& addObject(std::vector<Obj>& objects,int k,Vector2 p) {
    if (objects.size()>=100)objects.erase(objects.begin());
    objects.push_back({k, p.x, p.y, R(.055, .105), 0, R(12, 24), R(0, 6.28),
        0, GetRandomValue(0,1)?1.f:-1.f, R(.75f,1.25f)});
    return objects.back();
}
void updateObjects(std::vector<Obj>& objects,float dt) {
    for (auto &o:objects) { o.age+=dt; o.motionAge+=dt; }
    objects.erase(std::remove_if(objects.begin(), objects.end(), [](const Obj&o) {
        return o.age>=o.life;
    }), objects.end());
}
