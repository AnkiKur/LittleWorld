#pragma once
#include "world/landscape.h"
#include "raylib.h"

Color groundColor(const Landscape& l, Color summer);
Color leafColor(const Landscape& l, Color summer);
Color skyColor(const Landscape& l);
float windStrength(const Landscape& l);
float windSway(const Landscape& l,float t,float x);
Color windowColor(const Landscape& l,int building,int window);
