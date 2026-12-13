#include "raylib.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <array>
#include <cstdio>
#include "system/keyboard_guard.h"
#include "core/application.h"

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

int Application::run() {

    // Window and fullscreen setup
    SetConfigFlags(FLAG_VSYNC_HINT|FLAG_WINDOW_RESIZABLE);
    InitWindow(960, 540, "LittleWorld");
    SetExitKey(KEY_NULL);
#ifdef __APPLE__
    // Avoid exclusive display-mode changes on macOS.
    ToggleBorderlessWindowed();
#else
    int mon=GetCurrentMonitor();
    SetWindowSize(GetMonitorWidth(mon), GetMonitorHeight(mon));
    ToggleFullscreen();
#endif
    SetTargetFPS(60);
    HideCursor();
    KeyboardGuard keyboardGuard(GetWindowHandle());

    // Audio initialization
    Diagnostics diag;
    const double audioStart=GetTime();
    InitAudioDevice();
    bool audio=IsAudioDeviceReady();
    WorldAudio worldAudio;
    AudioEngine mixer;
    if(audio && !mixer.start()) TraceLog(LOG_WARNING,"LittleWorld: audio mixer unavailable");

    if(audio) worldAudio.start();
    diag.startup=GetTime()-audioStart;
    diag.started=GetTime();

    // Scene state
    std::vector<Obj> objects;
    Landscape land;
    float clock=0, lastSound=-1, lastCall=-1;
    Controls controls;
    SceneTransition sceneTransition;
    while (!WindowShouldClose()) {

        // Frame timing and screen dimensions
        diag.record(GetFrameTime()*1000.f);
        float dt=std::min(GetFrameTime(), .1f);
        clock+=dt;
        int w=GetScreenWidth(), h=GetScreenHeight();

        if (!controls.update(dt,clock,objects,land,diag,mixer,audio,lastSound)) {
            BeginDrawing();
            ClearBackground(BLACK);
            EndDrawing();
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

    keyboardGuard.release();

    // Release audio resources
    if (audio) {
        mixer.stop();
        CloseAudioDevice();
    }
    sceneTransition.release();
    CloseWindow();
    return 0;
}
