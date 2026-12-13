#pragma once

struct Obj {
    int kind;
    float x, y, size, age, life, phase;
    float motionAge=0;
    float direction=1;
    float speed=1;
    float nextCall=0;
};

// Named landscape types; Count is a sentinel, not a drawable scene.
enum class LandscapeType {
    Empty = -1, Forest, Meadow, Coast, Mountains, WinterForest,
    Village, City, Swamp, WheatField, River, Desert, Jungle, Space, Count
};

enum class Season { Spring, Summer, Autumn, Winter, Count };
enum class Daytime { Morning, Day, Evening, Night, Count };
enum class Weather { Clear, Cloudy, Rain, Snow, Fog, Count };

enum class ObjectCategory { Animal, Insect, Fruit, Vegetable, Vehicle, Spacecraft, Plant, Nature };
enum class SpawnZone { Ground, Air, Water, Surface, Road, Space };
constexpr int LANDSCAPE_COUNT=static_cast<int>(LandscapeType::Count);
