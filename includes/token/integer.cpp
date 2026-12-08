#ifndef INTEGER_H
#define INTEGER_H

#include <string>
#include "token.h"

class Integer : public Token
{
private:
    double _num;
public:
    Integer();
    Integer(double input);
    Integer(string input);
    double Num();
};

Integer::Integer(double input){
    _TokenString = to_string(input);
    _type = INTEGER;
    _num=input;
}

Integer::Integer(string input){
    _TokenString = input;
    _type = INTEGER;
    _num=stod(input);
}

double Integer::Num(){
    return _num;
}
#endif