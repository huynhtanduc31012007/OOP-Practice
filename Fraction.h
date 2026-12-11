#ifndef FRACTION_H 
#define FRACTION_H
#include <string>
#include <sstream> 

class Fraction{
protected:
    static string SEPERATOR;
    int _num;
    int _den;
public:
    int Numerator(){return _num;}
    int Denominator(){return _dem;}

    void SetNumerator(int value){
        _num = value;
    }
    void SetDenominator(int value){
        _den = value;
    }

public:
    Fraction(){
        _num = _den = 0;
    }
    Fraction(int num, int dem) : _num(num), _dem(dem){};
    string toString(){
        stringstream writer;
        writer << _num << SEPERATOR << _den;
    }
}


#endif 
