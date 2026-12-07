#ifndef RIGHTPAREN_H
#define RIGHTPAREN_H

#include "token.h"

using namespace std;

class RightParen : public Token
{
private:
    int _precedence;
public:
    RightParen();
    int prec();
};

RightParen::RightParen()
{
    _TokenString = "(";
    _type = RIGHTPARAN;
    _precedence = 4;
}

int RightParen::prec(){
    return _precedence;
}

#endif