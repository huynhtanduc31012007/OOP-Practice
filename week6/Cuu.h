#ifndef Cuu_H
#define Cuu_H
#include <string>
#include "GS.h"
using namespace std;
class Cuu : public GS {

public:
    Cuu();
    Cuu(string sound, float milklimit, string name);
    Cuu(const Cuu&);
    ~Cuu();

};


#endif 