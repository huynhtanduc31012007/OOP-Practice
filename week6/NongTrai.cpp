#include "NongTrai.h"
#include <cstdlib>

NongTrai::NongTrai() : _totalMilk(0.0f) {}

NongTrai::~NongTrai() {
    for (GS* gs : _ds) {
        delete gs;
    }
    _ds.clear();
}

void NongTrai::add(GS* gs) {
    if (gs != nullptr) {
        _ds.push_back(gs);
    }
}

void NongTrai::GetMilkAll() {
    for (GS* gs : _ds) {
        if (gs != nullptr) {
            _totalMilk += gs->giveMilk();
        }
    }
}

void NongTrai::SoundAll() {
    for (GS* gs : _ds) {
        if (gs != nullptr) {
            gs->playSound();
        }
    }
}

void NongTrai::GiveBirthAll() {
    size_t n = _ds.size();
    for (size_t i = 0; i < n; ++i) {
        if (_ds[i] != nullptr) {
            int numChildren = rand() % 5 + 1;
            for (int j = 0; j < numChildren; ++j) {
                GS* child = _ds[i]->giveBirth();
                if (child != nullptr) {
                    _ds.push_back(child);
                }
            }
        }
    }
}

float NongTrai::getTotalMilk() const {
    return _totalMilk;
}

size_t NongTrai::getCount() const {
    return _ds.size();
}

int NongTrai::countByName(const string& name) const {
    int count = 0;
    for (GS* gs : _ds) {
        if (gs != nullptr && gs->getName() == name) {
            ++count;
        }
    }
    return count;
}
