#pragma once
#include <array>
#include <cstddef>
#include "world/landscape.h"
class AudioEngine;
class WorldAudio;

// Main-thread timings: GPU execution and presentation are not isolated here.
struct Diagnostics {
    bool visible=false, unlimited=false;
    std::array<float,240> frames{};
    std::size_t cursor=0,count=0;
    double audio=0,background=0,objects=0,startup=0,started=0;
    void record(float ms);
    void draw(int w,int h,const Landscape& l,std::size_t objectCount,const AudioEngine& mixer,const WorldAudio& world) const;
};
