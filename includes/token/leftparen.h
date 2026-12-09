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

#endif