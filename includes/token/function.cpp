
#include "function.h"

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
