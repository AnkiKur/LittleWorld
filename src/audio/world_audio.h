#pragma once
#include "audio/engine.h"
#include "world/landscape.h"

class WorldAudio {
    using Clip=AudioEngine::Clip;
    std::array<Clip,13> scores, surroundings;
    std::array<Clip,5> weather;
public:
    void start(const std::function<void()>& progress = {});
    std::size_t pcmBytes() const;
    void update(AudioEngine& mixer,const Landscape& l);
};
float acousticDepth(const Landscape& l,int k,float y);
float callInterval(int k,const Landscape& l);
