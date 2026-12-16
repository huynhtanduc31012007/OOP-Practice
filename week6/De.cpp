#include "De.h"

De::De() : GS("Ee ee", 10.0f, "De") {}
De::De(string sound, float milklimit, string name) : GS(sound, milklimit, name){}
De::De(const De& other) : GS(other) {}
De::~De() {};




