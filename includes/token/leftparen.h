#ifndef LEFTPAREN_H
#define LEFTPAREN_H

#include "token.h"

class LeftParen : public Token
{
private:
    int _precedence;
public:
    LeftParen();
    int prec();
};

LeftParen::LeftParen()
{
    _TokenString = "(";
    _type = LEFTPARAN;
    _precedence = 0;
}

int LeftParen::prec(){
    return _precedence;
}

#endif