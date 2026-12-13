#include "world/atmosphere.h"
#include "world/environment.h"
#include "core/helpers.h"
#include <algorithm>
#include <cmath>

// Weather is deterministic per frame; no random calls in the render loop.
void atmosphere(const Landscape& l,int w,int h,float t) {
    if (!atmospheric(l.type)) return;
    if (l.daytime==Daytime::Night) DrawRectangle(0,0,w,h,Fade(C(20,30,65),.38f));
    if(l.season==Season::Autumn && (l.type==LandscapeType::Forest || l.type==LandscapeType::WinterForest || l.type==LandscapeType::Village || l.type==LandscapeType::City || l.type==LandscapeType::River)) {
        for(int i=0;i<22;i++) {
            float u=std::fmod(l.a[i]+t*.085f,1.f);
            float x=std::fmod(l.a[(i+5)%24]+t*.012f*windStrength(l)+.025f*sin(t*1.4f+i)+1.f,1.f);
            float y=.32f+.65f*u;
            DrawEllipse(int(x*w),int(y*h),h*(.003f+.003f*std::abs(sin(t*3+i))),h*.003f,Fade(i%2?C(224,150,49):C(183,91,42),std::min(1.f,std::min(u,1-u)*12.f)));
        }
    }
    if (l.weather==Weather::Clear || l.weather==Weather::Cloudy || l.weather==Weather::Rain || l.weather==Weather::Snow) {
        for (int i=0;i<(l.weather==Weather::Clear?2:6);i++) {
            float x=std::fmod(l.a[i]+t*.012f*windStrength(l),1.2f)-.1f;
            float y=.08f+.16f*l.a[i+6];
            Color c=l.weather==Weather::Rain?C(125,142,156):C(225,232,237);
            DrawEllipse(int(x*w),int(y*h),w*.09f,h*.035f,Fade(c,l.weather==Weather::Clear?.45f:.85f));
            DrawEllipse(int((x+.035f)*w),int((y-.02f)*h),w*.05f,h*.04f,Fade(c,l.weather==Weather::Clear?.45f:.85f));
        }
    }
    if (l.weather==Weather::Rain || l.weather==Weather::Snow) {
        bool snow=l.weather==Weather::Snow;
        for (int i=0;i<120;i++) {
            float x=std::fmod(i*.618034f+l.a[i%24]+(snow?.008f:.035f)*t,1.f);
            float y=std::fmod(i*.414214f+l.a[(i+7)%24]+(snow?.12f:.85f)*t,1.f);
            if (snow) DrawCircle(int(x*w),int(y*h),std::max(2.f,h*.003f),Fade(WHITE,.85f));
            else DrawLineEx({x*w,y*h},{x*w-h*.008f,y*h-h*.035f},std::max(1.f,h*.0015f),Fade(C(95,151,192),.65f));
        }
    }
    if (l.weather==Weather::Fog) {
        for(int i=0;i<5;i++) DrawEllipse(int(w*(.5f+.12f*sin(t*.2f+i))),int(h*(.45f+i*.12f)),w*.75f,h*.10f,Fade(RAYWHITE,.19f));
    }
}
