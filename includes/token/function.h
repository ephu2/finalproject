#ifndef FUNCTION_H
#define FUNCTION_H

#include <string>
#include "token.h"

class Function : public Token
{
private:
    int _precedence;
    string _functionType;
public:
    Function(string fnInput);
    int prec();
    string op();
};

#endif