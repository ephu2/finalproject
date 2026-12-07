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

Function::Function(string fnInput)
{
    _TokenString = fnInput;
    _type = FUNCTION;
    _functionType = fnInput;
    _precedence = 5;
}

int Function::prec(){
    return _precedence;
}

string Function::op(){
    return _functionType;
}

#endif