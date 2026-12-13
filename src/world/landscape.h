#pragma once
#include "core/types.h"
#include "core/helpers.h"
#include <array>

// Simplified climate rules, indexed by named landscape rather than numeric IDs.
inline bool seasonal(LandscapeType type) {
    return type!=LandscapeType::Empty && type!=LandscapeType::Space &&
           type!=LandscapeType::Desert &&
           type!=LandscapeType::Jungle;
}
inline bool atmospheric(LandscapeType type) {
    return type!=LandscapeType::Empty && type!=LandscapeType::Space;
}
inline bool weatherAllowed(LandscapeType type, Season season, Weather weather) {
    if (weather==Weather::Clear) return true;
    if (!atmospheric(type)) return false;
    if (weather==Weather::Snow) return season==Season::Winter || type==LandscapeType::Mountains;
    if (weather==Weather::Rain) return season!=Season::Winter;
    if (weather==Weather::Fog) return type!=LandscapeType::Desert;
    return weather==Weather::Cloudy;
}

// Landscape state and randomization
struct Landscape {
    LandscapeType type=LandscapeType::Empty;
    Season season=Season::Summer;
    Daytime daytime=Daytime::Day;
    Weather weather=Weather::Clear;
    std::array<float, 24> a{};
    void validate() {
        if (!seasonal(type)) season=Season::Summer;
        if (!atmospheric(type)) daytime=Daytime::Day;
        if (!weatherAllowed(type,season,weather)) weather=Weather::Clear;
    }
    void nextSeason() {
        if (seasonal(type)) season=static_cast<Season>((static_cast<int>(season)+1)%static_cast<int>(Season::Count));
        validate();
    }
    void nextDaytime() {
        if (atmospheric(type)) daytime=static_cast<Daytime>((static_cast<int>(daytime)+1)%static_cast<int>(Daytime::Count));
    }
    void nextWeather() {
        do {
            weather=static_cast<Weather>((static_cast<int>(weather)+1)%static_cast<int>(Weather::Count));
        } while (!weatherAllowed(type,season,weather));
    }
    void change(LandscapeType n) {
        type=n;
        if (n==LandscapeType::WinterForest) season=Season::Winter;
        if (n==LandscapeType::Empty) { season=Season::Summer; daytime=Daytime::Day; weather=Weather::Clear; }
        validate();
        for (auto &v:a)v=R(0, 1);
    }
};
