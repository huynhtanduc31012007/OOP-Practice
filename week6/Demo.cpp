#include <iostream>
#include <cstdlib>
#include <ctime>
#include "GS.h"
#include "Bo.h"
#include "Cuu.h"
#include "De.h"
#include "NongTrai.h"

using namespace std;

void Demo() {
    srand(static_cast<unsigned int>(time(nullptr)));

    NongTrai nongTrai;

    int soBoBanDau = rand() % 5 + 1;
    int soCuuBanDau = rand() % 5 + 1;
    int soDeBanDau = rand() % 5 + 1;

    for (int i = 0; i < soBoBanDau; ++i) {
        nongTrai.add(new Bo());
    }
    for (int i = 0; i < soCuuBanDau; ++i) {
        nongTrai.add(new Cuu());
    }
    for (int i = 0; i < soDeBanDau; ++i) {
        nongTrai.add(new De());
    }

    cout << "So luong gia suc ban dau:\n";
    cout << "- Bo: " << soBoBanDau << '\n';
    cout << "- Cuu: " << soCuuBanDau << '\n';
    cout << "- De: " << soDeBanDau << '\n';

    cout << "\nKhi chu di vang va gia suc doi, tieng keu trong nong trai:\n";
    nongTrai.SoundAll();

    nongTrai.GetMilkAll();
    nongTrai.GiveBirthAll();

    cout << "\nThong ke sau mot lua sinh va mot luot cho sua:\n";
    cout << "- So luong bo: " << nongTrai.countByName("Bo") << '\n';
    cout << "- So luong cuu: " << nongTrai.countByName("Cuu") << '\n';
    cout << "- So luong de: " << nongTrai.countByName("De") << '\n';
    cout << "- Tong so lit sua thu duoc: " << nongTrai.getTotalMilk() << '\n';
}

int main() {
    Demo();
    return 0;
}


