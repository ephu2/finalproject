#ifndef OPERATOR_H
#define OPERATOR_H

#include <string>
#include "token.h"

using namespace std;

class Operator : public Token
{
private:
    string _op;
    int _precedence;
public:
    Operator(string opInput);
    int prec();
    string op();
};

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

#endif