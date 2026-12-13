#pragma once
#include "raylib.h"
#include "world/landscape.h"

class SceneTransition {
    RenderTexture2D current{}, previous{};
    Landscape last{};
    int width=0,height=0;
    float elapsed=0;
    bool valid=false;
    static constexpr float Duration=.65f;
    static void blit(RenderTexture2D target,int w,int h,float alpha);
public:
    void release();
    void prepare(const Landscape& l,int w,int h,float t,float dt);
    void draw(const Landscape& l,int w,int h,float t) const;
};
