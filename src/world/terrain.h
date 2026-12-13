#pragma once
#include "world/landscape.h"
#include "raylib.h"
#include "core/config.h"
#include <algorithm>
#include <cmath>

// Shared open terrain bounds for spawning, motion and perspective.
inline bool openGround(LandscapeType type) {
    return type==LandscapeType::Forest || type==LandscapeType::WinterForest ||
           type==LandscapeType::Meadow || type==LandscapeType::Mountains ||
           type==LandscapeType::WheatField;
}
inline float lakeEdge(float y) {
    float q=(y-LakeY)/LakeRY;
    return LakeRX*std::sqrt(std::max(0.f,1.f-q*q));
}
inline float riverCenter(const Landscape& l,float y) {
    return .5f+.13f*std::sin((y-.52f)/.03f*.36f+l.a[0]);
}
inline float riverWidth(float y) { return .045f+(y-.52f)*.30f; }
inline Vector2 bankPosition(const Landscape& l,float x,float y,bool right) {
    float center=l.type==LandscapeType::Swamp?LakeX:riverCenter(l,y);
    float edge=l.type==LandscapeType::Swamp?lakeEdge(y):riverWidth(y);
    float lo=right?center+edge+.035f:.06f;
    float hi=right?.94f:center-edge-.035f;
    if(hi<=lo) return {right?.94f:.06f,y};
    float span=hi-lo,q=std::fmod(x-lo,2*span);
    if(q<0) q+=2*span;
    return {lo+(q<=span?q:2*span-q),y};
}
