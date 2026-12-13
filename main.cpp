#include "raylib.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <array>
#include "keyboard_guard.h"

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

// Object artwork (catalog order)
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
        // Car
        case 20:
            e(0,.12,.78,.28,SKYBLUE); e(-.05,-.16,.49,.30,BLUE);
            e(-.22,-.16,.17,.13,RAYWHITE); e(.16,-.16,.17,.13,RAYWHITE);
            e(-.46,.32,.18,.18,BLACK); e(.46,.32,.18,.18,BLACK);
            e(-.46,.32,.07,.07,GRAY); e(.46,.32,.07,.07,GRAY); break;
        // Satellite
        case 21:
            line(-.82,0,.82,0,.12,GRAY);
            for(int j=-1;j<=1;j+=2) {
                tri(j*.32,-.28,j*.9,-.28,j*.9,.28,BLUE);
                tri(j*.32,-.28,j*.9,.28,j*.32,.28,BLUE);
                line(j*.6,-.28,j*.6,.28,.025,SKYBLUE);
                line(j*.32,0,j*.9,0,.025,SKYBLUE);
            }
            e(0,0,.25,.35,LIGHTGRAY); line(0,-.2,.15,-.65,.06,GRAY);
            e(.15,-.65,.13,.06,RAYWHITE); break;
        // Camel
        case 22:
            e(-.15,.1,.60,.32,BEIGE); e(-.38,-.16,.25,.30,brown); e(.08,-.16,.25,.30,brown);
            line(.35,.1,.53,-.52,.23,BEIGE); e(.65,-.55,.25,.15,BEIGE);
            e(.7,-.59,.04,.04,BLACK);
            for(int j=0;j<4;j++) line(-.45+j*.28,.23,-.45+j*.28,.72,.10,brown);
            break;
        // Rocket
        case 23:
            e(0,-.08,.26,.65,RAYWHITE); tri(-.24,-.42,.24,-.42,0,-.94,RED);
            e(0,-.15,.14,.14,SKYBLUE); tri(-.19,.25,-.46,.64,-.19,.55,RED);
            tri(.19,.25,.46,.64,.19,.55,RED); tri(-.15,.48,.15,.48,0,.83+.08*sin(t*12),orange); break;
        // Frog
        case 24:
            e(0,.13,.62,.40,green); e(-.33,-.23,.22,.24,green); e(.33,-.23,.22,.24,green);
            e(-.33,-.24,.13,.14,WHITE); e(.33,-.24,.13,.14,WHITE); eyes(.33,-.24);
            line(-.25,.18,.25,.18,.035,DARKGREEN); break;
        // Tractor
        case 25:
            e(-.35,.24,.31,.31,BLACK); e(.48,.35,.20,.20,BLACK);
            e(-.35,.24,.14,.14,GRAY); e(.48,.35,.09,.09,GRAY);
            line(-.48,.02,.58,.02,.28,green); line(-.38,-.12,-.38,-.49,.40,green);
            line(-.38,-.20,-.38,-.43,.25,SKYBLUE); line(.42,-.10,.42,-.39,.06,GRAY); break;

    }
}

// Named landscape types; Count is a sentinel, not a drawable scene.
enum class LandscapeType {
    Empty = -1, Forest, Meadow, Coast, Mountains, WinterForest,
    Village, City, Swamp, WheatField, River, Desert, Jungle, Space, Count
};

enum class Season { Spring, Summer, Autumn, Winter, Count };
enum class Daytime { Morning, Day, Evening, Night, Count };
enum class Weather { Clear, Cloudy, Rain, Snow, Fog, Count };

// Simplified climate rules, indexed by named landscape rather than numeric IDs.
static bool seasonal(LandscapeType type) {
    return type!=LandscapeType::Empty && type!=LandscapeType::Space &&
           type!=LandscapeType::Desert &&
           type!=LandscapeType::Jungle;
}
static bool atmospheric(LandscapeType type) {
    return type!=LandscapeType::Empty && type!=LandscapeType::Space;
}
static bool weatherAllowed(LandscapeType type, Season season, Weather weather) {
    if (weather==Weather::Clear) return true;
    if (!atmospheric(type)) return false;
    if (weather==Weather::Snow) return season==Season::Winter || type==LandscapeType::Mountains;
    if (weather==Weather::Rain) return season!=Season::Winter;
    if (weather==Weather::Fog) return type!=LandscapeType::Desert;
    return weather==Weather::Cloudy;
}

// Landscape state and randomization
struct Landscape {
    LandscapeType type=LandscapeType::Empty;
    Season season=Season::Summer;
    Daytime daytime=Daytime::Day;
    Weather weather=Weather::Clear;
    std::array<float, 24> a{};
    void validate() {
        if (!seasonal(type)) season=Season::Summer;
        if (!atmospheric(type)) daytime=Daytime::Day;
        if (!weatherAllowed(type,season,weather)) weather=Weather::Clear;
    }
    void nextSeason() {
        if (seasonal(type)) season=static_cast<Season>((static_cast<int>(season)+1)%static_cast<int>(Season::Count));
        validate();
    }
    void nextDaytime() {
        if (atmospheric(type)) daytime=static_cast<Daytime>((static_cast<int>(daytime)+1)%static_cast<int>(Daytime::Count));
    }
    void nextWeather() {
        do {
            weather=static_cast<Weather>((static_cast<int>(weather)+1)%static_cast<int>(Weather::Count));
        } while (!weatherAllowed(type,season,weather));
    }
    void change(LandscapeType n) {
        type=n;
        if (n==LandscapeType::WinterForest) season=Season::Winter;
        if (n==LandscapeType::Empty) { season=Season::Summer; daytime=Daytime::Day; weather=Weather::Clear; }
        validate();
        for (auto &v:a)v=R(0, 1);
    }
};

// Object catalog: order matches art() and the existing sound bank.
// Landscape columns: Forest, Meadow, Coast, Mountains, WinterForest,
// Village, City, Swamp, WheatField, River, Desert, Jungle, Space.
enum class ObjectCategory { Animal, Insect, Fruit, Vegetable, Vehicle, Spacecraft };
enum class SpawnZone { Ground, Air, Water, Surface, Road, Space };
constexpr int LANDSCAPE_COUNT=static_cast<int>(LandscapeType::Count);
struct ObjectDefinition {
    const char* name;
    ObjectCategory category;
    SpawnZone zone;
    bool winterAllowed;
    std::array<int, LANDSCAPE_COUNT> weights;
};
using OC=ObjectCategory;
using SZ=SpawnZone;
static constexpr ObjectDefinition catalog[]={
    {"Bear",      OC::Animal, SZ::Ground, false, {3,1,0,2,0,1,0,0,0,1,0,0,0}},
    {"Rabbit",    OC::Animal, SZ::Ground, true,  {3,3,0,2,3,2,0,1,2,1,0,0,0}},
    {"Cat",       OC::Animal, SZ::Ground, true,  {1,1,1,0,0,3,3,0,1,0,0,0,0}},
    {"Dog",       OC::Animal, SZ::Ground, true,  {1,2,2,1,1,3,3,0,1,1,0,0,0}},
    {"Elephant",  OC::Animal, SZ::Ground, false, {0,0,0,0,0,0,0,0,0,0,0,3,0}},
    {"Pig",       OC::Animal, SZ::Ground, true,  {0,1,0,0,0,3,0,0,1,0,0,0,0}},
    {"Cow",       OC::Animal, SZ::Ground, true,  {0,3,0,1,0,3,0,0,2,1,0,0,0}},
    {"Duck",      OC::Animal, SZ::Surface,true,  {0,0,1,0,0,0,0,3,0,3,0,0,0}},
    {"Fish",      OC::Animal, SZ::Water,  true,  {0,0,3,0,0,0,0,2,0,3,0,0,0}},
    {"Butterfly", OC::Insect, SZ::Air,    false, {2,3,1,1,0,2,1,2,2,2,0,3,0}},
    {"Apple",     OC::Fruit, SZ::Ground,  false, {1,1,0,0,0,3,1,0,1,0,0,0,0}},
    {"Orange",    OC::Fruit, SZ::Ground,  false, {0,0,0,0,0,2,1,0,0,0,0,2,0}},
    {"Banana",    OC::Fruit, SZ::Ground,  false, {0,0,0,0,0,1,1,0,0,0,0,3,0}},
    {"Pear",      OC::Fruit, SZ::Ground,  false, {1,1,0,0,0,3,1,0,1,0,0,0,0}},
    {"Grapes",    OC::Fruit, SZ::Ground,  false, {0,1,0,0,0,3,1,0,2,0,0,0,0}},
    {"Carrot",    OC::Vegetable,SZ::Ground,false,{0,1,0,0,0,3,1,0,3,0,0,0,0}},
    {"Tomato",    OC::Vegetable,SZ::Ground,false,{0,0,0,0,0,3,1,0,3,0,0,0,0}},
    {"Broccoli",  OC::Vegetable,SZ::Ground,false,{0,0,0,0,0,3,1,0,3,0,0,0,0}},
    {"Pumpkin",   OC::Vegetable,SZ::Ground,false,{0,1,0,0,0,3,1,0,3,0,0,0,0}},
    {"Eggplant",  OC::Vegetable,SZ::Ground,false,{0,0,0,0,0,3,1,0,3,0,0,0,0}},
    {"Car",       OC::Vehicle,SZ::Road,true,     {0,0,0,0,0,2,3,0,0,0,0,0,0}},
    {"Satellite", OC::Spacecraft,SZ::Space,true, {0,0,0,0,0,0,0,0,0,0,0,0,3}},
    {"Camel",     OC::Animal,SZ::Ground,true,    {0,0,0,0,0,0,0,0,0,0,3,0,0}},
    {"Rocket",    OC::Spacecraft,SZ::Space,true, {0,0,0,0,0,0,0,0,0,0,0,0,2}},
    {"Frog",      OC::Animal,SZ::Ground,false,  {0,1,0,0,0,0,0,3,0,2,0,0,0}},
    {"Tractor",   OC::Vehicle,SZ::Ground,true,  {0,1,0,0,0,3,0,0,3,0,0,0,0}},
};
constexpr int OBJECT_COUNT=sizeof(catalog)/sizeof(catalog[0]);

static int objectWeight(int k,const Landscape& l) {
    const auto& d=catalog[k];
    if(l.type==LandscapeType::Empty) return 1;
    if(l.season==Season::Winter && !d.winterAllowed) return 0;
    if(l.season==Season::Winter && (l.type==LandscapeType::River || l.type==LandscapeType::Swamp)
        && (d.zone==SZ::Water || d.zone==SZ::Surface)) return 0;
    return d.weights[static_cast<int>(l.type)];
}
static int chooseObject(const Landscape& l) {
    int total=0;
    for(int k=0;k<OBJECT_COUNT;k++) total+=objectWeight(k,l);
    if(total==0) return -1;
    int ticket=GetRandomValue(1,total);
    for(int k=0;k<OBJECT_COUNT;k++) {
        ticket-=objectWeight(k,l);
        if(ticket<=0) return k;
    }
    return -1;
}

// Coordinates follow the terrain drawn by background().
static Vector2 spawnPosition(int k,const Landscape& l) {
    const auto zone=catalog[k].zone;
    if(l.type==LandscapeType::Empty || zone==SZ::Space) return {R(.13f,.87f),R(.19f,.81f)};
    if(zone==SZ::Air) return {R(.13f,.87f),R(.23f,.48f)};
    if(l.type==LandscapeType::Coast) {
        if(zone==SZ::Water || zone==SZ::Surface) return {R(.13f,.87f),R(.59f,.65f)};
        return {R(.13f,.87f),R(.86f,.89f)};
    }
    if(l.type==LandscapeType::River) {
        if(zone==SZ::Water || zone==SZ::Surface) {
            float y=R(.79f,.86f), i=(y-.52f)/.03f;
            return {.5f+.13f*std::sin(i*.36f+l.a[0]),y};
        }
        return {GetRandomValue(0,1)? .85f:.15f,R(.76f,.87f)};
    }
    if(l.type==LandscapeType::Swamp) {
        if(zone==SZ::Water || zone==SZ::Surface) return {R(.32f,.68f),R(.75f,.83f)};
        return {GetRandomValue(0,1)? .90f:.10f,R(.60f,.66f)};
    }
    if(l.type==LandscapeType::City) return {R(.13f,.87f),zone==SZ::Road?.87f:.79f};
    if(l.type==LandscapeType::Village && zone==SZ::Road) return {R(.46f,.54f),.88f};
    return {R(.13f,.87f),R(.77f,.87f)};
}

// Fade objects that no longer belong to the scene; do not resurrect them.
static void reconcileObjects(std::vector<Obj>& objects,const Landscape& l,bool moved) {
    for(auto& o:objects) {
        if(objectWeight(o.kind,l)==0) o.life=std::min(o.life,o.age+.35f);
        else if(moved && l.type!=LandscapeType::Empty) {
            Vector2 p=spawnPosition(o.kind,l); o.x=p.x; o.y=p.y;
        }
    }
}

// Seasonal palette helpers: only terrain and vegetation are recolored.
static Color groundColor(const Landscape& l, Color summer) {
    switch (l.season) {
        case Season::Spring: return C(164,205,119);
        case Season::Autumn: return C(188,157,99);
        case Season::Winter: return C(239,247,252);
        default: return summer;
    }
}
static Color leafColor(const Landscape& l, Color summer) {
    if (l.season==Season::Spring) return C(116,183,91);
    if (l.season==Season::Autumn) return C(207,133,54);
    return summer;
}
static Color skyColor(const Landscape& l) {
    switch (l.daytime) {
        case Daytime::Morning: return C(231,207,191);
        case Daytime::Evening: return C(235,166,135);
        case Daytime::Night: return C(35,49,85);
        default: return C(174,219,241);
    }
}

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
        } else ellipse(x,y-size*.75f,size*.48f,size*.55f,leafColor(l,C(69,145,78)));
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
                rect(x+.025f,y+.045f,.035f,.055f,SKYBLUE);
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
                    rect(x+.016f+j*.042f,yy,.025f,.038f,C(244,229,169));
            }
            rect(0,.72f,1,.055f,groundColor(l,C(206,202,192)));
            for(int i=0;i<5;i++) tree(.10f+i*.20f,.80f,.065f);
            for(int i=0;i<12;i++) rect(i/12.f,.88f,.045f,.009f,WHITE);
            return true;
        case LandscapeType::Swamp:
            rect(0,.55f,1,.45f,groundColor(l,C(143,161,100)));
            ellipse(.5f,.79f,.46f,.19f,l.season==Season::Winter?C(188,219,231):C(105,158,148));
            if (l.season!=Season::Winter) for(int i=0;i<12;i++) {
                float x=.08f+.84f*l.a[i], y=.71f+.18f*l.a[i+12];
                ellipse(x,y,.026f,.012f,C(71,133,76));
                if(i%3==0) ellipse(x,y-.01f,.009f,.012f,PINK);
            }
            for(int i=0;i<12;i++) {
                float x=i/11.f, y=.92f+.06f*l.a[i], a=x+.009f*sin(t+i);
                line(x,y,a,y-.12f,.004f,DARKGREEN);
                ellipse(a,y-.13f,.006f,.025f,BROWN);
            }
            return true;
        case LandscapeType::WheatField:
            rect(0,.52f,1,.48f,groundColor(l,C(218,184,92)));
            for(int i=0;i<13;i++) line(.5f+(i-6)*.035f,.53f,(i-1)/10.f,1,.008f,C(187,151,66));
            if (l.season!=Season::Winter && l.season!=Season::Autumn) for(int i=0;i<24;i++) {
                float x=(i+.5f)/24.f, y=.83f+.15f*l.a[i], a=x+.008f*sin(t*1.5f+i);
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
            for(int i=0;i<6;i++) tree(i%2?.83f:.13f,.59f+i*.06f,.075f+l.a[i]*.035f);
            return true;
        case LandscapeType::Desert:
            rect(0,.53f,1,.47f,C(229,192,125));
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
                    float a=x+.025f+j*.045f, b=top+.045f*std::abs(j);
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
static void background(const Landscape& l, int w, int h, float t) {
    ClearBackground(l.type==LandscapeType::Empty?C(250, 246, 233):skyColor(l));
    if (l.type==LandscapeType::Empty)return;
    if (l.daytime==Daytime::Night) {
        DrawCircle(int(w*.8f),int(h*.15f),h*.045f,C(244,242,209));
        for (int i=0;i<24;i++) DrawCircle(int(w*l.a[i]),int(h*.12f+.25f*h*l.a[(i+7)%24]),1.5f,RAYWHITE);
    } else DrawCircle(int(w*(.15+.7*l.a[0])),int(h*(l.daytime==Daytime::Day?.17f:.30f)),h*.065f,C(255,220,104));
    if (extendedBackground(l,w,h,t)) return;
    if (l.type==LandscapeType::Coast) {
        DrawRectangle(0, h*.48, w, h*.52, C(71, 174, 202));
        DrawRectangle(0, h*.76, w, h*.24, groundColor(l,C(238, 211, 154)));
        for (int i=0;i<12;i++)DrawEllipse(w*l.a[i], h*(.52+.19*l.a[i+12]), w*.04, 2+sin(t+i), WHITE);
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
    DrawRectangle(0, h*.65, w, h*.35, land);
    for (int i=0;i<6;i++)DrawEllipse(w*i/5.f, h*.66, w*.19, h*(.06+.08*l.a[i]), land);
    if (l.type==LandscapeType::Forest||l.type==LandscapeType::WinterForest) {
        for (int i=0;i<12;i++) {
            float x=w*l.a[i], y=h*(.55+.25*l.a[i+12]), s=h*(.07+.06*l.a[i]);
            DrawRectangle(x-s*.1, y-s*.1, s*.2, s*.8, BROWN);
            DrawTriangle({x-s, y}, {x+s, y}, {x, y-s*1.7f}, leafColor(l,C(55, 128, 86)));
            if (l.season==Season::Winter)DrawTriangle({x-s*.5f, y-s*.85f}, {x+s*.5f, y-s*.85f}, {x, y-s*1.7f}, WHITE);
        }
    }
    if (l.type==LandscapeType::Meadow && l.season!=Season::Winter)for (int i=0;i<24;i++) {
        float x=w*l.a[i], y=h*(.72+.25*l.a[(i+7)%24]);
        DrawLine(x, y, x, y-12, DARKGREEN);
        DrawCircle(x, y-12, 5, i%2?PINK:YELLOW);
    }
}

// Weather is deterministic per frame; no random calls in the render loop.
static void atmosphere(const Landscape& l,int w,int h,float t) {
    if (!atmospheric(l.type)) return;
    if (l.daytime==Daytime::Night) DrawRectangle(0,0,w,h,Fade(C(20,30,65),.38f));
    if (l.weather==Weather::Cloudy || l.weather==Weather::Rain || l.weather==Weather::Snow) {
        for (int i=0;i<6;i++) {
            float x=std::fmod(l.a[i]+t*.012f,1.2f)-.1f;
            float y=.08f+.16f*l.a[i+6];
            Color c=l.weather==Weather::Rain?C(125,142,156):C(225,232,237);
            DrawEllipse(int(x*w),int(y*h),w*.09f,h*.035f,Fade(c,.85f));
            DrawEllipse(int((x+.035f)*w),int((y-.02f)*h),w*.05f,h*.04f,Fade(c,.85f));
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
    KeyboardGuard keyboardGuard(GetWindowHandle());

    // Audio initialization
    InitAudioDevice();
    bool audio=IsAudioDeviceReady();
    std::array<Sound, OBJECT_COUNT> sounds{};
    if (audio)for (int i=0;i<OBJECT_COUNT;i++)sounds[i]=tone(i);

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
                land.change(LandscapeType::Empty);
                objects.clear();
                continue;
            }
            if (key==KEY_BACKSPACE) {
                for (auto &o:objects)o.life=std::min(o.life, o.age+.35f);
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
                land.change(LandscapeType::Empty);
                continue;
            }
            int k=chooseObject(land);
            if(k<0) continue;
            Vector2 p=spawnPosition(k,land);
            if (objects.size()>=100)objects.erase(objects.begin());
            objects.push_back({k, p.x, p.y, R(.055, .105), 0, R(12, 24), R(0, 6.28)});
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
        atmosphere(land,w,h,clock);
        for (const auto&o:objects) {
            float a=std::min({1.f, o.age/.3f, (o.life-o.age)/.35f});
            float scale=std::min(w, h)*o.size*(.55f+.45f*std::min(1.f, o.age/.3f));
            art(o.kind, o.x*w, o.y*h+sin(clock*2+o.phase)*scale*.09f, scale, a, clock+o.phase);
        }
        if (esc>0)DrawRectangle(0, h-5, w*esc/5, 5, GRAY);
        EndDrawing();
    }

    keyboardGuard.release();

    // Release audio resources
    if (audio) {
        for (auto s:sounds)UnloadSound(s);
        CloseAudioDevice();
    }
    CloseWindow();
}
