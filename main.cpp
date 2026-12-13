#include "raylib.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <array>
#include <cstdio>
#include "keyboard_guard.h"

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

// Main-thread timings: GPU execution and presentation are not isolated here.
struct Diagnostics {
    bool visible=false, unlimited=false;
    std::array<float,240> frames{};
    size_t cursor=0,count=0;
    double audio=0,background=0,objects=0,startup=0,started=0;
    void record(float ms) {
        frames[cursor]=ms; cursor=(cursor+1)%frames.size();
        count=std::min(count+1,frames.size());
    }
    void draw(int w,int h,const Landscape& l,size_t objectCount,const AudioEngine& mixer,const WorldAudio& world) const {
        if(!visible || w<320 || h<300) return;
        const char* names[]={"Forest","Meadow","Coast","Mountains","Winter forest","Village","City","Swamp","Wheat field","River","Desert","Jungle","Space"};
        const char* seasons[]={"Spring","Summer","Autumn","Winter"};
        const char* days[]={"Morning","Day","Evening","Night"};
        const char* weather[]={"Clear","Cloudy","Rain","Snow","Fog"};
        int font=std::clamp(h/48,12,22), line=font+5;
        int width=std::min(w-16,540), x=8,y=8;
        int graph=std::min(65,h/10);
        int height=15*line+graph+16;
        while(height>h-16 && font>10) { --font; line=font+5; height=15*line+graph+16; }
        if(height>h-16) return;
        DrawRectangle(x,y,width,height,Fade(BLACK,.90f));
        BeginScissorMode(x,y,width,height);
        x+=10; y+=8;
        char buf[192];
        auto text=[&](const char* v,Color c=RAYWHITE){DrawText(v,x,y,font,c); y+=line;};
        text("LITTLEWORLD / DIAGNOSTICS [Hold F2: 5s]",SKYBLUE);
        text(unlimited?"F3: Uncapped (VSync off requested)":"F3: 60 FPS (software limit)",SKYBLUE);
        float sum=0,peak=0; for(size_t i=0;i<count;i++){sum+=frames[i]; peak=std::max(peak,frames[i]);}
        float avg=count?sum/count:0;
        std::snprintf(buf,sizeof(buf),"FPS %.1f | frame %.2f ms | max %.2f",avg>0?1000.f/avg:0,avg,peak); text(buf);
        int gx=x,gy=y,gw=width-20;
        DrawRectangle(gx,gy,gw,graph,Fade(GRAY,.25f));
        float ceiling=std::max(33.34f,peak);
        int target=gy+graph-int(graph*16.667f/ceiling);
        DrawLine(gx,target,gx+gw,target,GRAY);
        for(size_t i=1;i<count;i++) {
            size_t a=(cursor+frames.size()-count+i-1)%frames.size(),b=(a+1)%frames.size();
            DrawLine(gx+int((i-1)*gw/(frames.size()-1)),gy+graph-int(graph*frames[a]/ceiling),
                     gx+int(i*gw/(frames.size()-1)),gy+graph-int(graph*frames[b]/ceiling),GREEN);
        }
        y+=graph+4;
        std::snprintf(buf,sizeof(buf),"Objects: %zu / 100",objectCount); text(buf);
        std::snprintf(buf,sizeof(buf),"Audio: %s | voices %d / %d",mixer.available()?"ON":"OFF",mixer.activeVoices(),AudioEngine::MaxVoices); text(buf);
        std::snprintf(buf,sizeof(buf),"Beds: %d | blocks/frame: %d",mixer.activeBeds(),mixer.blocksLastUpdate); text(buf);
        std::snprintf(buf,sizeof(buf),"Audio CPU/frame: %.3f ms",audio*1000); text(buf);
        double blockMean,blockPeak; int blockCount;
        mixer.blockStats(GetTime(),blockMean,blockPeak,blockCount);
        if(blockCount) std::snprintf(buf,sizeof(buf),"Block avg/max: %.3f / %.3f ms (%d)",blockMean,blockPeak,blockCount);
        else std::snprintf(buf,sizeof(buf),"Block avg/max: n/a (4s)");
        text(buf);
        std::snprintf(buf,sizeof(buf),"Background CPU: %.3f ms",background*1000); text(buf);
        std::snprintf(buf,sizeof(buf),"Objects CPU: %.3f ms",objects*1000); text(buf);
        std::snprintf(buf,sizeof(buf),"PCM allocation: %.1f MiB",(mixer.pcmBytes()+world.pcmBytes())/1048576.0); text(buf);
        std::snprintf(buf,sizeof(buf),"Audio startup: %.2f s | %dx%d",startup,w,h); text(buf);
        int id=static_cast<int>(l.type);
        std::snprintf(buf,sizeof(buf),"Landscape: %s",id>=0&&id<LANDSCAPE_COUNT?names[id]:"Empty"); text(buf);
        std::snprintf(buf,sizeof(buf),"%s / %s / %s",seasons[int(l.season)],days[int(l.daytime)],weather[int(l.weather)]); text(buf);
        auto seconds=static_cast<unsigned long long>(std::max(0.0,GetTime()-started));
        std::snprintf(buf,sizeof(buf),"Session: %02llu:%02llu:%02llu",seconds/3600,seconds/60%60,seconds%60); text(buf);
        EndScissorMode();
    }
};

int main() {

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
    float esc=0, clock=0, lastSound=-1, lastCall=-1;
    double helpUntil=0;
    double diagnosticHoldStart=-1;
    bool diagnosticHoldConsumed=false;
    SceneTransition sceneTransition;
    while (!WindowShouldClose()) {

        // Frame timing and screen dimensions
        diag.record(GetFrameTime()*1000.f);
        float dt=std::min(GetFrameTime(), .1f);
        clock+=dt;
        int w=GetScreenWidth(), h=GetScreenHeight();

        // Hold Escape to exit
        if (IsKeyDown(KEY_ESCAPE)) {
            esc+=dt;
            if (esc>=5)break;
        }
        else esc=0;

        // Diagnostic mode requires a fresh, uninterrupted five-second hold.
        if (IsWindowFocused() && IsKeyDown(KEY_F2)) {
            if (diagnosticHoldStart<0) diagnosticHoldStart=GetTime();
            if (!diagnosticHoldConsumed && GetTime()-diagnosticHoldStart>=5.0) {
                diagnosticHoldConsumed=true;
                diag.visible=!diag.visible;
                if (!diag.visible && diag.unlimited) {
                    diag.unlimited=false;
                    SetTargetFPS(60);
                }
                diag.cursor=diag.count=0;
            }
        } else {
            diagnosticHoldStart=-1;
            if (!IsKeyDown(KEY_F2)) diagnosticHoldConsumed=false;
        }

        // Keyboard events and object creation
        for (int key=GetKeyPressed();key!=0;key=GetKeyPressed()) {
            if (key==KEY_ESCAPE)continue;
            if (key==KEY_F3) {
                if (!diag.visible) continue;
                diag.unlimited=!diag.unlimited;
                if(diag.unlimited) { ClearWindowState(FLAG_VSYNC_HINT); SetTargetFPS(0); }
                else { SetTargetFPS(60); }
                diag.cursor=diag.count=0;
                continue;
            }
            if (key==KEY_F2) continue;
            if (key==KEY_F1) { helpUntil=GetTime()+5.0; continue; }
            if (key==KEY_DELETE) {
                land.change(LandscapeType::Empty);
                objects.clear();
                continue;
            }
            if (key==KEY_BACKSPACE) {
                fadeObjects(objects);
                continue;
            }
            if (key==KEY_ENTER||key==KEY_KP_ENTER) { land.nextDaytime(); continue; }
            if (key==KEY_LEFT_SHIFT||key==KEY_RIGHT_SHIFT) {
                const auto before=land.season;
                land.nextSeason();
                TraceLog(LOG_INFO,"LittleWorld: Shift key=%d landscape=%d season=%d -> %d",key,
                    static_cast<int>(land.type),static_cast<int>(before),static_cast<int>(land.season));
                reconcileObjects(objects,land,false);
                continue;
            }
            if (key==KEY_TAB) { land.nextWeather(); continue; }
            if (key==KEY_LEFT_ALT||key==KEY_RIGHT_ALT) { land.weather=Weather::Clear; continue; }
            if (key==KEY_SPACE) {
                land.change(static_cast<LandscapeType>(GetRandomValue(0,
                    static_cast<int>(LandscapeType::Count)-1)));
                TraceLog(LOG_INFO,"LittleWorld: landscape=%d season=%d",static_cast<int>(land.type),static_cast<int>(land.season));
                reconcileObjects(objects,land,true);
                continue;
            }
            if (key==KEY_LEFT_CONTROL||key==KEY_RIGHT_CONTROL) {
                reanchorObjects(objects,land);
                land.change(LandscapeType::Empty);
                continue;
            }
            int k=chooseObject(land);
            if(k<0) continue;
            Vector2 p=spawnPosition(k,land);
            addObject(objects,k,p);
            objects.back().nextCall=callInterval(k,land)*R(.8f,1.4f);
            if (audio&&clock-lastSound>.09f) {
                mixer.play(k,p.x,acousticDepth(land,k,p.y),objects.back().speed);
                lastSound=clock;
            }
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
        // Three fixed, centered rows of rounded keycaps.
        if (GetTime()<helpUntil) {
            struct HelpItem { const char* key; const char* description; };
            const HelpItem items[]={
                {"Space","New landscape"}, {"Enter","Time of day"},
                {"Shift","Season"}, {"Tab","Weather"},
                {"Alt","Clear weather"}, {"Ctrl","Clear landscape"},
                {"Backspace","Clear objects"}, {"Delete","Clear all"},
                {"Other button","Spawn objects"}, {"F1","Help"},
                {"Esc","Hold 5 seconds to exit"}
            };
            constexpr int starts[]={0,4,8,11};
            int font=std::clamp(h/32,12,36);
            int pad,gap,separator,lineHeight,rowWidth[3],widths[11];
            for (;;) {
                pad=std::max(2,font/4); gap=std::max(3,font/3);
                separator=2*gap+2; lineHeight=font+2*pad+gap;
                for(int r=0;r<3;r++) {
                    rowWidth[r]=0;
                    for(int i=starts[r];i<starts[r+1];i++) {
                        widths[i]=MeasureText(items[i].key,font)+2*pad+gap+
                                  MeasureText(items[i].description,font);
                        rowWidth[r]+=widths[i]+(i>starts[r]?separator:0);
                    }
                }
                if(font<=1 || (std::max({rowWidth[0],rowWidth[1],rowWidth[2]})<=w-24 &&
                               3*lineHeight+2*gap+5<=h)) break;
                --font;
            }
            const Color keyColor={142,218,255,255};
            const Color keyFill={36,59,80,255};
            const Color separatorColor={229,182,92,255};
            const int top=h-5-3*lineHeight-2*gap;
            DrawRectangle(0,top,w,h-5-top,Fade(BLACK,.92f));
            for(int r=0;r<3;r++) {
                int x=(w-rowWidth[r])/2;
                int y=top+gap+r*lineHeight;
                for(int i=starts[r];i<starts[r+1];i++) {
                    if(i>starts[r]) {
                        DrawRectangle(x+gap,y+pad,2,font,separatorColor);
                        x+=separator;
                    }
                    int kw=MeasureText(items[i].key,font)+2*pad;
                    int kh=font+2*pad;
                    DrawRectangleRounded({float(x),float(y),float(kw),float(kh)},.35f,8,keyColor);
                    DrawRectangleRounded({float(x+1),float(y+1),float(kw-2),float(kh-2)},.35f,8,keyFill);
                    DrawText(items[i].key,x+pad,y+pad,font,keyColor);
                    DrawText(items[i].description,x+kw+gap,y+pad,font,WHITE);
                    x+=widths[i];
                }
            }
        }
        if (esc>0)DrawRectangle(0, h-StatusHeight, w*esc/5, StatusHeight, GRAY);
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
}
