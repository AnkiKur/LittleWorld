#include "world/environment.h"
#include "core/helpers.h"
#include <cmath>

// Seasonal palette helpers: only terrain and vegetation are recolored.
Color groundColor(const Landscape& l, Color summer) {
    switch (l.season) {
        case Season::Spring: return C(164,205,119);
        case Season::Autumn: return C(188,157,99);
        case Season::Winter: return C(239,247,252);
        default: return summer;
    }
}
Color leafColor(const Landscape& l, Color summer) {
    if (l.season==Season::Spring) return C(116,183,91);
    if (l.season==Season::Autumn) return C(207,133,54);
    return summer;
}
Color skyColor(const Landscape& l) {
    switch (l.daytime) {
        case Daytime::Morning: return C(231,207,191);
        case Daytime::Evening: return C(235,166,135);
        case Daytime::Night: return C(35,49,85);
        default: return C(174,219,241);
    }
}

// Shared wind field: stable spatial phase, stronger movement in precipitation.
float windStrength(const Landscape& l) {
    switch(l.weather) {
        case Weather::Rain: return 1.8f;
        case Weather::Cloudy: return 1.25f;
        case Weather::Snow: return .85f;
        case Weather::Fog: return .25f;
        default: return .65f;
    }
}
float windSway(const Landscape& l,float t,float x) {
    return windStrength(l)*(.72f*sin(t*1.35f+x*9.f)+.28f*sin(t*2.7f+x*17.f));
}
Color windowColor(const Landscape& l,int building,int window) {
    if(l.daytime==Daytime::Night || l.daytime==Daytime::Evening)
        return (building*7+window*3)%5<3?C(255,218,122):C(55,69,91);
    return C(174,209,224);
}
