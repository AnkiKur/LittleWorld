#pragma once
#include "core/types.h"
#include "world/landscape.h"
#include <vector>

float perspective(const Landscape& l,SpawnZone zone,float y);
void drawObjects(const std::vector<Obj>& objects,const Landscape& land,int w,int h,float clock);
