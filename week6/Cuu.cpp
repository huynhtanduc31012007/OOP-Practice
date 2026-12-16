#include "Cuu.h"
Cuu::Cuu() : GS("Be be", 5.0f, "Cuu") {}
Cuu::Cuu(string sound, float milklimit, string name) : GS(sound, milklimit, name) {}
Cuu::Cuu(const Cuu& other) : GS(other) {}
Cuu::~Cuu() {}  


