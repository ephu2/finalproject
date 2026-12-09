#include "leftparen.h"

LeftParen::LeftParen()
{
    _TokenString = "(";
    _type = LEFTPARAN;
    _precedence = 0;
}

int LeftParen::prec(){
    return _precedence;
}