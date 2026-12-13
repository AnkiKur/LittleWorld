#pragma once
#include "audio/engine.h"
namespace world_audio_detail {
    struct Profile { int root, tempo, timbre; float wind, water, birds, hum; };
    inline constexpr Profile profiles[13]={
        {60,76,0,.25f,0,.65f,0}, {65,96,1,.22f,0,.7f,0},
        {62,66,2,.25f,.85f,.18f,0}, {55,60,3,.75f,0,.12f,0},
        {67,64,4,.45f,0,.08f,0}, {60,88,2,.18f,0,.35f,.12f},
        {58,90,5,.12f,0,.08f,.65f}, {57,72,1,.12f,.25f,.5f,0},
        {64,82,2,.55f,0,.25f,0}, {62,72,5,.15f,.7f,.3f,0},
        {57,68,2,.8f,0,0,0}, {65,100,1,.2f,.15f,.9f,0},
        {48,52,3,0,0,0,0}
    };
using Clip=AudioEngine::Clip;
inline constexpr int Rate=AudioEngine::Rate, MusicRate=Rate/2;
inline constexpr float Tau=6.28318530718f;
Clip score(const Profile& p,int id);
Clip nature(const Profile& p,int id);
Clip weatherLoop(int w);
}
