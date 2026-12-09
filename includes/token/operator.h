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

#endif