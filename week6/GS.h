#ifndef GS_H
#define GS_H
#include <string>
using namespace std;

class GS{
private:
    string _sound;
    float _milk;
public:
    GS();
    GS(string sound, float milk);
    GS(const GS&);
    ~GS();

    void playSound();
    

};

#endif 