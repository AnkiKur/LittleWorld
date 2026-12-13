#include "raylib.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <array>

// Object state and shared helpers
struct Obj {
    int kind;
    float x, y, size, age, life, phase;
};
static float R(float a, float b) {
    return a+(b-a)*GetRandomValue(0, 10000)/10000.f;
}
static Color C(int r, int g, int b) {
    return Color{(unsigned char)r, (unsigned char)g, (unsigned char)b, 255};
}

// Object artwork (20 kinds)
static void art(int k, float x, float y, float s, float alpha, float t) {
    auto e=[&](float a, float b, float w, float h, Color c) {
        DrawEllipse((int)(x+a*s), (int)(y+b*s), w*s, h*s, Fade(c, alpha));
    };
    auto tri=[&](float a, float b, float c, float d, float f, float g, Color col) {
        Vector2 A{x+a*s, y+b*s}, B{x+c*s, y+d*s}, D{x+f*s, y+g*s};
        if ((B.x-A.x)*(D.y-A.y)-(B.y-A.y)*(D.x-A.x)>0)std::swap(B, D);
        DrawTriangle(A, B, D, Fade(col, alpha));
    };
    auto line=[&](float a, float b, float c, float d, float w, Color col) {
        DrawLineEx({x+a*s, y+b*s}, {x+c*s, y+d*s}, w*s, Fade(col, alpha));
    };
    auto eyes=[&](float a, float b) {
        e(-a, b, .055, .07, BLACK);
        e(a, b, .055, .07, BLACK);
    };
    Color brown=C(174, 112, 65), pink=C(245, 143, 161), green=C(81, 167, 76), orange=C(248, 145, 45), yellow=C(255, 209, 66), gray=C(151, 168, 184);
    switch (k) {
        // Bear
        case 0:
            e(-.45, -.48, .28, .28, brown);
            e(.45, -.48, .28, .28, brown);
            e(0, 0, .7, .65, brown);
            e(0, .25, .32, .23, BEIGE);
            eyes(.25, -.1);
            e(0, .16, .12, .08, BLACK);
            break;

        // Rabbit
        case 1:
            e(-.27, -.8, .15, .55, gray);
            e(.27, -.8, .15, .55, gray);
            e(-.27, -.8, .07, .38, pink);
            e(.27, -.8, .07, .38, pink);
            e(0, 0, .58, .55, gray);
            eyes(.2, -.08);
            e(0, .14, .09, .07, pink);
            break;

        // Cat
        case 2:
            tri(-.65, -.2, -.58, -.85, -.12, -.45, orange);
            tri(.65, -.2, .58, -.85, .12, -.45, orange);
            e(0, 0, .65, .55, orange);
            eyes(.24, -.08);
            e(0, .15, .09, .06, pink);
            for (int i=-1;i<=1;i++) {
                line(-.15, .2, -.8, .2+i*.13, .025, DARKBROWN);
                line(.15, .2, .8, .2+i*.13, .025, DARKBROWN);
            }
            break;

        // Dog
        case 3:
            e(-.56, -.1, .24, .55, brown);
            e(.56, -.1, .24, .55, brown);
            e(0, 0, .55, .57, BEIGE);
            eyes(.2, -.12);
            e(0, .2, .25, .18, WHITE);
            e(0, .12, .12, .08, BLACK);
            break;

        // Elephant
        case 4:
            e(-.55, 0, .43, .52, gray);
            e(.55, 0, .43, .52, gray);
            e(0, 0, .53, .58, gray);
            line(0, .2, .13, .8, .25, gray);
            line(.13, .8, .35, .72, .23, gray);
            eyes(.22, -.13);
            break;

        // Pig
        case 5:
            e(-.4, -.42, .22, .22, pink);
            e(.4, -.42, .22, .22, pink);
            e(0, 0, .65, .57, pink);
            eyes(.23, -.15);
            e(0, .23, .32, .22, C(234, 111, 137));
            e(-.1, .23, .05, .07, DARKBROWN);
            e(.1, .23, .05, .07, DARKBROWN);
            break;

        // Cow
        case 6:
            e(0, 0, .65, .58, WHITE);
            e(-.3, -.25, .25, .2, BLACK);
            e(.5, .2, .15, .22, BLACK);
            tri(-.55, -.4, -.7, -.85, -.2, -.45, BEIGE);
            tri(.55, -.4, .7, -.85, .2, -.45, BEIGE);
            eyes(.23, -.1);
            e(0, .25, .42, .23, pink);
            break;

        // Duck
        case 7:
            e(-.1, .15, .68, .45, yellow);
            e(.35, -.28, .38, .38, yellow);
            tri(.62, -.3, 1, -.16, .62, -.05, orange);
            e(.43, -.35, .055, .065, BLACK);
            e(-.25, .12, .3, .2, orange);
            break;

        // Fish
        case 8:
            e(0, 0, .65, .4, C(65, 172, 221));
            tri(.48, 0, 1, -.4+sin(t*7)*.12, 1, .4+sin(t*7)*.12, C(48, 132, 195));
            e(-.38, -.1, .08, .08, BLACK);
            break;

        // Butterfly
        case 9: {
            float w=.48+.16*sin(t*9);
            e(-.38, -.25, w, .43, pink);
            e(.38, -.25, w, .43, yellow);
            e(-.35, .3, w*.8, .32, SKYBLUE);
            e(.35, .3, w*.8, .32, PURPLE);
            e(0, 0, .09, .65, DARKBROWN);
            break;
        }

        // Apple
        case 10:
            e(-.25, 0, .45, .57, RED);
            e(.25, 0, .45, .57, C(235, 65, 58));
            line(0, -.45, .1, -.82, .09, brown);
            e(.3, -.7, .25, .12, green);
            break;

        // Orange
        case 11:
            e(0, 0, .61, .62, orange);
            e(-.2, -.2, .08, .08, yellow);
            e(.1, -.7, .26, .12, green);
            break;

        // Banana
        case 12:
            for (int i=0;i<5;i++)e(-.65+i*.32, .15-.1*i*i/4, .24, .28, yellow);
            line(-.78, .05, -.86, -.15, .1, brown);
            break;

        // Pear
        case 13:
            e(0, .22, .54, .48, green);
            e(0, -.25, .32, .43, green);
            line(0, -.55, .12, -.8, .08, brown);
            break;

        // Grapes
        case 14:
            for (int i=0;i<3;i++)for (int j=0;j<3-i;j++)e((j-(2-i)/2.f)*.38, -.35+i*.36, .24, .24, PURPLE);
            line(0, -.5, .15, -.85, .08, green);
            break;

        // Carrot
        case 15:
            tri(-.42, -.45, .42, -.45, 0, .95, orange);
            for (int i=-1;i<=1;i++)line(0, -.4, i*.35, -.95, .13, green);
            line(-.25, -.1, -.03, -.05, .05, BROWN);
            break;

        // Tomato
        case 16:
            e(0, 0, .65, .56, RED);
            for (int i=-1;i<=1;i++)tri(0, -.42, i*.4, -.65, i*.2, -.2, green);
            break;

        // Broccoli
        case 17:
            e(0, .1, .18, .72, green);
            for (int i=-1;i<=1;i++)e(i*.33, -.43, .34, .33, C(49, 135, 63));
            break;

        // Pumpkin
        case 18:
            e(-.32, 0, .34, .58, orange);
            e(.32, 0, .34, .58, orange);
            e(0, 0, .36, .63, C(255, 166, 45));
            line(0, -.55, .1, -.82, .13, green);
            break;

        // Eggplant
        case 19:
            e(0, 0, .45, .72, PURPLE);
            tri(-.35, -.5, .35, -.5, 0, -.85, green);
            break;
    }
}

// Landscape state and randomization
struct Landscape {
    int type=-1;
    std::array<float, 24> a{};
    void change(int n) {
        type=n;
        for (auto &v:a)v=R(0, 1);
    }
};

// Landscape rendering
static void background(const Landscape& l, int w, int h, float t) {
    ClearBackground(l.type<0?C(250, 246, 233):C(174, 219, 241));
    if (l.type<0)return;
    DrawCircle((int)(w*(.15+.7*l.a[0])), (int)(h*.17), h*.065, C(255, 220, 104));
    if (l.type==2) {
        DrawRectangle(0, h*.48, w, h*.52, C(71, 174, 202));
        DrawRectangle(0, h*.76, w, h*.24, C(238, 211, 154));
        for (int i=0;i<12;i++)DrawEllipse(w*l.a[i], h*(.52+.19*l.a[i+12]), w*.04, 2+sin(t+i), WHITE);
        return;
    }
    if (l.type==3) {
        for (int i=0;i<5;i++) {
            float x=w*i/4.f, top=h*(.16+.2*l.a[i]);
            DrawTriangle({x-w*.25f, h*.8f}, {x+w*.25f, h*.8f}, {x, top}, C(116, 143, 166));
            DrawTriangle({x-w*.07f, top+h*.16f}, {x+w*.07f, top+h*.16f}, {x, top}, RAYWHITE);
        }
    }
    Color land=l.type==4?C(239, 247, 252):C(132, 188, 100);
    DrawRectangle(0, h*.65, w, h*.35, land);
    for (int i=0;i<6;i++)DrawEllipse(w*i/5.f, h*.66, w*.19, h*(.06+.08*l.a[i]), land);
    if (l.type==0||l.type==4) {
        for (int i=0;i<12;i++) {
            float x=w*l.a[i], y=h*(.55+.25*l.a[i+12]), s=h*(.07+.06*l.a[i]);
            DrawRectangle(x-s*.1, y-s*.1, s*.2, s*.8, BROWN);
            DrawTriangle({x-s, y}, {x+s, y}, {x, y-s*1.7f}, C(55, 128, 86));
            if (l.type==4)DrawTriangle({x-s*.5f, y-s*.85f}, {x+s*.5f, y-s*.85f}, {x, y-s*1.7f}, WHITE);
        }
    }
    if (l.type==1)for (int i=0;i<24;i++) {
        float x=w*l.a[i], y=h*(.72+.25*l.a[(i+7)%24]);
        DrawLine(x, y, x, y-12, DARKGREEN);
        DrawCircle(x, y-12, 5, i%2?PINK:YELLOW);
    }
}

// Procedural sound synthesis
static Sound tone(int k) {
    const int rate=22050, n=rate/4;
    std::vector<short> pcm(n);
    for (int i=0;i<n;i++) {
        float t=i/(float)rate, u=i/(float)n;
        float f=220+35*k;
        float v=sin(6.2831853f*(f*t+20*sin(t*12))) *.65f+sin(6.2831853f*f*2*t)*.15f;
        pcm[i]=(short)(v*5000*sin(3.1415926f*u)*(1-u));
    }
    Wave wave{(unsigned)n, (unsigned)rate, 16, 1, pcm.data()};
    return LoadSoundFromWave(wave);
}

// Application initialization and main loop
int main() {

    // Window and fullscreen setup
    SetConfigFlags(FLAG_VSYNC_HINT|FLAG_WINDOW_RESIZABLE);
    InitWindow(960, 540, "LittleWorld");
    SetExitKey(KEY_NULL);
    int mon=GetCurrentMonitor();
    SetWindowSize(GetMonitorWidth(mon), GetMonitorHeight(mon));
    ToggleFullscreen();
    SetTargetFPS(60);
    HideCursor();

    // Audio initialization
    InitAudioDevice();
    bool audio=IsAudioDeviceReady();
    std::array<Sound, 20> sounds{};
    if (audio)for (int i=0;i<20;i++)sounds[i]=tone(i);

    // Scene state
    std::vector<Obj> objects;
    Landscape land;
    float esc=0, clock=0, lastSound=-1;
    while (!WindowShouldClose()) {

        // Frame timing and screen dimensions
        float dt=std::min(GetFrameTime(), .1f);
        clock+=dt;
        int w=GetScreenWidth(), h=GetScreenHeight();

        // Hold Escape to exit
        if (IsKeyDown(KEY_ESCAPE)) {
            esc+=dt;
            if (esc>=5)break;
        }
        else esc=0;

        // Keyboard events and object creation
        for (int key=GetKeyPressed();key!=0;key=GetKeyPressed()) {
            if (key==KEY_ESCAPE)continue;
            if (key==KEY_DELETE) {
                land.change(-1);
                objects.clear();
                continue;
            }
            if (key==KEY_BACKSPACE) {
                for (auto &o:objects)o.life=std::min(o.life, o.age+.35f);
                continue;
            }
            if (key==KEY_SPACE||key==KEY_ENTER||key==KEY_KP_ENTER||key==KEY_TAB||key==KEY_LEFT_SHIFT||key==KEY_RIGHT_SHIFT) {
                land.change(GetRandomValue(0, 4));
                continue;
            }
            if (key==KEY_LEFT_CONTROL||key==KEY_RIGHT_CONTROL) {
                land.change(-1);
                continue;
            }
            int k=GetRandomValue(0, 19);
            if (objects.size()>=100)objects.erase(objects.begin());
            objects.push_back({k, R(.13, .87), R(.19, .81), R(.055, .105), 0, R(12, 24), R(0, 6.28)});
            if (audio&&clock-lastSound>.09f) {
                PlaySound(sounds[k]);
                lastSound=clock;
            }
        }

        // Object lifetime update
        for (auto &o:objects)o.age+=dt;
        objects.erase(std::remove_if(objects.begin(), objects.end(), [](const Obj&o) {
            return o.age>=o.life;
        }), objects.end());

        // Render background and objects
        BeginDrawing();
        background(land, w, h, clock);
        for (const auto&o:objects) {
            float a=std::min({1.f, o.age/.3f, (o.life-o.age)/.35f});
            float scale=std::min(w, h)*o.size*(.55f+.45f*std::min(1.f, o.age/.3f));
            art(o.kind, o.x*w, o.y*h+sin(clock*2+o.phase)*scale*.09f, scale, a, clock+o.phase);
        }
        if (esc>0)DrawRectangle(0, h-5, w*esc/5, 5, GRAY);
        EndDrawing();
    }

    // Release audio resources
    if (audio) {
        for (auto s:sounds)UnloadSound(s);
        CloseAudioDevice();
    }
    CloseWindow();
}
