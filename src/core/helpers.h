#pragma once
#include "raylib.h"

inline float R(float a, float b) {
    return a+(b-a)*GetRandomValue(0, 10000)/10000.f;
}
inline Color C(int r, int g, int b) {
    return Color{(unsigned char)r, (unsigned char)g, (unsigned char)b, 255};
}
