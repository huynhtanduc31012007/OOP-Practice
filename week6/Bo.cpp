#include "Bo.h"

Bo::Bo() : GS("Um bo", 20.0f, "Bo") {}
Bo::Bo(string sound, float milklimit, string name) : GS(sound, milklimit, name) {}
Bo::Bo(const Bo& other) : GS(other) {}
Bo::~Bo() {}

