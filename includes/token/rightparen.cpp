#include "rightparen.h"

RightParen::RightParen()
{
    _TokenString = "(";
    _type = RIGHTPARAN;
    _precedence = 4;
}

int RightParen::prec(){
    return _precedence;
}