#include "render/transition.h"
#include "world/background.h"
#include "world/atmosphere.h"
#include <algorithm>

// Background-only crossfade. The previous composited frame is retained on
// interruption, so rapid changes do not restart from an obsolete landscape.
void SceneTransition::blit(RenderTexture2D target,int w,int h,float alpha){
        DrawTextureRec(target.texture,{0,0,float(w),-float(h)},{0,0},Fade(WHITE,alpha));
    }

void SceneTransition::release(){
        if(current.id) UnloadRenderTexture(current);
        if(previous.id) UnloadRenderTexture(previous);
        current={}; previous={}; valid=false;
    }

void SceneTransition::prepare(const Landscape& l,int w,int h,float t,float dt){
        if(w<=0 || h<=0) return;
        if(w!=width || h!=height) {
            release(); width=w; height=h;
            current=LoadRenderTexture(w,h); previous=LoadRenderTexture(w,h);
        }
        if(!current.id || !previous.id) return;
        bool changed=valid && (l.type!=last.type || l.season!=last.season ||
            l.daytime!=last.daytime || l.weather!=last.weather || l.a!=last.a);
        if(changed) { std::swap(current,previous); elapsed=0; }
        else elapsed=valid?std::min(Duration,elapsed+dt):Duration;
        BeginTextureMode(current);
        background(l,w,h,t); atmosphere(l,w,h,t);
        if(elapsed<Duration) {
            float u=elapsed/Duration;
            blit(previous,w,h,1.f-u*u*(3.f-2.f*u));
        }
        EndTextureMode();
        last=l; valid=true;
    }

void SceneTransition::draw(const Landscape& l,int w,int h,float t) const{
        if(valid && current.id) blit(current,w,h,1.f);
        else { background(l,w,h,t); atmosphere(l,w,h,t); }
    }
