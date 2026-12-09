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
#endif