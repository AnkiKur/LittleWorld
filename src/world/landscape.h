#pragma once
#include "core/types.h"
#include <array>

bool seasonal(LandscapeType type);
bool atmospheric(LandscapeType type);
bool weatherAllowed(LandscapeType type, Season season, Weather weather);

// Landscape state and randomization
struct Landscape {
    LandscapeType type=LandscapeType::Empty;
    Season season=Season::Summer;
    Daytime daytime=Daytime::Day;
    Weather weather=Weather::Clear;
    std::array<float, 24> a{};
    void validate();
    void nextSeason();
    void nextDaytime();
    void nextWeather();
    void change(LandscapeType n);
};
