#pragma once
#include <string>
using namespace std;

struct LevelDefinition{
 int act=0,level=0;
 unsigned int seed=0;
 string title,description;
 int initialValues[32]={},initialCount=0;
 int secondaryValues[32]={},secondaryCount=0;
};

class LevelRepository{
public:
 bool load(int act,int level,LevelDefinition& definition) const;
};