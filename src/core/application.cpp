#include "raylib.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <array>
#include <cstdio>
#include "system/keyboard_guard.h"
#include "core/application.h"
#ifdef __APPLE__
#include "system/macos_presentation.h"
#endif

#include "core/types.h"
#include "core/config.h"
#include "core/helpers.h"
#include "objects/catalog.h"
#include "objects/art.h"

#include "world/landscape.h"
#include "world/terrain.h"
#include "objects/object.h"
#include "objects/motion.h"

#include "world/background.h"
#include "world/atmosphere.h"
#include "render/scene.h"
#include "render/transition.h"

#include "audio/engine.h"
#include "audio/sounds.h"

#include "audio/world_audio.h"

#include "system/diagnostics.h"
#include "system/controls.h"

namespace {
void drawSplash(double elapsed,float opacity) {
    const int w=GetScreenWidth(), h=GetScreenHeight();
    const float s=std::min(w/960.f,h/540.f), x=w*.5f, y=h*.40f;
    auto tint=[&](Color c){return Fade(c,opacity);};
    auto circle=[&](float dx,float dy,float r,Color c){DrawCircleV({x+dx*s,y+dy*s},r*s,tint(c));};
    BeginDrawing();
    ClearBackground(BLACK);
    circle(0,0,66,Color{117,185,223,255});
    circle(-23,-24,13,Color{248,212,119,255});
    circle(0,24,39,Color{131,186,99,255});
    DrawRectangle(int(x-3*s),int(y+12*s),int(6*s),int(24*s),tint(Color{128,87,55,255}));
    DrawTriangle({x-24*s,y+16*s},{x+24*s,y+16*s},{x,y-27*s},tint(Color{57,127,81,255}));
    circle(-83,-42,3,WHITE); circle(85,-52,5,Color{248,212,119,255});
    circle(88,37,2,WHITE);
    auto text=[&](const char* str,int size,float dy,Color c){
        int font=std::max(1,int(size*s));
        DrawText(str,(w-MeasureText(str,font))/2,int(y+dy*s),font,tint(c));
    };
    text("LittleWorld",54,85,WHITE);
    text("A little world of endless discovery",22,150,LIGHTGRAY);
    const Color colors[]={{232,174,86,255},{133,189,112,255},{118,181,223,255},{180,151,216,255},{220,139,135,255}};
    for(int i=0;i<5;++i) circle((i-2)*19,205+5*std::sin(float(elapsed)*6-i*.8f),4,colors[i]);
    EndDrawing();
}
void drawCredits() {
    const int w=GetScreenWidth(), h=GetScreenHeight();
    const char* lines[]={"LittleWorld", "AnkiKur", "Creator & Project Director",
        "Concept / Game Design / Testing", "ChatGPT", "AI Development Assistant",
        "Software Architecture / Programming / Algorithms", "2026"};
    const int sizes[]={56,36,23,19,36,23,19,18};
    const int offsets[]={0,90,132,161,218,260,289,350};
    float scale=std::min(w/960.f,h/540.f);
    for(int i=0;i<8;++i) {
        int font=std::max(1,int(sizes[i]*scale));
        while(font>1 && MeasureText(lines[i],font)>w-16) --font;
        int y=int((h-368*scale)/2+offsets[i]*scale);
        DrawText(lines[i],(w-MeasureText(lines[i],font))/2,y,font,
                 i==0||i==1||i==4?WHITE:LIGHTGRAY);
    }
}
}

int Application::run() {

    // Window and fullscreen setup
    SetConfigFlags(FLAG_VSYNC_HINT|FLAG_WINDOW_RESIZABLE);
    InitWindow(960, 540, "LittleWorld");
    SetExitKey(KEY_NULL);
#ifdef __APPLE__
    // Avoid exclusive display-mode changes on macOS.
    ToggleBorderlessWindowed();
    MacOSPresentation presentation;
#else
    int mon=GetCurrentMonitor();
    SetWindowSize(GetMonitorWidth(mon), GetMonitorHeight(mon));
    ToggleFullscreen();
#endif
    SetTargetFPS(60);
    HideCursor();
    KeyboardGuard keyboardGuard(GetWindowHandle());

    bool startupCancelled=false;
    auto progress=[&](){
        if(startupCancelled) return;
        BeginDrawing();
        ClearBackground(BLACK);
        EndDrawing();
        if(WindowShouldClose()) startupCancelled=true;
    };
    progress();
    // Audio initialization
    Diagnostics diag;
    const double audioStart=GetTime();
    InitAudioDevice();
    bool audio=IsAudioDeviceReady();
    WorldAudio worldAudio;
    AudioEngine mixer;
    if(audio && !mixer.start(progress)) TraceLog(LOG_WARNING,"LittleWorld: audio mixer unavailable");

    if(audio) worldAudio.start([&](){progress(); mixer.update();});
    diag.startup=GetTime()-audioStart;
    if(!startupCancelled && !WindowShouldClose()) {
        drawSplash(0.0,1.f);
        const double splashStart=GetTime();
        while(!WindowShouldClose()) {
            const double elapsed=GetTime()-splashStart;
            const float opacity=1.f-std::clamp(float((elapsed-2.0)/.5),0.f,1.f);
            drawSplash(elapsed,opacity);
            mixer.update();
            if(elapsed>=2.5) break;
        }
    }
    if(WindowShouldClose()) startupCancelled=true;
    while(GetKeyPressed()!=0) {} // discard startup keystrokes
    diag.started=GetTime();

    // Scene state
    std::vector<Obj> objects;
    Landscape land;
    float clock=0, lastSound=-1, lastCall=-1;
    Controls controls;
    SceneTransition sceneTransition;
    bool showCredits=false;
    while (!startupCancelled && !WindowShouldClose()) {

        // Frame timing and screen dimensions
        diag.record(GetFrameTime()*1000.f);
        float dt=std::min(GetFrameTime(), .1f);
        clock+=dt;
        int w=GetScreenWidth(), h=GetScreenHeight();

        if (!controls.update(dt,clock,objects,land,diag,mixer,audio,lastSound)) {
            BeginDrawing();
            ClearBackground(BLACK);
            EndDrawing();
            showCredits=true;
            break;
        }

        const double audioBegin=GetTime();
        worldAudio.update(mixer,land);
        // Sparse autonomous calls, using the current position rather than spawn position.
        for(auto& o:objects) {
            const float interval=callInterval(o.kind,land);
            if(interval<=0 || o.age>=o.life-.35f || o.age<o.nextCall) continue;
            o.nextCall=o.age+interval*R(.8f,1.5f);
            if(audio && clock-lastCall>.65f && clock-lastSound>.25f &&
                objectWeight(o.kind,land)>0) {
                Vector2 p=motionPosition(o,land);
                mixer.play(o.kind,p.x,acousticDepth(land,o.kind,p.y),o.speed,true);
                lastCall=clock;
            }
        }
        mixer.update();
        diag.audio=GetTime()-audioBegin;

        // Object lifetime update
        updateObjects(objects,dt);

        // Render background and objects
        const double bgBegin=GetTime();
        sceneTransition.prepare(land,w,h,clock,dt);
        BeginDrawing();
        sceneTransition.draw(land,w,h,clock);
        diag.background=GetTime()-bgBegin;
        const double objectsBegin=GetTime();
        drawObjects(objects,land,w,h,clock);
        diag.objects=GetTime()-objectsBegin;
        diag.draw(w,h,land,objects.size(),mixer,worldAudio);
        controls.draw(w,h);
        EndDrawing();
    }

    // Release audio resources
    if (audio) {
        mixer.stop();
        CloseAudioDevice();
    }
    sceneTransition.release();
    if(showCredits && !WindowShouldClose()) {
        SetTargetFPS(60);
        BeginDrawing();
        ClearBackground(BLACK);
        drawCredits();
        EndDrawing();
        const double start=GetTime();
        while(!WindowShouldClose() && GetTime()-start<2.0) {
            BeginDrawing();
            ClearBackground(BLACK);
            drawCredits();
            EndDrawing();
        }
    }
    keyboardGuard.release();
#ifdef __APPLE__
    presentation.restore();
#endif
    CloseWindow();
    return 0;
}
