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

#endif