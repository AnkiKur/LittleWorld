#pragma once
#include "objects/catalog.h"
#include <vector>

enum class SoundFamily { Growl, Call, Bird, Buzz, Noise, Water, Motor, Bell, Space, Chime };
struct SoundProfile { SoundFamily family; float hz, duration, modulation, repeat; };
extern const SoundProfile soundProfiles[OBJECT_COUNT];
std::vector<float> objectClip(int k,int rate,bool periodic,int variant);
