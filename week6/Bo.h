#ifndef Bo_H
#define Bo_H
#include <string>
#include "GS.h"
using namespace std;            

class Bo : public GS {

public:
    Bo();
    Bo(string sound, float milklimit, string name);
    Bo(const Bo&);
    ~Bo();
};

#endif