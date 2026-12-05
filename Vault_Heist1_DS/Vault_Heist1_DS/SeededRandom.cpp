#include "SeededRandom.h"

SeededRandom::SeededRandom(unsigned int seed):engine(seed),seedValue(seed){
}

void SeededRandom::setSeed(unsigned int seed){
	seedValue=seed;
	engine.seed(seed);
}

unsigned int SeededRandom::getSeed() const{
	return seedValue;
}

int SeededRandom::nextInt(int minimum,int maximum){
	if(minimum>maximum){
		int t=minimum;
		minimum=maximum;
		maximum=t;
	}
	std::uniform_int_distribution<int> d(minimum,maximum);
	return d(engine);
}

bool SeededRandom::nextBool(){
	return nextInt(0,1)==1;
}