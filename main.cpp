#include "raylib.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <array>
#include <cstdio>
#include "keyboard_guard.h"

// Object state and shared helpers
struct Obj {
    int kind;
    float x, y, size, age, life, phase;
    float motionAge=0;
    float direction=1;
    float speed=1;
    float nextCall=0;
};
static float R(float a, float b) {
    return a+(b-a)*GetRandomValue(0, 10000)/10000.f;
}
static Color C(int r, int g, int b) {
    return Color{(unsigned char)r, (unsigned char)g, (unsigned char)b, 255};
}

// Object artwork (catalog order)
static void art(int k, float x, float y, float s, float alpha, float t, float facing, float gait) {
    const float step=std::sin(gait);
    const float blink=std::fmod(t,4.7f)<.14f?.16f:1.f;
    auto e=[&](float a, float b, float w, float h, Color c) {
        DrawEllipse((int)(x+facing*a*s), (int)(y+b*s), w*s, h*s, Fade(c, alpha));
    };
    auto tri=[&](float a, float b, float c, float d, float f, float g, Color col) {
        Vector2 A{x+facing*a*s, y+b*s}, B{x+facing*c*s, y+d*s}, D{x+facing*f*s, y+g*s};
        if ((B.x-A.x)*(D.y-A.y)-(B.y-A.y)*(D.x-A.x)>0)std::swap(B, D);
        DrawTriangle(A, B, D, Fade(col, alpha));
    };
    auto line=[&](float a, float b, float c, float d, float w, Color col) {
        DrawLineEx({x+facing*a*s, y+b*s}, {x+facing*c*s, y+d*s}, w*s, Fade(col, alpha));
    };
    auto eyes=[&](float a, float b) {
        e(-a, b, .055, .07*blink, BLACK);
        e(a, b, .055, .07*blink, BLACK);
    };
    auto wheel=[&](float a,float b,float radius) {
        e(a,b,radius,radius,BLACK);
        e(a,b,radius*.65f,radius*.65f,GRAY);
        for(int j=0;j<3;j++) {
            float q=gait*2+j*1.04719755f;
            float dx=radius*.58f*std::cos(q),dy=radius*.58f*std::sin(q);
            line(a-dx,b-dy,a+dx,b+dy,.035f,LIGHTGRAY);
        }
        e(a,b,radius*.18f,radius*.18f,BLACK);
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
            wheel(-.46,.32,.18); wheel(.46,.32,.18); break;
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
            for(int j=0;j<4;j++) line(-.45+j*.28,.23,-.45+j*.28+.15*step*(j%2?1:-1),.72-.07*std::max(0.f,step*(j%2?1:-1)),.10,brown);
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
            wheel(-.35,.24,.31); wheel(.48,.35,.20);
            line(-.48,.02,.58,.02,.28,green); line(-.38,-.12,-.38,-.49,.40,green);
            line(-.38,-.20,-.38,-.43,.25,SKYBLUE); line(.42,-.10,.42,-.39,.06,GRAY); break;

        // Fox
        case 26:
            e(0,.1,.57,.40,orange); tri(-.52,-.1,-.48,-.75,-.08,-.35,orange); tri(.52,-.1,.48,-.75,.08,-.35,orange); e(0,.25,.32,.24,WHITE); eyes(.23,-.08); e(0,.24,.09,.07,BLACK);
            break;
        // Squirrel
        case 27:
            e(.48+.08*step,-.22,.35,.65,brown); e(0,.24,.37,.45,orange); e(-.15,-.28,.32,.30,orange); e(-.27,-.55,.12,.19,brown); e(-.27,-.32,.06,.07,BLACK); e(-.22,.3,.16,.22,BEIGE);
            break;
        // Owl
        case 28:
            e(0,.1,.48,.62,brown); e(-.24,-.22,.26,.27,BEIGE); e(.24,-.22,.26,.27,BEIGE); eyes(.24,-.22); tri(-.1,.02,.1,.02,0,.2,orange); e(0,.35,.25,.24,BEIGE);
            break;
        // Hedgehog
        case 29:
            for(int j=0;j<7;j++) tri(-.7+j*.17,.1,-.62+j*.17,-.55,-.45+j*.17,.1,DARKBROWN); e(-.1,.16,.62,.34,brown); e(.48,.16,.32,.23,BEIGE); e(.53,.07,.05,.06,BLACK); e(.78,.16,.07,.07,BLACK);
            break;
        // Wolf
        case 30:
            e(0,.1,.6,.44,gray); tri(-.55,-.1,-.55,-.75,-.12,-.35,GRAY); tri(.55,-.1,.55,-.75,.12,-.35,GRAY); e(0,.26,.32,.25,LIGHTGRAY); eyes(.25,-.1); e(0,.28,.13,.08,BLACK);
            break;
        // Deer
        case 31:
            e(0,.1,.42,.55,brown); e(-.43,-.28,.24,.13,BEIGE); e(.43,-.28,.24,.13,BEIGE); for(int j=-1;j<=1;j+=2){line(j*.2,-.3,j*.38,-.88,.07,BROWN); line(j*.3,-.6,j*.56,-.72,.06,BROWN);} eyes(.17,-.08); e(0,.35,.12,.08,BLACK);
            break;
        // Moose
        case 32:
            e(0,.05,.43,.62,brown); for(int j=-1;j<=1;j+=2){line(j*.2,-.35,j*.65,-.65,.12,BROWN); e(j*.59,-.67,.28,.22,BEIGE);} eyes(.19,-.12); e(0,.35,.32,.23,DARKBROWN);
            break;
        // Goat
        case 33:
            e(0,.02,.42,.52,WHITE); for(int j=-1;j<=1;j+=2){line(j*.22,-.32,j*.38,-.83,.12,GRAY); e(j*.43,-.2,.22,.11,BEIGE);} eyes(.19,-.08); tri(-.15,.4,.15,.4,0,.83,GRAY);
            break;
        // Marmot
        case 34:
            e(0,.25,.42,.49,brown); e(0,-.28,.37,.33,BEIGE); e(-.3,-.5,.13,.13,brown); e(.3,-.5,.13,.13,brown); eyes(.15,-.29); e(0,.0,.13,.09,BLACK);
            break;
        // Eagle
        case 35:
            tri(-.12,0,-.95,-.5+.35*step,-.65,.38+.25*step,brown); tri(.12,0,.95,-.5+.35*step,.65,.38+.25*step,brown); e(0,.12,.26,.48,brown); e(0,-.3,.24,.24,WHITE); tri(.1,-.3,.43,-.2,.1,-.1,orange); e(.08,-.36,.05,.05,BLACK);
            break;
        // Chicken
        case 36:
            e(-.1,.2,.55,.42,WHITE); e(.35,-.2,.28,.31,WHITE); for(int j=0;j<3;j++) e(.23+j*.12,-.51,.09,.13,RED); tri(.55,-.2,.85,-.1,.55,0,orange); e(.43,-.27,.05,.06,BLACK);
            break;
        // Rooster
        case 37:
            for(int j=0;j<3;j++) e(-.55,-.2+j*.15,.22,.45,C(45,130+j*20,110)); e(0,.16,.48,.42,brown); e(.35,-.28,.26,.33,orange); e(.35,-.61,.19,.16,RED); e(.48,-.32,.05,.06,BLACK); tri(.57,-.25,.84,-.15,.57,-.05,yellow);
            break;
        // Sheep
        case 38:
            for(int j=0;j<6;j++) e(.38*cos(j*1.047),.25*sin(j*1.047),.34,.32,WHITE); e(.38,.02,.28,.34,gray); e(.45,-.08,.06,.07,BLACK); line(-.3,.38,-.3,.68,.12,GRAY); line(.2,.38,.2,.68,.12,GRAY);
            break;
        // Horse
        case 39:
            e(-.2,.15,.57,.32,brown); line(.23,.12,.4,-.46,.32,brown); e(.52,-.45,.34,.2,brown); e(.37,-.7,.1,.19,BROWN); e(.59,-.51,.05,.06,BLACK); for(int j=0;j<4;j++) line(-.55+j*.25,.3,-.55+j*.25+.17*step*(j%2?1:-1),.77-.09*std::max(0.f,step*(j%2?1:-1)),.1,BROWN); line(-.65,.1,-.9,.45+.13*step,.12,DARKBROWN);
            break;
        // Mouse
        case 40:
            line(-.45,.25,-.9,.45+.12*step,.05,pink); e(0,.2,.48,.33,gray); e(.35,-.02,.29,.26,gray); e(.23,-.27,.18,.18,pink); e(.45,-.08,.05,.06,BLACK); e(.65,.04,.06,.06,pink);
            break;
        // Sparrow
        case 41:
            e(-.12,.15,.48,.32,brown); e(.3,-.13,.27,.25,BEIGE); e(-.22,.13,.28,.19,DARKBROWN); tri(.52,-.15,.76,-.07,.52,.02,yellow); e(.37,-.2,.05,.05,BLACK);
            break;
        // Pigeon
        case 42:
            e(-.1,.16,.51,.34,gray); e(.3,-.2,.27,.29,GRAY); e(.22,.02,.21,.18,C(82,154,143)); e(-.22,.15,.29,.18,LIGHTGRAY); tri(.54,-.22,.76,-.13,.54,-.07,orange); e(.38,-.26,.05,.05,BLACK);
            break;
        // Gull
        case 43:
            tri(0,.05,-.95,-.35+.32*step,-.55,.23+.22*step,WHITE); tri(0,.05,.95,-.35+.32*step,.55,.23+.22*step,WHITE); e(0,.12,.29,.24,WHITE); e(.24,-.07,.2,.18,WHITE); tri(.4,-.1,.65,0,.4,.05,yellow); e(.29,-.12,.04,.04,BLACK);
            break;
        // Heron
        case 44:
            e(-.15,.05,.42,.25,gray); line(.1,.0,.32,-.53,.14,gray); e(.42,-.55,.23,.13,gray); tri(.57,-.6,.95,-.53,.57,-.48,yellow); e(.46,-.59,.04,.04,BLACK); line(-.2,.2,-.3,.85,.045,orange); line(.0,.2,.1,.85,.045,orange);
            break;
        // Swan
        case 45:
            e(-.15,.25,.57,.33,WHITE); line(.3,.2,.43,-.43,.2,WHITE); e(.51,-.47,.23,.18,WHITE); tri(.7,-.49,.94,-.4,.7,-.35,orange); e(.58,-.52,.05,.05,BLACK);
            break;
        // Beaver
        case 46:
            e(-.58,.35,.38,.18,DARKBROWN); e(0,.2,.45,.43,brown); e(.12,-.25,.37,.34,brown); eyes(.14,-.25); e(.1,.03,.19,.13,BEIGE); line(.1,.09,.1,.25,.15,WHITE);
            break;
        // Crab
        case 47:
            for(int j=-1;j<=1;j+=2){for(int i=0;i<3;i++)line(j*.35,.1+i*.12,j*.85,.35+i*.12,.07,RED); line(j*.4,0,j*.72,-.35,.12,RED); e(j*.72,-.38,.22,.19,orange);} e(0,.12,.55,.33,RED); e(-.22,-.2,.09,.15,WHITE); e(.22,-.2,.09,.15,WHITE); eyes(.22,-.24);
            break;
        // Octopus
        case 48:
            for(int j=0;j<8;j++){float x=(j-3.5f)*.17f; line(x,.15,x+.1*sin(t*3+j),.68,.13,PURPLE);} e(0,-.1,.5,.5,PURPLE); eyes(.2,-.12);
            break;
        // Jellyfish
        case 49:
            for(int j=0;j<6;j++){float x=(j-2.5f)*.17f; line(x,.1,x+.1*sin(t*3+j),.72,.06,pink);} e(0,-.18,.58,.36,pink); e(0,-.25,.4,.2,C(255,195,222));
            break;
        // Seahorse
        case 50:
            e(0,.13,.25,.4,yellow); e(.12,-.36,.25,.25,orange); line(.25,-.32,.54,-.25,.13,orange); e(.18,-.42,.05,.05,BLACK); line(0,.4,-.15,.65,.13,yellow); e(-.12,.65,.15,.14,orange);
            break;
        // Dolphin
        case 51:
            e(0,0,.65,.3,SKYBLUE); tri(-.5,0,-.95,-.32,-.95,.25,BLUE); tri(-.12,-.18,.1,-.62,.28,-.15,BLUE); e(.55,.02,.32,.12,SKYBLUE); e(.4,-.09,.05,.05,BLACK);
            break;
        // Turtle
        case 52:
            e(-.36,.27,.22,.15,green); e(.32,.27,.22,.15,green); e(.58,.0,.25,.19,green); e(0,0,.58,.39,DARKGREEN); e(0,-.03,.39,.27,green); e(.65,-.05,.05,.05,BLACK);
            break;
        // Snail
        case 53:
            e(0,.26,.62,.16,BEIGE); e(-.13,-.03,.39,.39,brown); e(-.13,-.03,.23,.23,orange); e(-.13,-.03,.09,.09,brown); line(.43,.2,.53,-.25,.06,BEIGE); line(.55,.2,.7,-.25,.06,BEIGE); e(.53,-.25,.05,.05,BLACK); e(.7,-.25,.05,.05,BLACK);
            break;
        // Bee
        case 54:
            e(-.18,-.27,.3,.15+.09*std::abs(step),WHITE); e(.18,-.27,.3,.15+.09*std::abs(step),WHITE); e(0,.1,.48,.3,yellow); for(int j=-1;j<=1;j++)line(j*.19,-.14,j*.19,.34,.09,BLACK); e(.42,.05,.18,.2,BLACK); e(.48,.0,.04,.04,WHITE);
            break;
        // Ladybug
        case 55:
            e(0,.1,.48,.5,RED); e(0,-.42,.24,.2,BLACK); line(0,-.3,0,.56,.05,BLACK); for(int j=-1;j<=1;j+=2)for(int i=0;i<3;i++)e(j*.24,-.12+i*.22,.08,.08,BLACK);
            break;
        // Grasshopper
        case 56:
            e(0,.05,.5,.2,green); e(.42,-.15,.22,.23,DARKGREEN); line(-.3,.1,-.65,-.35,.12,green); line(-.65,-.35,-.82,.48,.08,green); line(.48,-.3,.72,-.65,.04,DARKGREEN); e(.5,-.2,.05,.05,BLACK);
            break;
        // Dragonfly
        case 57:
            for(int j=-1;j<=1;j+=2){e(j*.42,-.2,.43,.13,SKYBLUE); e(j*.38,.04,.36,.12,WHITE);} line(0,-.28,0,.72,.12,BLUE); e(0,-.37,.19,.17,green); eyes(.09,-.4);
            break;
        // Scorpion
        case 58:
            e(0,.15,.38,.35,brown); line(0,.38,.48,.55,.15,brown); line(.48,.55,.72,.1,.15,brown); line(.72,.1,.52,-.25,.12,brown); for(int j=-1;j<=1;j+=2){line(j*.25,0,j*.55,-.3,.1,brown); e(j*.62,-.36,.2,.16,orange);} eyes(.12,-.08);
            break;
        // Lizard
        case 59:
            line(-.35,.2,-.92,.55,.12,green); e(0,.1,.45,.22,green); e(.45,-.05,.28,.19,DARKGREEN); for(int j=-1;j<=1;j+=2){line(-.2,.1,-.35,j*.4,.09,green); line(.2,.1,.38,j*.4,.09,green);} e(.54,-.1,.05,.05,BLACK);
            break;
        // Snake
        case 60:
            for(int j=0;j<12;j++)e(-.72+j*.12,.25+.17*sin(j*.8-gait),.15,.13,green); e(.65,.0,.25,.2,DARKGREEN); e(.73,-.06,.05,.05,BLACK); line(.85,.02,.99,.02,.035,RED);
            break;
        // Monkey
        case 61:
            e(-.55,-.05,.24,.25,brown); e(.55,-.05,.24,.25,brown); e(0,0,.55,.55,brown); e(0,.08,.38,.39,BEIGE); eyes(.18,-.08); e(0,.25,.18,.1,DARKBROWN);
            break;
        // Tiger
        case 62:
            e(-.4,-.43,.21,.2,orange); e(.4,-.43,.21,.2,orange); e(0,0,.62,.55,orange); for(int j=-1;j<=1;j++)line(j*.24,-.48,j*.17,-.23,.09,BLACK); e(-.2,.25,.25,.18,WHITE); e(.2,.25,.25,.18,WHITE); eyes(.23,-.08); e(0,.16,.1,.07,BLACK);
            break;
        // Parrot
        case 63:
            e(0,.16,.34,.48,RED); e(.1,-.32,.3,.3,RED); e(-.14,.2,.23,.34,BLUE); line(-.1,.45,-.35,.87,.17,green); e(.24,-.33,.16,.15,WHITE); e(.28,-.37,.05,.05,BLACK); e(.4,-.2,.19,.16,yellow);
            break;
        // Toucan
        case 64:
            e(-.1,.16,.35,.48,BLACK); e(0,-.27,.3,.3,BLACK); e(.08,-.16,.22,.24,WHITE); e(.49,-.26,.43,.18,orange); e(.79,-.26,.12,.16,BLACK); e(.13,-.35,.05,.05,BLACK);
            break;
        // Bus
        case 65:
            line(-.68,0,.68,0,.58,yellow); for(int j=0;j<4;j++)e(-.48+j*.32,-.1,.13,.13,SKYBLUE); wheel(-.48,.33,.18); wheel(.48,.33,.18);
            break;
        // Tram
        case 66:
            line(-.7,0,.7,0,.52,RED); for(int j=0;j<4;j++)e(-.51+j*.34,-.1,.14,.13,SKYBLUE); line(-.15,-.27,.22,-.68,.05,GRAY); line(.22,-.68,.5,-.68,.05,GRAY); wheel(-.48,.3,.13); wheel(.48,.3,.13);
            break;
        // Bicycle
        case 67:
            for(int j=-1;j<=1;j+=2){wheel(j*.55,.28,.29);} line(-.55,.28,-.12,-.18,.07,RED); line(-.12,-.18,.12,.28,.07,RED); line(.12,.28,-.55,.28,.07,RED); line(.12,.28,.42,-.22,.07,RED); line(.42,-.22,.55,.28,.07,GRAY); line(.3,-.28,.58,-.28,.06,GRAY); line(-.27,-.23,.02,-.23,.08,BLACK);
            break;
        // Motorcycle
        case 68:
            wheel(-.55,.28,.27); wheel(.55,.28,.27); e(0,.06,.48,.22,RED); line(.32,.03,.48,-.37,.09,GRAY); line(.35,-.37,.62,-.37,.07,BLACK); line(-.43,-.18,.0,-.18,.12,BLACK);
            break;
        // Combine
        case 69:
            wheel(-.36,.3,.29); wheel(.4,.33,.2); line(-.55,.02,.5,.02,.38,yellow); line(.1,-.18,.1,-.48,.36,green); e(.1,-.33,.13,.12,SKYBLUE); line(.4,.14,.83,.33,.14,GRAY); e(.82,.33,.19,.19,orange);
            break;
        // Helicopter
        case 70:
            e(0,0,.55,.29,orange); e(.28,-.04,.24,.18,SKYBLUE); line(-.45,0,-.91,-.15,.1,orange); line(-.9,-.35,-.9,.05,.07,GRAY); line(0,-.2,0,-.42,.07,GRAY); line(-.8*std::cos(gait*3),-.42,.8*std::cos(gait*3),-.42,.055,GRAY); line(-.35,.28,.4,.28,.06,GRAY);
            break;
        // Airplane
        case 71:
            e(0,0,.78,.17,WHITE); tri(-.2,0,.2,0,-.4,.6,SKYBLUE); tri(-.2,0,.2,0,-.4,-.6,SKYBLUE); tri(-.6,0,-.82,-.4,-.35,0,BLUE); e(.53,-.04,.15,.09,BLUE);
            break;
        // Ship
        case 72:
            tri(-.85,.1,.85,.1,.58,.43,BLUE); tri(-.85,.1,.58,.43,-.58,.43,BLUE); line(-.45,-.1,.4,-.1,.3,WHITE); line(.05,-.25,.05,-.55,.17,RED); for(int j=0;j<4;j++)e(-.42+j*.25,-.1,.07,.07,SKYBLUE);
            break;
        // Sailboat
        case 73:
            tri(-.7,.23,.7,.23,.4,.52,BROWN); tri(-.7,.23,.4,.52,-.4,.52,BROWN); line(0,.25,0,-.83,.06,BROWN); tri(-.06,-.76,-.06,.13,-.63,.13,WHITE); tri(.07,-.65,.07,.13,.58,.13,RED);
            break;
        // Rowboat
        case 74:
            e(0,.22,.72,.22,brown); e(0,.14,.53,.11,BEIGE); line(-.6,-.45,.5,.45,.07,BROWN); e(.57,.51,.18,.09,orange);
            break;
        // SpaceStation
        case 75:
            line(-.85,0,.85,0,.1,GRAY); line(0,-.65,0,.65,.15,LIGHTGRAY); e(0,0,.29,.25,WHITE); for(int j=-1;j<=1;j+=2){line(j*.55,-.48,j*.55,.48,.32,BLUE); for(int i=-2;i<=2;i++)line(j*.4,i*.18,j*.7,i*.18,.025,SKYBLUE);} e(0,-.6,.19,.12,GRAY);
            break;
        // Asteroid
        case 76:
            e(0,0,.66,.54,GRAY); e(-.24,-.18,.23,.17,DARKGRAY); e(.3,.15,.19,.14,DARKGRAY); e(.2,-.3,.1,.08,LIGHTGRAY);
            break;
        // Comet
        case 77:
            tri(-.92,-.65,.45,-.12,.15,.48,SKYBLUE); tri(-.65,-.48,.35,-.1,.12,.32,WHITE); e(.32,.12,.28,.28,yellow);
            break;
        // Astronaut
        case 78:
            line(-.3,.15,-.58,.42,.18,WHITE); line(.3,.15,.58,.42,.18,WHITE); line(-.15,.35,-.24,.75,.22,WHITE); line(.15,.35,.24,.75,.22,WHITE); e(0,.18,.35,.4,WHITE); e(0,-.38,.38,.37,WHITE); e(0,-.38,.29,.24,BLUE); e(-.1,-.45,.1,.05,SKYBLUE);
            break;
        // Snowman
        case 79:
            e(0,.37,.48,.43,WHITE); e(0,-.26,.34,.34,WHITE); eyes(.13,-.32); tri(0,-.23,.35,-.15,0,-.1,orange); line(-.3,.02,.3,.02,.12,RED); for(int j=0;j<3;j++)e(0,.18+j*.17,.05,.05,BLACK);
            break;
        // Sled
        case 80:
            line(-.7,.38,.65,.38,.08,BROWN); line(-.7,.38,-.85,.18,.08,BROWN); line(-.5,.1,-.5,.38,.09,GRAY); line(.45,.1,.45,.38,.09,GRAY); line(-.65,.08,.65,.08,.17,RED);
            break;
        // Mushroom
        case 81:
            line(0,.1,0,.62,.24,BEIGE); e(0,-.08,.57,.32,RED); for(int j=-1;j<=1;j++)e(j*.29,-.12,.09,.07,WHITE);
            break;
        // Flower
        case 82:
            line(0,.1,0,.8,.08,green); e(-.2,.48,.24,.1,green); for(int j=0;j<6;j++)e(.28*cos(j*1.047),-.15+.28*sin(j*1.047),.2,.2,pink); e(0,-.15,.18,.18,yellow);
            break;
        // Wheat
        case 83:
            line(0,-.6,0,.8,.06,BROWN); for(int j=0;j<5;j++){e(-.13,-.55+j*.18,.13,.09,yellow); e(.13,-.48+j*.18,.13,.09,orange);}
            break;
        // Strawberry
        case 84:
            e(0,.02,.43,.47,RED); tri(-.35,.1,.35,.1,0,.65,RED); for(int j=0;j<3;j++)for(int i=-1;i<=1;i++)e(i*.19,-.18+j*.2,.025,.04,yellow); for(int j=-1;j<=1;j++)tri(0,-.32,j*.35,-.56,j*.18,-.12,green);
            break;
        // Watermelon
        case 85:
            e(0,0,.67,.48,DARKGREEN); for(int j=-1;j<=1;j++)e(j*.32,0,.09,.42,green);
            break;
        // Pineapple
        case 86:
            e(0,.15,.42,.55,yellow); for(int j=-1;j<=1;j++)tri(j*.15,-.25,j*.35,-.92,j*.22,-.2,green); for(int j=0;j<4;j++)line(-.3,-.15+j*.2,.3,-.05+j*.2,.035,brown);
            break;
        // Cucumber
        case 87:
            e(0,0,.65,.29,DARKGREEN); for(int j=0;j<5;j++)e(-.43+j*.2,-.08,.05,.05,green);
            break;
        // Corn
        case 88:
            e(0,-.04,.3,.62,yellow); for(int j=-1;j<=1;j++)for(int i=0;i<6;i++)e(j*.15,-.44+i*.16,.07,.07,orange); tri(-.3,.55,-.45,-.12,0,.67,green); tri(.3,.55,.45,-.12,0,.67,green);
            break;
        // Radish
        case 89:
            e(0,.13,.42,.38,RED); line(0,.4,.1,.75,.06,pink); for(int j=-1;j<=1;j++)e(j*.2,-.4,.15,.31,green);
            break;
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
enum class ObjectCategory { Animal, Insect, Fruit, Vegetable, Vehicle, Spacecraft, Plant, Nature };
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
    {"Fox", OC::Animal, SZ::Ground, true, {3,1,0,1,2,0,0,0,1,0,0,0,0}},
    {"Squirrel", OC::Animal, SZ::Ground, true, {3,0,0,0,2,1,0,0,0,0,0,0,0}},
    {"Owl", OC::Animal, SZ::Air, true, {3,0,0,1,2,0,0,0,0,0,0,0,0}},
    {"Hedgehog", OC::Animal, SZ::Ground, false, {3,2,0,0,0,1,0,0,0,0,0,0,0}},
    {"Wolf", OC::Animal, SZ::Ground, true, {2,0,0,2,3,0,0,0,0,0,0,0,0}},
    {"Deer", OC::Animal, SZ::Ground, true, {3,1,0,1,3,0,0,0,0,0,0,0,0}},
    {"Moose", OC::Animal, SZ::Ground, true, {2,0,0,0,3,0,0,1,0,0,0,0,0}},
    {"Goat", OC::Animal, SZ::Ground, true, {0,1,0,3,0,2,0,0,0,0,0,0,0}},
    {"Marmot", OC::Animal, SZ::Ground, false, {0,1,0,3,0,0,0,0,0,0,0,0,0}},
    {"Eagle", OC::Animal, SZ::Air, true, {1,0,0,3,0,0,0,0,0,0,1,0,0}},
    {"Chicken", OC::Animal, SZ::Ground, true, {0,0,0,0,0,3,0,0,1,0,0,0,0}},
    {"Rooster", OC::Animal, SZ::Ground, true, {0,0,0,0,0,3,0,0,0,0,0,0,0}},
    {"Sheep", OC::Animal, SZ::Ground, true, {0,3,0,1,0,3,0,0,0,0,0,0,0}},
    {"Horse", OC::Animal, SZ::Ground, true, {0,2,0,0,0,3,0,0,1,0,0,0,0}},
    {"Mouse", OC::Animal, SZ::Ground, true, {1,0,0,0,0,2,0,0,3,0,0,0,0}},
    {"Sparrow", OC::Animal, SZ::Air, true, {1,0,0,0,0,2,2,0,3,0,0,0,0}},
    {"Pigeon", OC::Animal, SZ::Air, true, {0,0,0,0,0,1,3,0,0,0,0,0,0}},
    {"Gull", OC::Animal, SZ::Air, true, {0,0,3,0,0,0,0,0,0,1,0,0,0}},
    {"Heron", OC::Animal, SZ::Ground, false, {0,0,1,0,0,0,0,3,0,3,0,0,0}},
    {"Swan", OC::Animal, SZ::Surface, false, {0,0,0,0,0,0,0,2,0,3,0,0,0}},
    {"Beaver", OC::Animal, SZ::Ground, true, {1,0,0,0,0,0,0,1,0,3,0,0,0}},
    {"Crab", OC::Animal, SZ::Ground, true, {0,0,3,0,0,0,0,0,0,0,0,0,0}},
    {"Octopus", OC::Animal, SZ::Water, true, {0,0,3,0,0,0,0,0,0,0,0,0,0}},
    {"Jellyfish", OC::Animal, SZ::Water, true, {0,0,3,0,0,0,0,0,0,0,0,0,0}},
    {"Seahorse", OC::Animal, SZ::Water, true, {0,0,2,0,0,0,0,0,0,0,0,0,0}},
    {"Dolphin", OC::Animal, SZ::Water, true, {0,0,3,0,0,0,0,0,0,0,0,0,0}},
    {"Turtle", OC::Animal, SZ::Ground, false, {0,0,2,0,0,0,0,2,0,2,0,1,0}},
    {"Snail", OC::Animal, SZ::Ground, false, {2,2,0,0,0,0,0,3,0,0,0,0,0}},
    {"Bee", OC::Insect, SZ::Air, false, {1,3,0,0,0,2,0,0,2,0,0,0,0}},
    {"Ladybug", OC::Insect, SZ::Ground, false, {1,3,0,0,0,2,0,0,1,0,0,0,0}},
    {"Grasshopper", OC::Insect, SZ::Ground, false, {0,3,0,0,0,0,0,0,3,0,0,0,0}},
    {"Dragonfly", OC::Insect, SZ::Air, false, {0,1,0,0,0,0,0,3,0,3,0,0,0}},
    {"Scorpion", OC::Animal, SZ::Ground, true, {0,0,0,0,0,0,0,0,0,0,3,0,0}},
    {"Lizard", OC::Animal, SZ::Ground, true, {0,0,0,0,0,0,0,0,0,0,3,2,0}},
    {"Snake", OC::Animal, SZ::Ground, true, {0,0,0,0,0,0,0,0,0,0,3,3,0}},
    {"Monkey", OC::Animal, SZ::Ground, true, {0,0,0,0,0,0,0,0,0,0,0,3,0}},
    {"Tiger", OC::Animal, SZ::Ground, true, {0,0,0,0,0,0,0,0,0,0,0,3,0}},
    {"Parrot", OC::Animal, SZ::Air, true, {0,0,0,0,0,0,0,0,0,0,0,3,0}},
    {"Toucan", OC::Animal, SZ::Air, true, {0,0,0,0,0,0,0,0,0,0,0,3,0}},
    {"Bus", OC::Vehicle, SZ::Road, true, {0,0,0,0,0,1,3,0,0,0,0,0,0}},
    {"Tram", OC::Vehicle, SZ::Road, true, {0,0,0,0,0,0,3,0,0,0,0,0,0}},
    {"Bicycle", OC::Vehicle, SZ::Road, true, {0,0,0,0,0,2,2,0,0,0,0,0,0}},
    {"Motorcycle", OC::Vehicle, SZ::Road, true, {0,0,0,0,0,1,2,0,0,0,0,0,0}},
    {"Combine", OC::Vehicle, SZ::Ground, true, {0,0,0,0,0,0,0,0,3,0,0,0,0}},
    {"Helicopter", OC::Vehicle, SZ::Air, true, {0,0,1,3,0,0,1,0,0,0,0,0,0}},
    {"Airplane", OC::Vehicle, SZ::Air, true, {0,0,1,1,0,0,2,0,0,0,0,0,0}},
    {"Ship", OC::Vehicle, SZ::Surface, true, {0,0,3,0,0,0,0,0,0,0,0,0,0}},
    {"Sailboat", OC::Vehicle, SZ::Surface, true, {0,0,3,0,0,0,0,0,0,2,0,0,0}},
    {"Rowboat", OC::Vehicle, SZ::Surface, true, {0,0,0,0,0,0,0,1,0,3,0,0,0}},
    {"SpaceStation", OC::Spacecraft, SZ::Space, true, {0,0,0,0,0,0,0,0,0,0,0,0,3}},
    {"Asteroid", OC::Nature, SZ::Space, true, {0,0,0,0,0,0,0,0,0,0,0,0,3}},
    {"Comet", OC::Nature, SZ::Space, true, {0,0,0,0,0,0,0,0,0,0,0,0,2}},
    {"Astronaut", OC::Spacecraft, SZ::Space, true, {0,0,0,0,0,0,0,0,0,0,0,0,3}},
    {"Snowman", OC::Nature, SZ::Ground, true, {2,1,0,0,3,2,2,0,0,0,0,0,0}},
    {"Sled", OC::Vehicle, SZ::Ground, true, {1,0,0,2,3,1,0,0,0,0,0,0,0}},
    {"Mushroom", OC::Plant, SZ::Ground, false, {3,0,0,0,2,0,0,0,0,0,0,0,0}},
    {"Flower", OC::Plant, SZ::Ground, false, {1,3,0,0,0,2,0,0,0,0,0,0,0}},
    {"Wheat", OC::Plant, SZ::Ground, false, {0,0,0,0,0,0,0,0,3,0,0,0,0}},
    {"Strawberry", OC::Fruit, SZ::Ground, false, {0,2,0,0,0,3,0,0,1,0,0,0,0}},
    {"Watermelon", OC::Fruit, SZ::Ground, false, {0,0,0,0,0,3,0,0,2,0,0,0,0}},
    {"Pineapple", OC::Fruit, SZ::Ground, false, {0,0,0,0,0,1,0,0,0,0,0,3,0}},
    {"Cucumber", OC::Vegetable, SZ::Ground, false, {0,0,0,0,0,3,0,0,3,0,0,0,0}},
    {"Corn", OC::Vegetable, SZ::Ground, false, {0,0,0,0,0,3,0,0,3,0,0,0,0}},
    {"Radish", OC::Vegetable, SZ::Ground, false, {0,0,0,0,0,3,0,0,2,0,0,0,0}},
};
constexpr int OBJECT_COUNT=sizeof(catalog)/sizeof(catalog[0]);

static int objectWeight(int k,const Landscape& l) {
    const auto& d=catalog[k];
    if(l.type==LandscapeType::Empty) return 1;
    if(l.season==Season::Winter && !d.winterAllowed) return 0;
    // Snowman and sled require winter outside the unrestricted empty scene.
    if((k==79 || k==80) && l.season!=Season::Winter) return 0;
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

// Shared open terrain bounds for spawning, motion and perspective.
static bool openGround(LandscapeType type) {
    return type==LandscapeType::Forest || type==LandscapeType::WinterForest ||
           type==LandscapeType::Meadow || type==LandscapeType::Mountains ||
           type==LandscapeType::WheatField;
}
constexpr float OpenGroundHorizon=.48f, OpenGroundNear=.91f, OpenGroundFar=.56f;
constexpr float SeaHorizon=.30f, BeachHorizon=.64f;
constexpr float LakeX=.50f, LakeY=.66f, LakeRX=.38f, LakeRY=.17f;
constexpr float LakeGround=.48f, LakeWaterFar=.55f, LakeWaterNear=.77f;
constexpr float LakeBankFar=.53f, LakeBankNear=.89f, LakeFront=.86f;
constexpr int StatusHeight=5;
static float lakeEdge(float y) {
    float q=(y-LakeY)/LakeRY;
    return LakeRX*std::sqrt(std::max(0.f,1.f-q*q));
}
static float riverCenter(const Landscape& l,float y) {
    return .5f+.13f*std::sin((y-.52f)/.03f*.36f+l.a[0]);
}
static float riverWidth(float y) { return .045f+(y-.52f)*.30f; }
static Vector2 bankPosition(const Landscape& l,float x,float y,bool right) {
    float center=l.type==LandscapeType::Swamp?LakeX:riverCenter(l,y);
    float edge=l.type==LandscapeType::Swamp?lakeEdge(y):riverWidth(y);
    float lo=right?center+edge+.035f:.06f;
    float hi=right?.94f:center-edge-.035f;
    if(hi<=lo) return {right?.94f:.06f,y};
    float span=hi-lo,q=std::fmod(x-lo,2*span);
    if(q<0) q+=2*span;
    return {lo+(q<=span?q:2*span-q),y};
}

// Coordinates follow the terrain drawn by background().
static Vector2 spawnPosition(int k,const Landscape& l) {
    const auto zone=catalog[k].zone;
    if(l.type==LandscapeType::Empty || zone==SZ::Space) return {R(.13f,.87f),R(.19f,.81f)};
    if(zone==SZ::Air) return {R(.13f,.87f),R(.23f,.48f)};
    if(l.type==LandscapeType::Coast) {
        if(zone==SZ::Water || zone==SZ::Surface) return {R(.13f,.87f),R(SeaHorizon+.07f,BeachHorizon-.07f)};
        return {R(.13f,.87f),R(BeachHorizon+.07f,.91f)};
    }
    if(l.type==LandscapeType::River) {
        if(zone==SZ::Water || zone==SZ::Surface) {
            float y=R(.79f,.86f), i=(y-.52f)/.03f;
            return {.5f+.13f*std::sin(i*.36f+l.a[0]),y};
        }
        float y=R(.59f,.91f);
        return bankPosition(l,R(.06f,.94f),y,GetRandomValue(0,1)!=0);
    }
    if(l.type==LandscapeType::Swamp) {
        if(zone==SZ::Water || zone==SZ::Surface) {
            float y=R(LakeWaterFar,LakeWaterNear), edge=lakeEdge(y)*.75f;
            return {R(LakeX-edge,LakeX+edge),y};
        }
        // Broad foreground shore, plus both side banks.
        if(GetRandomValue(0,2)!=0) return {R(.10f,.90f),R(LakeFront,LakeBankNear)};
        return bankPosition(l,R(.06f,.94f),R(LakeBankFar,LakeFront),GetRandomValue(0,1)!=0);
    }
    if(l.type==LandscapeType::City) return {R(.13f,.87f),zone==SZ::Road?.87f:.79f};
    if(l.type==LandscapeType::Village && zone==SZ::Road) return {R(.46f,.54f),.88f};
    if((openGround(l.type) || l.type==LandscapeType::Desert) && zone==SZ::Ground)
        return {R(.13f,.87f),R(OpenGroundFar,OpenGroundNear)};
    return {R(.13f,.87f),R(.77f,.87f)};
}

// Motion profiles are independent of artwork and compatibility weights.
enum class Motion { Walk, Hop, Crawl, Fly, Flutter, Swim, Float, Drive, Drift, Rise, Still };
static Motion motionFor(int k) {
    const auto& d=catalog[k];
    if(k==23) return Motion::Rise;
    if(d.zone==SZ::Space) return Motion::Drift;
    if(d.zone==SZ::Air) return d.category==OC::Insect?Motion::Flutter:Motion::Fly;
    if(d.zone==SZ::Water) return Motion::Swim;
    if(d.zone==SZ::Surface) return Motion::Float;
    if(d.category==OC::Vehicle) return Motion::Drive;
    if(k==1 || k==24 || k==27 || k==56) return Motion::Hop;
    if(k==47 || k==52 || k==53 || k==55 || k==58 || k==59 || k==60) return Motion::Crawl;
    if(d.category==OC::Animal) return Motion::Walk;
    return Motion::Still;
}

// Reflect a continuous path at its limits, without teleporting at edges.
static float reflectPath(float v,float lo,float hi) {
    float span=hi-lo;
    float q=std::fmod(v-lo,2*span);
    if(q<0) q+=2*span;
    return lo+(q<=span?q:2*span-q);
}
static Vector2 motionPosition(const Obj& o,const Landscape& l) {
    const float t=o.motionAge, v=o.speed*o.direction;
    float x=o.x,y=o.y;
    const auto m=motionFor(o.kind);
    const auto zone=catalog[o.kind].zone;
    switch(m) {
        case Motion::Walk: x+=v*.035f*t; y-=.008f*std::abs(std::sin(t*8)); break;
        case Motion::Hop: x+=v*.045f*t; y-=.045f*std::abs(std::sin(t*4)); break;
        case Motion::Crawl: x+=v*.015f*t; break;
        case Motion::Fly: x+=v*.085f*t; y+=.035f*std::sin(t*2); break;
        case Motion::Flutter: x+=v*.045f*t+.025f*std::sin(t*5); y+=.045f*std::sin(t*4); break;
        case Motion::Swim: x+=v*.045f*t; y+=.015f*std::sin(t*3); break;
        case Motion::Float: x+=v*.025f*t; y+=.006f*std::sin(t*3); break;
        case Motion::Drive: x+=v*.075f*t; break;
        case Motion::Drift: x+=v*.025f*t; y+=.035f*std::sin(t*.7f); break;
        case Motion::Rise: y-=.075f*o.speed*t; break;
        case Motion::Still: y-=.006f*std::abs(std::sin(t*2)); break;
    }
    if(l.type==LandscapeType::Empty || zone==SZ::Space) {
        return {reflectPath(x,.10f,.90f),m==Motion::Rise?std::max(.10f,y):reflectPath(y,.15f,.90f)};
    }
    if(zone==SZ::Air) return {reflectPath(x,.13f,.87f),reflectPath(y,.19f,.50f)};
    if(l.type==LandscapeType::River && (zone==SZ::Water || zone==SZ::Surface)) {
        y=reflectPath(o.y+v*.025f*t,.69f,.88f);
        float i=(y-.52f)/.03f;
        return {.5f+.13f*std::sin(i*.36f+l.a[0]),y};
    }
    if(l.type==LandscapeType::Swamp && (zone==SZ::Water || zone==SZ::Surface))
        {
        y=reflectPath(y,LakeWaterFar,LakeWaterNear);
        float edge=lakeEdge(y)*.75f;
        return {reflectPath(x,LakeX-edge,LakeX+edge),y};
    }
    if(l.type==LandscapeType::Coast && (zone==SZ::Water || zone==SZ::Surface))
        return {reflectPath(x,.13f,.87f),reflectPath(y,SeaHorizon+.05f,BeachHorizon-.05f)};
    if(l.type==LandscapeType::Coast) return {reflectPath(x,.13f,.87f),std::clamp(y,BeachHorizon+.025f,.94f)};
    if(l.type==LandscapeType::Village && zone==SZ::Road) {
        y=reflectPath(o.y+v*.035f*t,.72f,.89f);
        return {.50f+(o.x-.50f)*(y-.64f)/.24f,y};
    }
    if(l.type==LandscapeType::River || l.type==LandscapeType::Swamp) {
        if(l.type==LandscapeType::Swamp && o.y>=LakeFront)
            return {reflectPath(x,.10f,.90f),std::clamp(y,LakeFront,LakeBankNear)};
        y=std::clamp(y,l.type==LandscapeType::Swamp?LakeBankFar:.57f,
                     l.type==LandscapeType::Swamp?LakeBankNear:.94f);
        return bankPosition(l,x,y,o.x<.5f?false:true);
    }
    if((openGround(l.type) || l.type==LandscapeType::Desert) && zone==SZ::Ground)
        return {reflectPath(x,.13f,.87f),std::clamp(y,OpenGroundHorizon+.025f,OpenGroundNear)};
    return {reflectPath(x,.13f,.87f),std::max(.55f,std::min(y,.90f))};
}

// Fade objects that no longer belong to the scene; do not resurrect them.
static void reconcileObjects(std::vector<Obj>& objects,const Landscape& l,bool moved) {
    for(auto& o:objects) {
        if(objectWeight(o.kind,l)==0) o.life=std::min(o.life,o.age+.35f);
        else if(moved && l.type!=LandscapeType::Empty) {
            Vector2 p=spawnPosition(o.kind,l); o.x=p.x; o.y=p.y; o.motionAge=0;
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

// Shared wind field: stable spatial phase, stronger movement in precipitation.
static float windStrength(const Landscape& l) {
    switch(l.weather) {
        case Weather::Rain: return 1.8f;
        case Weather::Cloudy: return 1.25f;
        case Weather::Snow: return .85f;
        case Weather::Fog: return .25f;
        default: return .65f;
    }
}
static float windSway(const Landscape& l,float t,float x) {
    return windStrength(l)*(.72f*sin(t*1.35f+x*9.f)+.28f*sin(t*2.7f+x*17.f));
}
static Color windowColor(const Landscape& l,int building,int window) {
    if(l.daytime==Daytime::Night || l.daytime==Daytime::Evening)
        return (building*7+window*3)%5<3?C(255,218,122):C(55,69,91);
    return C(174,209,224);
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
static void background(const Landscape& l, int w, int h, float t) {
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

// Weather is deterministic per frame; no random calls in the render loop.
static void atmosphere(const Landscape& l,int w,int h,float t) {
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

// Streaming stereo mixer. All synthesis and voice changes run on the game thread.
// Individual procedural sound profiles; index matches catalog and art().
enum class SoundFamily { Growl, Call, Bird, Buzz, Noise, Water, Motor, Bell, Space, Chime };
struct SoundProfile { SoundFamily family; float hz, duration, modulation, repeat; };
static constexpr SoundProfile soundProfiles[]={
    {SoundFamily::Growl, 95.f, 0.650f, 9.f, 7.f}, // Bear
    {SoundFamily::Call, 690.f, 0.230f, 18.f, 0.f}, // Rabbit
    {SoundFamily::Call, 510.f, 0.650f, 4.f, 6.f}, // Cat
    {SoundFamily::Growl, 180.f, 0.420f, 13.f, 5.f}, // Dog
    {SoundFamily::Call, 125.f, 0.850f, 6.f, 9.f}, // Elephant
    {SoundFamily::Call, 150.f, 0.480f, 15.f, 6.f}, // Pig
    {SoundFamily::Call, 105.f, 0.900f, 3.f, 8.f}, // Cow
    {SoundFamily::Bird, 310.f, 0.450f, 9.f, 5.f}, // Duck
    {SoundFamily::Water, 430.f, 0.350f, 8.f, 0.f}, // Fish
    {SoundFamily::Chime, 738.f, 0.420f, 4.f, 0.f}, // Butterfly
    {SoundFamily::Chime, 354.f, 0.240f, 5.f, 0.f}, // Apple
    {SoundFamily::Chime, 522.f, 0.285f, 6.f, 0.f}, // Orange
    {SoundFamily::Chime, 690.f, 0.330f, 7.f, 0.f}, // Banana
    {SoundFamily::Chime, 858.f, 0.375f, 8.f, 0.f}, // Pear
    {SoundFamily::Chime, 474.f, 0.420f, 2.f, 0.f}, // Grapes
    {SoundFamily::Chime, 642.f, 0.240f, 3.f, 0.f}, // Carrot
    {SoundFamily::Chime, 810.f, 0.285f, 4.f, 0.f}, // Tomato
    {SoundFamily::Chime, 426.f, 0.330f, 5.f, 0.f}, // Broccoli
    {SoundFamily::Chime, 594.f, 0.375f, 6.f, 0.f}, // Pumpkin
    {SoundFamily::Chime, 762.f, 0.420f, 7.f, 0.f}, // Eggplant
    {SoundFamily::Motor, 115.f, 0.500f, 9.f, 5.f}, // Car
    {SoundFamily::Space, 740.f, 0.450f, 8.f, 8.f}, // Satellite
    {SoundFamily::Call, 125.f, 0.700f, 9.f, 8.f}, // Camel
    {SoundFamily::Motor, 58.f, 1.100f, 10.f, 0.f}, // Rocket
    {SoundFamily::Bird, 110.f, 0.550f, 14.f, 5.f}, // Frog
    {SoundFamily::Motor, 65.f, 0.650f, 14.f, 6.f}, // Tractor
    {SoundFamily::Growl, 390.f, 0.400f, 18.f, 8.f}, // Fox
    {SoundFamily::Bird, 1050.f, 0.300f, 16.f, 6.f}, // Squirrel
    {SoundFamily::Bird, 290.f, 0.850f, 3.f, 8.f}, // Owl
    {SoundFamily::Call, 340.f, 0.250f, 17.f, 0.f}, // Hedgehog
    {SoundFamily::Growl, 240.f, 0.950f, 3.f, 9.f}, // Wolf
    {SoundFamily::Call, 330.f, 0.550f, 6.f, 8.f}, // Deer
    {SoundFamily::Call, 135.f, 0.800f, 4.f, 9.f}, // Moose
    {SoundFamily::Call, 260.f, 0.600f, 12.f, 6.f}, // Goat
    {SoundFamily::Bird, 1350.f, 0.350f, 9.f, 7.f}, // Marmot
    {SoundFamily::Bird, 920.f, 0.600f, 5.f, 8.f}, // Eagle
    {SoundFamily::Bird, 480.f, 0.500f, 13.f, 5.f}, // Chicken
    {SoundFamily::Bird, 520.f, 0.950f, 5.f, 9.f}, // Rooster
    {SoundFamily::Call, 210.f, 0.650f, 10.f, 7.f}, // Sheep
    {SoundFamily::Call, 310.f, 0.850f, 8.f, 8.f}, // Horse
    {SoundFamily::Bird, 2200.f, 0.200f, 18.f, 6.f}, // Mouse
    {SoundFamily::Bird, 1700.f, 0.350f, 17.f, 4.f}, // Sparrow
    {SoundFamily::Bird, 280.f, 0.650f, 5.f, 6.f}, // Pigeon
    {SoundFamily::Bird, 720.f, 0.650f, 7.f, 7.f}, // Gull
    {SoundFamily::Bird, 430.f, 0.500f, 10.f, 8.f}, // Heron
    {SoundFamily::Bird, 390.f, 0.500f, 6.f, 8.f}, // Swan
    {SoundFamily::Call, 290.f, 0.300f, 13.f, 0.f}, // Beaver
    {SoundFamily::Noise, 850.f, 0.220f, 18.f, 0.f}, // Crab
    {SoundFamily::Water, 240.f, 0.450f, 5.f, 0.f}, // Octopus
    {SoundFamily::Water, 620.f, 0.500f, 3.f, 0.f}, // Jellyfish
    {SoundFamily::Water, 780.f, 0.320f, 9.f, 0.f}, // Seahorse
    {SoundFamily::Bird, 1900.f, 0.550f, 7.f, 6.f}, // Dolphin
    {SoundFamily::Noise, 420.f, 0.250f, 6.f, 0.f}, // Turtle
    {SoundFamily::Noise, 250.f, 0.300f, 4.f, 0.f}, // Snail
    {SoundFamily::Buzz, 180.f, 0.550f, 7.f, 4.f}, // Bee
    {SoundFamily::Chime, 738.f, 0.240f, 8.f, 0.f}, // Ladybug
    {SoundFamily::Buzz, 2600.f, 0.400f, 19.f, 5.f}, // Grasshopper
    {SoundFamily::Buzz, 95.f, 0.400f, 12.f, 6.f}, // Dragonfly
    {SoundFamily::Noise, 700.f, 0.200f, 19.f, 0.f}, // Scorpion
    {SoundFamily::Noise, 900.f, 0.200f, 12.f, 0.f}, // Lizard
    {SoundFamily::Noise, 1400.f, 0.600f, 5.f, 7.f}, // Snake
    {SoundFamily::Call, 430.f, 0.600f, 14.f, 5.f}, // Monkey
    {SoundFamily::Growl, 85.f, 0.800f, 12.f, 8.f}, // Tiger
    {SoundFamily::Bird, 1100.f, 0.550f, 12.f, 5.f}, // Parrot
    {SoundFamily::Bird, 650.f, 0.550f, 8.f, 6.f}, // Toucan
    {SoundFamily::Motor, 85.f, 0.700f, 7.f, 6.f}, // Bus
    {SoundFamily::Bell, 650.f, 0.500f, 5.f, 6.f}, // Tram
    {SoundFamily::Bell, 1050.f, 0.350f, 8.f, 6.f}, // Bicycle
    {SoundFamily::Motor, 150.f, 0.600f, 16.f, 5.f}, // Motorcycle
    {SoundFamily::Motor, 52.f, 0.700f, 18.f, 7.f}, // Combine
    {SoundFamily::Motor, 45.f, 0.800f, 22.f, 5.f}, // Helicopter
    {SoundFamily::Motor, 90.f, 0.850f, 5.f, 7.f}, // Airplane
    {SoundFamily::Bell, 95.f, 0.900f, 2.f, 9.f}, // Ship
    {SoundFamily::Water, 290.f, 0.600f, 4.f, 7.f}, // Sailboat
    {SoundFamily::Water, 190.f, 0.550f, 5.f, 6.f}, // Rowboat
    {SoundFamily::Space, 420.f, 0.700f, 4.f, 9.f}, // SpaceStation
    {SoundFamily::Space, 180.f, 0.450f, 3.f, 0.f}, // Asteroid
    {SoundFamily::Space, 880.f, 0.650f, 4.f, 0.f}, // Comet
    {SoundFamily::Space, 560.f, 0.400f, 11.f, 8.f}, // Astronaut
    {SoundFamily::Chime, 354.f, 0.420f, 4.f, 0.f}, // Snowman
    {SoundFamily::Noise, 650.f, 0.500f, 8.f, 6.f}, // Sled
    {SoundFamily::Chime, 690.f, 0.285f, 6.f, 0.f}, // Mushroom
    {SoundFamily::Chime, 858.f, 0.330f, 7.f, 0.f}, // Flower
    {SoundFamily::Chime, 474.f, 0.375f, 8.f, 0.f}, // Wheat
    {SoundFamily::Chime, 642.f, 0.420f, 2.f, 0.f}, // Strawberry
    {SoundFamily::Chime, 810.f, 0.240f, 3.f, 0.f}, // Watermelon
    {SoundFamily::Chime, 426.f, 0.285f, 4.f, 0.f}, // Pineapple
    {SoundFamily::Chime, 594.f, 0.330f, 5.f, 0.f}, // Cucumber
    {SoundFamily::Chime, 762.f, 0.375f, 6.f, 0.f}, // Corn
    {SoundFamily::Chime, 378.f, 0.420f, 7.f, 0.f}, // Radish
};
static_assert(sizeof(soundProfiles)/sizeof(soundProfiles[0])==OBJECT_COUNT);
static std::vector<float> objectClip(int k,int rate,bool periodic,int variant) {
    const auto& p=soundProfiles[k];
    const float duration=p.duration*(periodic?.85f:1.f)*(variant?1.08f:.96f);
    std::vector<float> pcm(static_cast<size_t>(rate*duration));
    constexpr float tau=6.283185307f;
    unsigned rng=1234567u+static_cast<unsigned>(k)*7919u+(periodic?17u:0u)+static_cast<unsigned>(variant)*104729u;
    float phase=0, low=0;
    for(size_t i=0;i<pcm.size();++i) {
        float t=static_cast<float>(i)/rate,u=static_cast<float>(i)/pcm.size();
        rng=rng*1664525u+1013904223u;
        float noise=static_cast<float>(rng>>8)/8388608.f-1.f;
        low+=.08f*(noise-low);
        float wobble=std::sin(tau*p.modulation*t);
        float sweep=1.f;
        if(p.family==SoundFamily::Bird || p.family==SoundFamily::Water) sweep=.8f+.5f*u+.18f*wobble;
        if(p.family==SoundFamily::Call || p.family==SoundFamily::Growl) sweep=1.15f-.4f*u+.08f*wobble;
        if(p.family==SoundFamily::Motor) sweep=.75f+.45f*u;
        // Distinct call contours, rather than a single oscillator sweep for every animal.
        float pulse=1.f;
        auto syllable=[&](float start,float length) {
            float q=(u-start)/length;
            return q>0 && q<1 ? std::sin(3.14159265f*q) : 0.f;
        };
        switch(k) {
            case 2: sweep=.85f+.55f*std::sin(3.14159265f*u); break; // meow
            case 3: pulse=syllable(0,.43f)+syllable(.52f,.45f); sweep=1.3f-.55f*u; break;
            case 6: sweep=.92f+.12f*std::sin(tau*u); break;
            case 7: case 24: pulse=syllable(0,.42f)+syllable(.50f,.48f); break;
            case 28: pulse=syllable(0,.38f)+syllable(.48f,.50f); sweep=.96f-.12f*u; break;
            case 30: sweep=.75f+.65f*std::sin(3.14159265f*u); break;
            case 37: pulse=syllable(0,.20f)+syllable(.23f,.23f)+syllable(.49f,.50f); break;
            case 39: sweep=1.45f-.85f*u+.12f*wobble; break;
            case 41: case 63: pulse=.25f+.75f*std::abs(std::sin(tau*2.5f*u)); break;
            default: break;
        }
        phase+=tau*p.hz*sweep*(variant?1.045f:.975f)/rate;
        float a=std::sin(phase), b=std::sin(2*phase), c=std::sin(3*phase), v=0;
        switch(p.family) {
            case SoundFamily::Growl: v=(.55f*a+.22f*b+.12f*c+.25f*low)*(.65f+.35f*wobble); break;
            case SoundFamily::Call: v=(.65f*a+.24f*b+.11f*c)*(.75f+.25f*wobble); break;
            case SoundFamily::Bird: v=(.8f*a+.2f*b)*(.5f+.5f*wobble); break;
            case SoundFamily::Buzz: v=(.55f*a+.25f*b+.15f*c)*(.65f+.35f*wobble); break;
            case SoundFamily::Noise: v=(noise-low)*(.45f+.35f*wobble); break;
            case SoundFamily::Water: v=(.65f*a+.2f*low)*(.5f+.5f*wobble); break;
            case SoundFamily::Motor: v=(.45f*a+.25f*b+.15f*c+.3f*low)*(.7f+.3f*wobble); break;
            case SoundFamily::Bell: v=(.65f*a+.25f*std::sin(phase*2.41f))*std::exp(-3.f*u); break;
            case SoundFamily::Space: v=.65f*std::sin(phase+1.4f*wobble)+.2f*std::sin(phase*1.5f); break;
            case SoundFamily::Chime: v=(.65f*a+.25f*std::sin(phase*1.5f))*std::exp(-3.f*u); break;
        }
        float env=std::min(1.f,t/.018f)*std::min(1.f,(duration-t)/.065f);
        pcm[i]=v*env*pulse*(periodic?.13f:.30f);
    }
    return pcm;
}

class AudioEngine {
public:
    enum Layer { Music, Ambience, WeatherLayer, Objects, LayerCount };
    static constexpr int Rate=44100, Frames=2048, MaxVoices=24;
    using Clip=std::vector<float>;
private:
    struct Voice { const Clip* clip=nullptr; double pos=0; float left=0,right=0, rate=1, filter=1, state=0; };
    struct Bed { const Clip* clip=nullptr; size_t pos=0; float gain=0; double phase=0; };
    // One slot per possible world clip, including rapid revisits.
    struct Track { std::array<Bed,13> slots{}; const Clip* selected=nullptr; };
    std::array<float,3> filtered{}, cutoff{{1,1,1}}, cutoffTarget{{1,1,1}};
    static constexpr int DelayL=1499, DelayR=2203;
    std::array<float,DelayL> delayL{};
    std::array<float,DelayR> delayR{};
    int delayIndexL=0,delayIndexR=0;
    float wet=0,wetTarget=0,feedback=.25f,feedbackTarget=.25f;
    static float coefficient(float hz) { return 1.f-std::exp(-6.2831853f*hz/Rate); }
    std::array<std::array<Clip,2>,OBJECT_COUNT> clips{}, calls{};
    unsigned variation=0;
    std::array<Voice,MaxVoices> voices{};
    std::array<Track,3> beds{};
    std::array<float,LayerCount> gains{{.22f,.18f,.18f,.65f}};
    std::array<float,LayerCount> targets=gains;
    std::array<float,Frames*2> buffer{};
    AudioStream stream{};
    bool ready=false;
    float limiter=1;
    float tempo=.5f, tempoTarget=.5f;
    std::array<float,3> arrangement{{1,1,1}}, arrangementTarget=arrangement;
    static float bedSample(Bed& b) {
        if(!b.clip || b.clip->empty()) return 0;
        float v=(*b.clip)[b.pos];
        b.pos=(b.pos+1)%b.clip->size();
        return v*b.gain;
    }
    float musicSample(Bed& b) {
        const auto& c=*b.clip;
        size_t n=c.size()/3;
        if(!n) return 0;
        size_t a=static_cast<size_t>(b.phase), z=(a+1)%n;
        float u=static_cast<float>(b.phase-a), v=0;
        for(size_t j=0;j<3;j++)
            v+=arrangement[j]*(c[j*n+a]+u*(c[j*n+z]-c[j*n+a]));
        b.phase+=tempo;
        if(b.phase>=n) b.phase-=n;
        return v*b.gain;
    }
    void render() {
        constexpr float fadeStep=1.f/(Rate*2.5f);
        constexpr float gainStep=1.f/(Rate*.15f);
        for(int i=0;i<Frames;i++) {
            float left=0,right=0;
            tempo+=(tempoTarget-tempo)*.00008f;
            for(int j=0;j<3;j++) arrangement[j]+=(arrangementTarget[j]-arrangement[j])*.00008f;
            for(int j=0;j<LayerCount;j++)
                gains[j]+=std::clamp(targets[j]-gains[j],-gainStep,gainStep);
            for(int j=0;j<3;j++) {
                auto& t=beds[j];
                float v=0;
                for(auto& bed:t.slots) if(bed.clip) {
                    float target=bed.clip==t.selected?1.f:0.f;
                    bed.gain+=std::clamp(target-bed.gain,-fadeStep,fadeStep);
                    v+=j==Music?musicSample(bed):bedSample(bed);
                    if(target==0 && bed.gain<=0) bed={};
                }
                cutoff[j]+=(cutoffTarget[j]-cutoff[j])*.00015f;
                filtered[j]+=cutoff[j]*(v-filtered[j]);
                v=filtered[j]*gains[j];
                left+=v; right+=v;
            }
            for(auto& v:voices) if(v.clip) {
                size_t a=static_cast<size_t>(v.pos), b=std::min(a+1,v.clip->size()-1);
                float u=static_cast<float>(v.pos-a);
                float sample=(*v.clip)[a]+u*((*v.clip)[b]-(*v.clip)[a]);
                v.pos+=v.rate;
                v.state+=v.filter*(sample-v.state);
                float x=v.state*gains[Objects];
                left+=x*v.left; right+=x*v.right;
                if(v.pos>=v.clip->size()) v={};
            }
            // Short stereo feedback delays, with bounded feedback and smooth wet mix.
            wet+=(wetTarget-wet)*.00015f;
            feedback+=(feedbackTarget-feedback)*.00015f;
            float echoL=delayL[delayIndexL],echoR=delayR[delayIndexR];
            delayL[delayIndexL]=left+echoR*feedback;
            delayR[delayIndexR]=right+echoL*feedback;
            delayIndexL=(delayIndexL+1)%DelayL;
            delayIndexR=(delayIndexR+1)%DelayR;
            left+=wet*echoL; right+=wet*echoR;
            float peak=std::max(std::abs(left),std::abs(right));
            float desired=peak>.85f?.85f/peak:1.f;
            limiter=std::min(desired,limiter+(1.f-limiter)*.0002f);
            buffer[2*i]=left*limiter; buffer[2*i+1]=right*limiter;
        }
    }
public:
    bool start() {
        if(ready) return true;
        if(!IsAudioDeviceReady()) return false;
        for(int k=0;k<OBJECT_COUNT;k++) {
            for(int variant=0;variant<2;variant++) {
                clips[k][variant]=objectClip(k,Rate,false,variant);
                if(soundProfiles[k].repeat>0) calls[k][variant]=objectClip(k,Rate,true,variant);
            }
        }
        SetAudioStreamBufferSizeDefault(Frames);
        stream=LoadAudioStream(Rate,32,2);
        if(!stream.buffer) return false;
        ready=true;
        PlayAudioStream(stream);
        update();
        return true;
    }
    int activeVoices() const {
        return static_cast<int>(std::count_if(voices.begin(),voices.end(),[](const Voice& v){return v.clip!=nullptr;}));
    }
    int activeBeds() const {
        int n=0; for(const auto& t:beds) for(const auto& b:t.slots) if(b.clip) ++n;
        return n;
    }
    size_t pcmBytes() const {
        size_t n=0; for(const auto& bank:clips) for(const auto& c:bank) n+=c.capacity()*sizeof(float);
        for(const auto& bank:calls) for(const auto& c:bank) n+=c.capacity()*sizeof(float);
        return n;
    }
    int blocksLastUpdate=0;
    struct BlockTiming { double time=0, ms=0; };
    std::array<BlockTiming,256> blockTimings{};
    size_t blockCursor=0;
    void blockStats(double now,double& mean,double& peak,int& count) const {
        mean=peak=0; count=0;
        for(const auto& b:blockTimings) if(b.time>0 && now-b.time<=4.0) {
            mean+=b.ms; peak=std::max(peak,b.ms); ++count;
        }
        if(count) mean/=count;
    }
    bool available() const { return ready; }
    void setGain(Layer layer,float gain) { targets[layer]=std::clamp(gain,0.f,1.f); }
    // Future ambience/music clips must remain alive and immutable until stop().
    // Null fades the layer out. Repeated selection of the same clip is a no-op.
    void setBed(Layer layer,const Clip* clip) {
        if(layer>=Objects) return;
        auto& t=beds[layer];
        if(t.selected==clip) return;
        if(clip && !clip->empty()) {
            auto existing=std::find_if(t.slots.begin(),t.slots.end(),[&](const Bed& b){return b.clip==clip;});
            if(existing==t.slots.end()) {
                auto free=std::find_if(t.slots.begin(),t.slots.end(),[](const Bed& b){return !b.clip;});
                if(free==t.slots.end()) return; // Capacity covers all 13 world themes.
                *free={clip,0,0};
            }
        } else clip=nullptr;
        t.selected=clip;
    }
    void setArrangement(float speed,float harmony,float melody,float detail) {
        tempoTarget=.5f*std::clamp(speed,.6f,1.1f);
        arrangementTarget={harmony,melody,detail};
    }
    void setAcoustics(float musicHz,float ambienceHz,float weatherHz,float amount,float decay) {
        cutoffTarget={coefficient(musicHz),coefficient(ambienceHz),coefficient(weatherHz)};
        wetTarget=std::clamp(amount,0.f,.25f);
        feedbackTarget=std::clamp(decay,0.f,.65f);
    }
    void play(int k,float x,float depth,float speed,bool periodic=false) {
        if(!ready || k<0 || k>=OBJECT_COUNT) return;
        const unsigned variant=(variation++ ^ static_cast<unsigned>(k))&1u;
        const auto& clip=periodic?calls[k][variant]:clips[k][variant];
        if(clip.empty()) return;
        if(periodic && std::count_if(voices.begin(),voices.end(),[](const Voice& v){return v.clip!=nullptr;})>=6) return;
        auto it=std::find_if(voices.begin(),voices.end(),[](const Voice& v){return !v.clip;});
        if(it==voices.end()) return;
        float pan=std::clamp(x,0.f,1.f);
        depth=std::clamp(depth,0.f,1.f);
        float gain=.48f+.52f*depth;
        float rate=soundProfiles[k].family==SoundFamily::Motor?std::clamp(speed,.75f,1.25f):1.f;
        *it={&clip,0,gain*std::sqrt(1.f-pan),gain*std::sqrt(pan),rate,
             coefficient(2500.f+15500.f*depth),0};
    }
    void update() {
        blocksLastUpdate=0;
        if(!ready) return;
        // Raylib uses two sub-buffers. Bound work even after a stalled frame.
        for(int i=0;i<2 && IsAudioStreamProcessed(stream);i++) {
            const double begin=GetTime();
            render(); UpdateAudioStream(stream,buffer.data(),Frames); ++blocksLastUpdate;
            const double end=GetTime();
            blockTimings[blockCursor]={end,(end-begin)*1000.0};
            blockCursor=(blockCursor+1)%blockTimings.size();
        }
    }
    void stop() {
        if(!ready) return;
        StopAudioStream(stream); UnloadAudioStream(stream);
        ready=false; voices={}; beds={};
        delayL={}; delayR={}; filtered={}; delayIndexL=delayIndexR=0;
        wet=wetTarget=0; feedback=feedbackTarget=.25f; limiter=1;
        cutoff=cutoffTarget={1,1,1};
        tempo=tempoTarget=.5f; arrangement=arrangementTarget={1,1,1};
    }
};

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
// Background-only crossfade. The previous composited frame is retained on
// interruption, so rapid changes do not restart from an obsolete landscape.
class SceneTransition {
    RenderTexture2D current{}, previous{};
    Landscape last{};
    int width=0,height=0;
    float elapsed=0;
    bool valid=false;
    static constexpr float Duration=.65f;
    static void blit(RenderTexture2D target,int w,int h,float alpha) {
        DrawTextureRec(target.texture,{0,0,float(w),-float(h)},{0,0},Fade(WHITE,alpha));
    }
public:
    void release() {
        if(current.id) UnloadRenderTexture(current);
        if(previous.id) UnloadRenderTexture(previous);
        current={}; previous={}; valid=false;
    }
    void prepare(const Landscape& l,int w,int h,float t,float dt) {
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
    void draw(const Landscape& l,int w,int h,float t) const {
        if(valid && current.id) blit(current,w,h,1.f);
        else { background(l,w,h,t); atmosphere(l,w,h,t); }
    }
};

static float perspective(const Landscape& l,SpawnZone zone,float y) {
    if(l.type==LandscapeType::Empty || l.type==LandscapeType::Space || zone==SZ::Space) return 1.f;
    if(zone==SZ::Air) return .85f+.25f*std::clamp((y-.19f)/.31f,0.f,1.f);
    if(l.type==LandscapeType::Coast) {
        bool water=zone==SZ::Water || zone==SZ::Surface;
        float lo=water?SeaHorizon+.07f:BeachHorizon+.07f, hi=water?BeachHorizon-.07f:.91f;
        return .72f+.55f*std::clamp((y-lo)/(hi-lo),0.f,1.f);
    }
    if((openGround(l.type) || l.type==LandscapeType::Desert) && zone==SZ::Ground)
        return .72f+.55f*std::clamp((y-OpenGroundFar)/(OpenGroundNear-OpenGroundFar),0.f,1.f);
    return .72f+.55f*std::clamp((y-.52f)/.38f,0.f,1.f);
}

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

// Soft contact shadows and stylized water reflections, not collision geometry.
static void contactEffect(const Landscape& l,SpawnZone zone,Vector2 p,float scale,float alpha,int w,int h,float t) {
    if(l.type==LandscapeType::Empty || l.type==LandscapeType::Space || zone==SZ::Space || zone==SZ::Air || zone==SZ::Water) return;
    if(zone==SZ::Surface) {
        if((l.type==LandscapeType::River || l.type==LandscapeType::Swamp) && l.season==Season::Winter) return;
        if(l.type!=LandscapeType::Coast && l.type!=LandscapeType::River && l.type!=LandscapeType::Swamp) return;
        for(int i=0;i<3;i++) {
            float y=p.y+scale/h*(.32f+i*.12f);
            float x=p.x+scale/w*.08f*std::sin(t*3+i);
            float radius=scale*(.48f-i*.10f);
            // Keep the entire ripple within a conservative water boundary.
            float edge=radius/w;
            if(l.type==LandscapeType::Coast && y+.004f>BeachHorizon) continue;
            if(l.type==LandscapeType::River) {
                float k=(y-.52f)/.03f, center=.5f+.13f*std::sin(k*.36f+l.a[0]);
                if(y>.97f || std::abs(x-center)+edge>.035f+k*.009f) continue;
            }
            if(l.type==LandscapeType::Swamp && (y>=LakeY+LakeRY || std::abs(x-LakeX)+edge>lakeEdge(y+.004f))) continue;
            DrawEllipse(int(x*w),int(y*h),radius,std::max(1.f,scale*.045f),Fade(RAYWHITE,alpha*(.22f-i*.05f)));
        }
        return;
    }
    float strength=l.daytime==Daytime::Night?.12f:.24f;
    if(l.weather!=Weather::Clear) strength*=.65f;
    float offset=l.daytime==Daytime::Morning?-.18f:l.daytime==Daytime::Evening?.18f:0.f;
    DrawEllipse(int(p.x*w+scale*offset),int(p.y*h+scale*.65f),scale*.55f,scale*.12f,Fade(BLACK,alpha*strength));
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
                for(auto& o:objects) {
                    Vector2 p=motionPosition(o,land); o.x=p.x; o.y=p.y; o.motionAge=0;
                }
                land.change(LandscapeType::Empty);
                continue;
            }
            int k=chooseObject(land);
            if(k<0) continue;
            Vector2 p=spawnPosition(k,land);
            if (objects.size()>=100)objects.erase(objects.begin());
            objects.push_back({k, p.x, p.y, R(.055, .105), 0, R(12, 24), R(0, 6.28),
                0, GetRandomValue(0,1)?1.f:-1.f, R(.75f,1.25f)});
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
        for (auto &o:objects) { o.age+=dt; o.motionAge+=dt; }
        objects.erase(std::remove_if(objects.begin(), objects.end(), [](const Obj&o) {
            return o.age>=o.life;
        }), objects.end());

        // Render background and objects
        const double bgBegin=GetTime();
        sceneTransition.prepare(land,w,h,clock,dt);
        BeginDrawing();
        sceneTransition.draw(land,w,h,clock);
        diag.background=GetTime()-bgBegin;
        const double objectsBegin=GetTime();
        struct RenderItem { const Obj* object; Vector2 position; };
        std::array<RenderItem,100> order{};
        size_t count=0;
        for(const auto& o:objects) order[count++]={&o,motionPosition(o,land)};
        std::stable_sort(order.begin(),order.begin()+count,[](const RenderItem& a,const RenderItem& b) {
            return a.position.y<b.position.y;
        });
        if(land.type==LandscapeType::Swamp) BeginScissorMode(0,0,w,std::max(0,h-StatusHeight));
        for(size_t i=0;i<count;i++) {
            const auto& o=*order[i].object;
            float a=std::min({1.f, o.age/.3f, (o.life-o.age)/.35f});
            float scale=std::min(w, h)*o.size*(.55f+.45f*std::min(1.f, o.age/.3f));
            Vector2 p=order[i].position;
            const auto zone=catalog[o.kind].zone;
            scale*=perspective(land,zone,p.y);
            // Reserve room for the sprite and its contact shadow above the status strip.
            if(land.type==LandscapeType::Swamp && zone!=SZ::Air && zone!=SZ::Space)
                scale=std::min(scale,std::max(1.f,(h-StatusHeight-p.y*h)/1.1f));
            contactEffect(land,zone,p,scale,a,w,h,clock);
            Obj future=o;
            future.motionAge+=.025f;
            float dx=motionPosition(future,land).x-p.x;
            float facing=dx<0?-1.f:1.f;
            // These sprites are drawn facing left; symmetric/front-facing art stays fixed.
            switch(o.kind) {
                case 8: case 27: facing=-facing; break;
                case 7: case 20: case 22: case 25: case 29: case 35:
                case 36: case 37: case 38: case 39: case 40: case 41:
                case 42: case 43: case 44: case 45: case 50: case 51:
                case 52: case 53: case 54: case 56: case 59: case 60:
                case 63: case 64: case 67: case 68: case 69: case 70: case 71: break;
                default: facing=1.f; break;
            }
            art(o.kind, p.x*w, p.y*h, scale, a, clock+o.phase,
                facing,o.motionAge*o.speed*9.f);
        }
        if(land.type==LandscapeType::Swamp) EndScissorMode();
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
