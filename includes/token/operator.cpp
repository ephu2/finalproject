#include "operator.h"

Operator::Operator(string opInput)
{
    _TokenString = opInput;
    _type = OPERATOR;
    _op = opInput;
    if (opInput == "+" || opInput == "-")
    {
        _precedence = 1;
    }
    else if (opInput == "*" || opInput == "/")
    {
        _precedence = 2;
    }
    else if (opInput == "^")
    {
        _precedence = 3;
    }
    else
    {
        _precedence = -1;
    }
}

int Operator::prec(){
    return _precedence;
}

string Operator::op(){
    return _op;
}