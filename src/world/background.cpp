#include "world/background.h"
#include "world/environment.h"
#include "world/terrain.h"
#include "core/helpers.h"
#include <algorithm>
#include <cmath>

// New scenes use normalized coordinates and stable random parameters.
// Return true when the entire scene has been drawn.
static bool extendedBackground(const Landscape& l, int w, int h, float t) {
    auto rect=[&](float x,float y,float a,float b,Color c) {
        DrawRectangleRec({x*w,y*h,a*w,b*h},c);
    };
    auto ellipse=[&](float x,float y,float a,float b,Color c) {
        DrawEllipse(int(x*w),int(y*h),a*w,b*h,c);
    };
    auto line=[&](float x,float y,float a,float b,float thick,Color c) {
        DrawLineEx({x*w,y*h},{a*w,b*h},thick*h,c);
    };
    auto tri=[&](float x,float y,float a,float b,float u,float v,Color c) {
        Vector2 A{x*w,y*h}, B{a*w,b*h}, D{u*w,v*h};
        if ((B.x-A.x)*(D.y-A.y)-(B.y-A.y)*(D.x-A.x)>0) std::swap(B,D);
        DrawTriangle(A,B,D,c);
    };
    auto tree=[&](float x,float y,float size) {
        rect(x-size*.08f,y-size*.65f,size*.16f,size*.65f,C(135,99,68));
        if (l.season==Season::Winter) {
            line(x,y-size*.45f,x-size*.32f,y-size*.95f,.006f,BROWN);
            line(x,y-size*.55f,x+size*.32f,y-size*.95f,.006f,BROWN);
            line(x,y-size*.65f,x,y-size*1.25f,.006f,BROWN);
        } else ellipse(x+size*.12f*windSway(l,t,x),y-size*.75f,size*.48f,size*.55f,leafColor(l,C(69,145,78)));
    };
    switch (l.type) {
        case LandscapeType::Village:
            rect(0,.62f,1,.38f,groundColor(l,C(151,192,109)));
            tri(.43f,.64f,.55f,.64f,.72f,1,C(219,192,150));
            tri(.43f,.64f,.72f,1,.25f,1,C(219,192,150));
            for (int i=0;i<5;i++) {
                float x=.04f+i*.19f, y=.57f+l.a[i]*.06f;
                tree(x+.15f,y+.08f,.09f);
                rect(x,y,.13f,.19f,C(232,190+int(l.a[i+5]*35),139));
                tri(x-.015f,y,x+.145f,y,x+.065f,y-.12f,C(167,82,63));
                rect(x+.025f,y+.045f,.035f,.055f,windowColor(l,i,0));
                rect(x+.085f,y+.09f,.03f,.10f,BROWN);
            }
            for (int i=0;i<22;i++) if(i<8||i>14) rect(i*.046f,.81f,.009f,.09f,BEIGE);
            rect(0,.84f,.35f,.012f,BEIGE); rect(.69f,.84f,.31f,.012f,BEIGE);
            return true;
        case LandscapeType::City:
            rect(0,.72f,1,.28f,C(112,122,133));
            rect(0,.775f,1,.035f,groundColor(l,C(132,188,100)));
            for (int i=0;i<9;i++) {
                float x=i/9.f+.008f, y=.16f+.33f*l.a[i];
                rect(x,y,.095f,.72f-y,C(145+int(55*l.a[i+9]),155,178));
                for(int j=0;j<2;j++) for(float yy=y+.035f;yy<.66f;yy+=.075f)
                    rect(x+.016f+j*.042f,yy,.025f,.038f,windowColor(l,i,j+2*int((yy-y)/.075f)));
            }
            rect(0,.72f,1,.055f,groundColor(l,C(206,202,192)));
            for(int i=0;i<5;i++) tree(.10f+i*.20f,.80f,.065f);
            for(int i=0;i<12;i++) rect(i/12.f,.88f,.045f,.009f,WHITE);
            for(int i=0;i<6;i++) {
                float x=.045f+i*.18f;
                line(x,.78f,x,.61f,.004f,DARKGRAY);
                line(x,.61f,x+.022f,.61f,.004f,DARKGRAY);
                if(l.daytime==Daytime::Night || l.daytime==Daytime::Evening) {
                    ellipse(x+.022f,.62f,.026f,.035f,Fade(C(255,216,110),.16f));
                    ellipse(x+.022f,.61f,.009f,.006f,C(255,229,150));
                } else ellipse(x+.022f,.61f,.009f,.006f,GRAY);
            }
            return true;
        case LandscapeType::Swamp:
            rect(0,LakeGround,1,1-LakeGround,groundColor(l,C(143,161,100)));
            ellipse(LakeX,LakeY,LakeRX,LakeRY,l.season==Season::Winter?C(188,219,231):C(105,158,148));
            if (l.season!=Season::Winter) for(int i=0;i<12;i++) {
                float y=LakeWaterFar+(LakeWaterNear-LakeWaterFar)*l.a[i+12]+.003f*sin(t+i);
                float x=LakeX+lakeEdge(y)*.78f*(2*l.a[i]-1)+.006f*sin(t*.9f+i);
                ellipse(x,y,.026f,.012f,C(71,133,76));
                if(i%3==0) ellipse(x,y-.01f,.009f,.012f,PINK);
            }
            for(int i=0;i<12;i++) {
                float x=i/11.f, y=.88f+.07f*l.a[i], a=x+.009f*windSway(l,t,x);
                line(x,y,a,y-.12f,.004f,DARKGREEN);
                ellipse(a,y-.13f,.006f,.025f,BROWN);
            }
            return true;
        case LandscapeType::WheatField:
            rect(0,OpenGroundHorizon,1,1-OpenGroundHorizon,groundColor(l,C(218,184,92)));
            for(int i=0;i<13;i++) line(.5f+(i-6)*.035f,OpenGroundHorizon+.01f,(i-1)/10.f,1,.008f,C(187,151,66));
            if (l.season!=Season::Winter && l.season!=Season::Autumn) for(int i=0;i<24;i++) {
                float x=(i+.5f)/24.f, y=.83f+.15f*l.a[i], a=x+.012f*windSway(l,t,x);
                line(x,y,a,y-.13f,.003f,C(158,126,49));
                ellipse(a,y-.14f,.008f,.035f,l.season==Season::Spring?C(130,178,78):C(250,214,119));
            }
            return true;
        case LandscapeType::River:
            rect(0,.52f,1,.48f,groundColor(l,C(128,184,103)));
            // Connected trapezoids form a winding river.
            for(int i=0;i<16;i++) {
                float y=.52f+i*.03f, z=y+.03f;
                float x=.5f+.13f*sin(i*.36f+l.a[0]), a=.5f+.13f*sin((i+1)*.36f+l.a[0]);
                float b=.045f+i*.009f, c=b+.009f;
                tri(x-b,y,x+b,y,a+c,z,l.season==Season::Winter?C(188,219,231):C(80,169,208));
                tri(x-b,y,a+c,z,a-c,z,l.season==Season::Winter?C(188,219,231):C(80,169,208));
            }
            if(l.season!=Season::Winter) for(int i=0;i<12;i++) {
                float u=std::fmod(l.a[i]+t*.035f,1.f), y=.55f+.42f*u;
                float k=(y-.52f)/.03f, x=.5f+.13f*sin(k*.36f+l.a[0]);
                ellipse(x,y,.012f+.025f*u,.002f,Fade(RAYWHITE,.18f+.22f*sin(u*3.14159f)));
            }
            for(int i=0;i<6;i++) tree(i%2?.83f:.13f,.59f+i*.06f,.075f+l.a[i]*.035f);
            return true;
        case LandscapeType::Desert:
            rect(0,OpenGroundHorizon,1,1-OpenGroundHorizon,C(229,192,125));
            ellipse(.18f,.72f,.55f,.22f,C(238,205,145));
            ellipse(.83f,.93f,.58f,.26f,C(211,165,99));
            for(int i=0;i<4;i++) {
                float x=.12f+i*.24f, y=.79f+.14f*l.a[i];
                line(x,y,x,y-.22f,.024f,C(76,139,84));
                line(x,y-.08f,x-.035f,y-.12f,.017f,C(76,139,84));
                line(x-.035f,y-.12f,x-.035f,y-.17f,.017f,C(76,139,84));
                line(x,y-.12f,x+.035f,y-.16f,.017f,C(76,139,84));
                line(x+.035f,y-.16f,x+.035f,y-.20f,.017f,C(76,139,84));
            }
            return true;
        case LandscapeType::Jungle:
            rect(0,.55f,1,.45f,C(89,151,80));
            for(int i=0;i<9;i++) {
                float x=(i+.5f)/9.f, y=.68f+.24f*l.a[i], top=y-.38f-.12f*l.a[i+9];
                line(x,y,x+.025f,top,.025f,C(133,103,65));
                for(int j=-2;j<=2;j++) {
                    float a=x+.025f+j*.045f+.018f*windSway(l,t,x), b=top+.045f*std::abs(j);
                    line(x+.025f,top,a,b,.032f,C(42,122,65));
                    ellipse(a,b,.035f,.023f,C(51,143,72));
                }
            }
            return true;
        case LandscapeType::Space:
            ClearBackground(C(27,35,64));
            for(int i=0;i<24;i++) {
                float x=l.a[i], y=l.a[(i+7)%24];
                DrawCircle(int(x*w),int(y*h),h*(.002f+.001f*sin(t*2+i)),RAYWHITE);
            }
            DrawCircle(int(w*.25f),int(h*.38f),h*.15f,C(104,158,208));
            DrawCircle(int(w*.72f),int(h*.30f),h*.095f,C(218,174,116));
            DrawEllipseLines(int(w*.72f),int(h*.30f),h*.17f,h*.045f,C(244,217,165));
            return true;
        default:
            return false;
    }
}

// Landscape rendering
void background(const Landscape& l, int w, int h, float t) {
    ClearBackground(l.type==LandscapeType::Empty?C(250, 246, 233):skyColor(l));
    if (l.type==LandscapeType::Empty)return;
    if (l.daytime==Daytime::Night) {
        DrawCircle(int(w*.8f),int(h*.15f),h*.045f,C(244,242,209));
        for (int i=0;i<24;i++) DrawCircle(int(w*l.a[i]),int(h*.12f+.25f*h*l.a[(i+7)%24]),std::max(1.f,h*.0018f),Fade(RAYWHITE,.65f+.3f*sin(t*1.7f+i)));
    } else DrawCircle(int(w*(.15+.7*l.a[0])),int(h*(l.daytime==Daytime::Day?.17f:.30f)),h*.065f,C(255,220,104));
    if (extendedBackground(l,w,h,t)) return;
    if (l.type==LandscapeType::Coast) {
        DrawRectangle(0, h*SeaHorizon, w, h*(1-SeaHorizon), C(71, 174, 202));
        DrawRectangle(0, h*BeachHorizon, w, h*(1-BeachHorizon), groundColor(l,C(238, 211, 154)));
        for (int i=0;i<18;i++) {
            float x=std::fmod(l.a[i]+t*.018f,1.f), y=SeaHorizon+.025f+(BeachHorizon-SeaHorizon-.05f)*std::fmod(l.a[(i+7)%24]+t*.045f,1.f);
            DrawEllipse(int(w*x),int(h*y),w*(.025f+.02f*l.a[i]),std::max(1.f,h*.002f),Fade(WHITE,.35f+.2f*sin(t*1.5f+i)));
        }
        DrawRectangle(0,int(h*(BeachHorizon-.005f+.003f*sin(t*1.8f))),w,std::max(1,int(h*.004f)),Fade(WHITE,.55f));
        return;
    }
    if (l.type==LandscapeType::Mountains) {
        for (int i=0;i<5;i++) {
            float x=w*i/4.f, top=h*(.16+.2*l.a[i]);
            DrawTriangle({x-w*.25f, h*.8f}, {x+w*.25f, h*.8f}, {x, top}, C(116, 143, 166));
            DrawTriangle({x-w*.07f, top+h*.16f}, {x+w*.07f, top+h*.16f}, {x, top}, RAYWHITE);
        }
    }
    Color land=groundColor(l,C(132,188,100));
    DrawRectangle(0, h*OpenGroundHorizon, w, h*(1-OpenGroundHorizon), land);
    for (int i=0;i<6;i++)DrawEllipse(w*i/5.f, h*OpenGroundHorizon, w*.19, h*(.035+.035*l.a[i]), land);
    if (l.type==LandscapeType::Forest||l.type==LandscapeType::WinterForest) {
        for (int i=0;i<12;i++) {
            float x=w*l.a[i], y=h*(.46+.25*l.a[i+12]), s=h*(.07+.06*l.a[i]);
            DrawRectangle(x-s*.1, y-s*.1, s*.2, s*.8, BROWN);
            float sway=s*.13f*windSway(l,t,x/w);
            DrawTriangle({x-s, y}, {x+s, y}, {x+sway, y-s*1.7f}, leafColor(l,C(55, 128, 86)));
            if (l.season==Season::Winter)DrawTriangle({x-s*.5f, y-s*.85f}, {x+s*.5f, y-s*.85f}, {x+sway, y-s*1.7f}, WHITE);
        }
    }
    if (l.type==LandscapeType::Meadow && l.season!=Season::Winter)for (int i=0;i<24;i++) {
        float x=w*l.a[i], y=h*(.72+.25*l.a[(i+7)%24]);
        float stem=h*.018f, dx=stem*.4f*windSway(l,t,x/w);
        DrawLineEx({x,y},{x+dx,y-stem},std::max(1.f,h*.002f),DARKGREEN);
        DrawCircle(int(x+dx),int(y-stem),std::max(2.f,h*.006f),i%2?PINK:YELLOW);
    }
}
