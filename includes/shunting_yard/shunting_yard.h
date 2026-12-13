#ifndef SHUNTING_YARD_H
#define SHUNTING_YARD_H

#include "../shunting_yard/constants_shunting_yard.h"
#include "../stack/MyStack.h"
#include "../queue/MyQueue.h"
#include "../token/token.h"
#include "../token/integer.h"
#include "../token/operator.h"
#include "../token/function.h"
#include "../token/leftparen.h"
#include "../token/rightparen.h"

class ShuntingYard
{
private:
    Queue<Token*> _infixQueue;
public:
    ShuntingYard();
    ~ShuntingYard();
    ShuntingYard(const Queue<Token*>& infix); //initialize the infix
    void infix(Queue<Token *> infix);   //change the infix
    Queue<Token*> postfix();            //convert to postfix
    Queue<Token*> postfix(Queue<Token*> infix); //change infix and conver to postfix
};

#endif // CONSTANTS_SHUNTING_YARD_H