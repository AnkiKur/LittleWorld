#pragma once
#include "core/types.h"
#include <array>

// Object catalog: order matches art() and the existing sound bank.
// Landscape columns: Forest, Meadow, Coast, Mountains, WinterForest,
// Village, City, Swamp, WheatField, River, Desert, Jungle, Space.
struct ObjectDefinition {
    const char* name;
    ObjectCategory category;
    SpawnZone zone;
    bool winterAllowed;
    std::array<int, LANDSCAPE_COUNT> weights;
};
using OC=ObjectCategory;
using SZ=SpawnZone;
constexpr int OBJECT_COUNT=90;
extern const ObjectDefinition catalog[OBJECT_COUNT];
