#pragma once
#include "core/types.h"
#include "raylib.h"
#include <vector>
struct Landscape;
int objectWeight(int k,const Landscape& l);
int chooseObject(const Landscape& l);
Vector2 spawnPosition(int k,const Landscape& l);
void reconcileObjects(std::vector<Obj>& objects,const Landscape& l,bool moved);
void fadeObjects(std::vector<Obj>& objects);
void reanchorObjects(std::vector<Obj>& objects,const Landscape& land);
Obj& addObject(std::vector<Obj>& objects,int k,Vector2 p);
void updateObjects(std::vector<Obj>& objects,float dt);
