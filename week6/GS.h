#ifndef GS_H
#define GS_H
#include <string>
#include <iostream>
using namespace std;

class GS{
private:
    string _sound;
    float _milklimit;
    string _name;
public:
    GS();
    GS(string sound, float milklimit, string name);
    GS(const GS&);
    ~GS();

    void playSound();
    float giveMilk();
    GS* giveBirth();
    string getName() const;
    
};

#endif 