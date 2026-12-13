#pragma once
#include "raylib.h"
#include "objects/catalog.h"
#include <array>
#include <vector>
#include <cstddef>
#include <functional>

class AudioEngine {
public:
    enum Layer { Music, Ambience, WeatherLayer, Objects, LayerCount };
    static constexpr int Rate=44100, Frames=2048, MaxVoices=24;
    using Clip=std::vector<float>;
private:
    struct Voice { const Clip* clip=nullptr; double pos=0; float left=0,right=0, rate=1, filter=1, state=0; };
    struct Bed { const Clip* clip=nullptr; std::size_t pos=0; float gain=0; double phase=0; };
    // One slot per possible world clip, including rapid revisits.
    struct Track { std::array<Bed,13> slots{}; const Clip* selected=nullptr; };
    std::array<float,3> filtered{}, cutoff{{1,1,1}}, cutoffTarget{{1,1,1}};
    static constexpr int DelayL=1499, DelayR=2203;
    std::array<float,DelayL> delayL{};
    std::array<float,DelayR> delayR{};
    int delayIndexL=0,delayIndexR=0;
    float wet=0,wetTarget=0,feedback=.25f,feedbackTarget=.25f;
    static float coefficient(float hz);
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
    static float bedSample(Bed& b);
    float musicSample(Bed& b);
    void render();
public:
    bool start(const std::function<void()>& progress = {});
    int activeVoices() const;
    int activeBeds() const;
    std::size_t pcmBytes() const;
    int blocksLastUpdate=0;
    struct BlockTiming { double time=0, ms=0; };
    std::array<BlockTiming,256> blockTimings{};
    std::size_t blockCursor=0;
    void blockStats(double now,double& mean,double& peak,int& count) const;
    bool available() const;
    void setGain(Layer layer,float gain);
    // Future ambience/music clips must remain alive and immutable until stop().
    // Null fades the layer out. Repeated selection of the same clip is a no-op.
    void setBed(Layer layer,const Clip* clip);
    void setArrangement(float speed,float harmony,float melody,float detail);
    void setAcoustics(float musicHz,float ambienceHz,float weatherHz,float amount,float decay);
    void play(int k,float x,float depth,float speed,bool periodic=false);
    void update();
    void stop();
};
