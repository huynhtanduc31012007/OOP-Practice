#ifndef De_H
#define De_H
#include <string>
#include "GS.h"
using namespace std;
class De : public GS {

public:
    De();
    De(string sound, float milklimit, string name);
    De(const De&);
    ~De();
};


#endif 