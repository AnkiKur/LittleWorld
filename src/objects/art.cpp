#include "objects/art.h"
#include "raylib.h"
#include "core/helpers.h"
#include <cmath>
#include <algorithm>

// Object artwork (catalog order)
void art(int k, float x, float y, float s, float alpha, float t, float facing, float gait) {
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
