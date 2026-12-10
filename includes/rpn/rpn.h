#ifndef RPN_H
#define RPN_H

#include <cmath>

#include "../shunting_yard/constants_shunting_yard.h"
#include "../stack/MyStack.h"
#include "../queue/MyQueue.h"
#include "../token/token.h"
#include "../token/integer.h"
#include "../token/operator.h"
#include "../token/function.h"

class RPN
{
private:
    Queue<Token*> _postfixQueue;
    double evalOperator(double LHS,double RHS, Queue<Token *>::Iterator it);
    double evalFunctionSingle(double number,Queue<Token *>::Iterator it);
public:
    RPN(Queue<Token*> input);               //initialize RPN
    ~RPN();
    double operator()();                    //run rpn without variable
    void set_input(Queue<Token*> input);    //change RPN
    double operator()(float variable);        //run RPN with variable
};

#endif