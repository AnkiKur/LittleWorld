#include "world/landscape.h"
#include "core/helpers.h"

// Simplified climate rules, indexed by named landscape rather than numeric IDs.
bool seasonal(LandscapeType type) {
    return type!=LandscapeType::Empty && type!=LandscapeType::Space &&
           type!=LandscapeType::Desert &&
           type!=LandscapeType::Jungle;
}
bool atmospheric(LandscapeType type) {
    return type!=LandscapeType::Empty && type!=LandscapeType::Space;
}
bool weatherAllowed(LandscapeType type, Season season, Weather weather) {
    if (weather==Weather::Clear) return true;
    if (!atmospheric(type)) return false;
    if (weather==Weather::Snow) return season==Season::Winter || type==LandscapeType::Mountains;
    if (weather==Weather::Rain) return season!=Season::Winter;
    if (weather==Weather::Fog) return type!=LandscapeType::Desert;
    return weather==Weather::Cloudy;
}


void Landscape::validate() {
        if (!seasonal(type)) season=Season::Summer;
        if (!atmospheric(type)) daytime=Daytime::Day;
        if (!weatherAllowed(type,season,weather)) weather=Weather::Clear;
    }

void Landscape::nextSeason() {
        if (seasonal(type)) season=static_cast<Season>((static_cast<int>(season)+1)%static_cast<int>(Season::Count));
        validate();
    }

void Landscape::nextDaytime() {
        if (atmospheric(type)) daytime=static_cast<Daytime>((static_cast<int>(daytime)+1)%static_cast<int>(Daytime::Count));
    }

void Landscape::nextWeather() {
        do {
            weather=static_cast<Weather>((static_cast<int>(weather)+1)%static_cast<int>(Weather::Count));
        } while (!weatherAllowed(type,season,weather));
    }

void Landscape::change(LandscapeType n) {
        type=n;
        if (n==LandscapeType::WinterForest) season=Season::Winter;
        if (n==LandscapeType::Empty) { season=Season::Summer; daytime=Daytime::Day; weather=Weather::Clear; }
        validate();
        for (auto &v:a)v=R(0, 1);
    }
