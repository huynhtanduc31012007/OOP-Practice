#include "GS.h"
#include "Bo.h"
#include "Cuu.h"
#include "De.h"
#include <cstdlib>


GS::GS() : _sound(""), _milklimit(0.0), _name("") {}
GS::GS(string sound, float milklimit, string name) : _sound(sound), _milklimit(milklimit), _name(name) {}
GS::GS(const GS& other) : _sound(other._sound), _milklimit(other._milklimit), _name(other._name) {}
GS::~GS() {}   

void GS::playSound() {
    cout << _sound << '\n';
}

float GS::giveMilk() {
    return static_cast<float>(rand()) / RAND_MAX * _milklimit;
}

GS* GS::giveBirth() {
    if (_name == "Bo") {
        return new Bo();
    } else if (_name == "Cuu") {
        return new Cuu();
    } else if (_name == "De") {
        return new De();
    } else {
        return nullptr;
    }
}

string GS::getName() const {
    return _name;
}



