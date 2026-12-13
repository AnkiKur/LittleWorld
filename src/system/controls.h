#pragma once
#include <vector>
#include "core/types.h"
class Diagnostics;
class AudioEngine;
struct Landscape;

class Controls {
    static constexpr double ExitHoldSeconds=3.0;
    double escapeHoldStart=-1;
    float esc=0;
    double helpUntil=0, diagnosticHoldStart=-1;
    bool diagnosticHoldConsumed=false;
public:
    bool update(float dt,float clock,std::vector<Obj>& objects,Landscape& land,Diagnostics& diag,AudioEngine& mixer,bool audio,float& lastSound);
    void draw(int w,int h) const;
};
