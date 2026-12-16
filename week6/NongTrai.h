#ifndef NONGTRAI_H
#define NONGTRAI_H

#include <vector>
#include "GS.h"

using namespace std;

class NongTrai {
private:
    vector<GS*> _ds;
    float _totalMilk;

public:
    NongTrai();
    ~NongTrai();

    void add(GS* gs);
    void GetMilkAll();
    void SoundAll();
    void GiveBirthAll();

    float getTotalMilk() const;
    size_t getCount() const;
    int countByName(const string& name) const;
};

#endif
