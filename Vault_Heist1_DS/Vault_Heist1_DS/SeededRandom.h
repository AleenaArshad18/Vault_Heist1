#pragma once
#include <random>
using namespace std;


class SeededRandom
{
 mt19937 engine;
 unsigned int seedValue;

public:
 explicit SeededRandom(unsigned int seed=20261205u);
 void setSeed(unsigned int seed);
 unsigned int getSeed() const;
 int nextInt(int minimum,int maximum);
 bool nextBool();
};