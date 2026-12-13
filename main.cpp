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

// Original procedural scores and environmental loops. No external assets.
class WorldAudio {
    using Clip=AudioEngine::Clip;
    static constexpr int Rate=AudioEngine::Rate;
    static constexpr float Tau=6.28318530718f;
    static constexpr int MusicRate=Rate/2;
    struct Profile { int root, tempo, timbre; float wind, water, birds, hum; };
    static constexpr Profile profiles[13]={
        {60,76,0,.25f,0,.65f,0}, {65,96,1,.22f,0,.7f,0},
        {62,66,2,.25f,.85f,.18f,0}, {55,60,3,.75f,0,.12f,0},
        {67,64,4,.45f,0,.08f,0}, {60,88,2,.18f,0,.35f,.12f},
        {58,90,5,.12f,0,.08f,.65f}, {57,72,1,.12f,.25f,.5f,0},
        {64,82,2,.55f,0,.25f,0}, {62,72,5,.15f,.7f,.3f,0},
        {57,68,2,.8f,0,0,0}, {65,100,1,.2f,.15f,.9f,0},
        {48,52,3,0,0,0,0}
    };
    std::array<Clip,13> scores, surroundings;
    std::array<Clip,5> weather;
    static float noise(unsigned& s) { s=1664525u*s+1013904223u; return float(s>>8)/8388608.f-1.f; }
    static float hz(int midi) { return 440.f*std::pow(2.f,(midi-69)/12.f); }
    static void note(Clip& c,int start,float duration,int pitch,int timbre,float gain) {
        int n=static_cast<int>(duration*MusicRate); float f=hz(pitch);
        for(int i=0;i<n;i++) {
            float t=i/float(MusicRate),u=i/float(n),p=Tau*f*t;
            float env=std::min(1.f,t/.035f)*std::min(1.f,(1-u)*8.f),v=0;
            switch(timbre) {
                case 0:v=std::sin(p)+.13f*std::sin(2*p);break;
                case 1:v=(std::sin(p)+.25f*std::sin(4*p))*std::exp(-5*u);break;
                case 2:v=(std::sin(p)+.28f*std::sin(2*p)+.12f*std::sin(3*p))*std::exp(-3*u);break;
                case 3:v=(std::sin(p)+.35f*std::sin(p*1.003f))*std::sin(3.14159265f*u);break;
                case 4:v=(std::sin(p)+.24f*std::sin(2.76f*p))*std::exp(-4*u);break;
                default:v=(std::sin(p)+.2f*std::sin(2*p)+.08f*std::sin(4*p))*std::exp(-2*u);break;
            }
            c[(start+i)%c.size()]+=gain*v*env;
        }
    }
    static Clip score(const Profile& p,int id) {
        float beat=60.f/p.tempo;
        size_t n=static_cast<size_t>(32*beat*MusicRate);
        Clip harmony(n,0), melody(n,0), detail(n,0);
        const int roots[3][8]={{0,5,9,7,0,4,5,7},{0,9,5,7,4,9,5,7},{0,5,0,7,9,4,5,7}};
        const int motif[]={0,4,7,9,7,4,2,7,4,9,12,7,2,4,7,2};
        const int* progression=roots[id%3];
        for(int bar=0;bar<8;bar++) {
            int r=progression[bar],third=r==9||r==4?3:4;
            int chord[]={0,third,7};
            for(int interval:chord) note(harmony,int(bar*4*beat*MusicRate),3.9f*beat,p.root+r+interval-12,3,.065f);
            for(int j=0;j<4;j++) {
                int m=chord[(bar+j+id)%3];
                if(j%2==1) m=motif[(bar*2+j+id)%16];
                if((j+bar+id)%5!=0)
                    note(melody,int((bar*4+j)*beat*MusicRate),beat*.88f,p.root+r+m,p.timbre,.16f);
                if(j%2==0)
                    note(detail,int((bar*4+j+.5f)*beat*MusicRate),beat*.65f,p.root+r+chord[(j+bar)%3]+12,(p.timbre+2)%6,.075f);
            }
        }
        Clip c; c.reserve(n*3);
        for(const auto* stem:{&harmony,&melody,&detail}) c.insert(c.end(),stem->begin(),stem->end());
        return c;
    }
    static Clip nature(const Profile& p,int id) {
        Clip c(Rate*8); unsigned seed=12345u+unsigned(id)*7919u; float low=0,mid=0;
        for(size_t i=0;i<c.size();i++) {
            float t=i/float(Rate),n=noise(seed); low+=.008f*(n-low); mid+=.09f*(n-mid);
            float wave=.55f+.45f*std::sin(Tau*t/4.f);
            float bird=0,phase=std::fmod(t+id*.37f,2.f);
            if(phase<.19f) bird=std::sin(Tau*(1150*phase+2200*phase*phase))*std::sin(3.14159265f*phase/.19f);
            if(id==7 && phase<.19f) bird=std::sin(Tau*170*phase)*std::sin(3.14159265f*phase/.19f);
            float hum=std::sin(Tau*55*t)*(.5f+.5f*std::sin(Tau*t/8.f));
            c[i]=p.wind*low*1.8f+p.water*mid*wave*.8f+p.birds*bird*.13f+p.hum*hum*.13f;
        }
        seam(c); return c;
    }
    static void seam(Clip& c) {
        // Fade both ends of noise loops to zero; avoids discontinuities at wrap.
        for(int i=0;i<Rate/50;i++) {float g=i/float(Rate/50);c[i]*=g;c[c.size()-1-i]*=g;}
    }
    static Clip weatherLoop(int w) {
        Clip c(Rate*8); unsigned seed=98765u+unsigned(w); float low=0,mid=0;
        for(size_t i=0;i<c.size();i++) {
            float n=noise(seed),t=i/float(Rate);low+=.005f*(n-low);mid+=.15f*(n-mid);
            switch(w) {
                case 1:c[i]=low*1.4f;break;
                case 2:c[i]=.25f*n+.65f*mid;break;
                case 3:c[i]=low*.8f*(.6f+.4f*std::sin(Tau*t/4));break;
                case 4:c[i]=low*.45f;break;
            }
        }
        seam(c);return c;
    }
public:
    void start() {
        for(int i=0;i<13;i++) {scores[i]=score(profiles[i],i);if(i!=12) surroundings[i]=nature(profiles[i],i);}
        for(int i=1;i<5;i++) weather[i]=weatherLoop(i);
    }
    size_t pcmBytes() const {
        size_t n=0; for(const auto& c:scores) n+=c.capacity()*sizeof(float);
        for(const auto& c:surroundings) n+=c.capacity()*sizeof(float);
        for(const auto& c:weather) n+=c.capacity()*sizeof(float);
        return n;
    }
    void update(AudioEngine& mixer,const Landscape& l) {
        int id=static_cast<int>(l.type),w=static_cast<int>(l.weather);
        bool valid=id>=0 && id<13, air=valid && id!=12;
        mixer.setBed(AudioEngine::Music,valid?&scores[id]:nullptr);
        mixer.setBed(AudioEngine::Ambience,air?&surroundings[id]:nullptr);
        mixer.setBed(AudioEngine::WeatherLayer,air&&w>0&&w<5?&weather[w]:nullptr);
        const float dayGain[]={.85f,1.f,.72f,.42f};
        const float seasonGain[]={1.f,1.f,.85f,.72f};
        float d=air?dayGain[static_cast<int>(l.daytime)]:1.f;
        float s=air?seasonGain[static_cast<int>(l.season)]:1.f;
        const int day=air?static_cast<int>(l.daytime):1;
        const int season=air?static_cast<int>(l.season):1;
        const float speeds[]={.90f,1.f,.80f,.60f};
        const float melodies[]={.85f,1.f,.65f,.24f};
        const float details[]={.55f,1.f,.35f,.08f};
        const float seasonalDetail[]={.85f,1.f,.55f,.30f};
        mixer.setArrangement(speeds[day],1.f,melodies[day],details[day]*seasonalDetail[season]);
        mixer.setGain(AudioEngine::Music,.22f*d*s*(w==2?.72f:w==4?.8f:1.f));
        mixer.setGain(AudioEngine::Ambience,.18f*(.45f+.55f*d)*s);
        mixer.setGain(AudioEngine::WeatherLayer,w==2?.24f:.12f);
        // Artistic weather coloration, not a physical atmospheric simulation.
        const float musicHz[]={18000,9500,4200,3000,2400};
        const float ambienceHz[]={18000,12000,6500,3800,2800};
        const float weatherHz[]={18000,14000,12000,6500,5000};
        const float roomWet[]={.09f,.025f,.035f,.19f,.08f,.055f,.14f,.045f,.025f,.04f,.025f,.11f,0};
        const float roomDecay[]={.32f,.18f,.22f,.58f,.30f,.24f,.45f,.24f,.18f,.22f,.18f,.38f,0};
        mixer.setAcoustics(air?musicHz[w]:18000.f,air?ambienceHz[w]:18000.f,
            air?weatherHz[w]:18000.f,air?roomWet[id]:0.f,air?roomDecay[id]:0.f);
    }
};

// Application initialization and main loop
// Match acoustic distance to the same depth mapping used by rendering.
static float acousticDepth(const Landscape& l,int k,float y) {
    if(l.type==LandscapeType::Empty || l.type==LandscapeType::Space) return 1.f;
    auto zone=catalog[k].zone;
    float scale=perspective(l,zone,y);
    return std::clamp(zone==SZ::Air?(scale-.85f)/.25f:(scale-.72f)/.55f,0.f,1.f);
}
static float callInterval(int k,const Landscape& l) {
    float base=soundProfiles[k].repeat;
    if(l.type==LandscapeType::Empty || l.type==LandscapeType::Space) return base;
    bool night=l.daytime==Daytime::Night;
    if(k==28 || k==30 || k==24) return base*(night?.60f:1.35f);
    if(catalog[k].category==OC::Insect || soundProfiles[k].family==SoundFamily::Bird)
        return base*(night?2.8f:l.daytime==Daytime::Morning?.75f:1.f);
    return base;
}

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
