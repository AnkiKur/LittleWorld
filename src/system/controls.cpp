#include "system/controls.h"
#include "system/diagnostics.h"
#include "core/config.h"
#include "core/helpers.h"
#include "objects/object.h"
#include "objects/motion.h"
#include "world/landscape.h"
#include "audio/engine.h"
#include "audio/world_audio.h"
#include "raylib.h"
#include <algorithm>

bool Controls::update(float dt,float clock,std::vector<Obj>& objects,Landscape& land,Diagnostics& diag,AudioEngine& mixer,bool audio,float& lastSound) {
        // Hold Escape to exit
        if (IsWindowFocused() && IsKeyDown(KEY_ESCAPE)) {
            if (escapeHoldStart<0) escapeHoldStart=GetTime();
            esc=std::clamp(float((GetTime()-escapeHoldStart)/ExitHoldSeconds),0.f,1.f);
            if (esc>=1.f) return false;
        } else {
            escapeHoldStart=-1;
            esc=0;
        }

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
#ifdef __APPLE__
            if (key==KEY_F1 || key==KEY_H) { helpUntil=GetTime()+5.0; continue; }
#else
            if (key==KEY_F1) { helpUntil=GetTime()+5.0; continue; }
#endif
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
            p=motionPosition(objects.back(),land);
            objects.back().nextCall=callInterval(k,land)*R(.8f,1.4f);
            if (audio&&clock-lastSound>.09f) {
                mixer.play(k,p.x,acousticDepth(land,k,p.y),objects.back().speed);
                lastSound=clock;
            }
        }

    return true;
}

void Controls::draw(int w,int h) const {
        // Three fixed, centered rows of rounded keycaps.
        if (GetTime()<helpUntil) {
            struct HelpItem { const char* key; const char* description; };
            const HelpItem items[]={
#ifdef __APPLE__
                {"Space","New landscape"}, {"Return","Time of day"},
                {"Shift","Season"}, {"Tab","Weather"},
                {"Option","Clear weather"}, {"Control","Clear landscape"},
                {"Delete","Clear objects"}, {"Fn + Delete","Clear all"},
                {"Other keys","Spawn objects"}, {"H / F1","Help"},
                {"Esc","Hold 3 seconds to exit"}
#else
                {"Space","New landscape"}, {"Enter","Time of day"},
                {"Shift","Season"}, {"Tab","Weather"},
                {"Alt","Clear weather"}, {"Ctrl","Clear landscape"},
                {"Backspace","Clear objects"}, {"Delete","Clear all"},
                {"Other button","Spawn objects"}, {"F1","Help"},
                {"Esc","Hold 3 seconds to exit"}
#endif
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
        if (esc>0) DrawRectangle(0,0,w,h,Fade(BLACK,esc));
}
