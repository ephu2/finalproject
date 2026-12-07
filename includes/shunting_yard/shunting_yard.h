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
    ShuntingYard(const Queue<Token*>& infix); //initialize the infix
    void infix(Queue<Token *> infix);   //change the infix
    Queue<Token*> postfix();            //convert to postfix
    Queue<Token*> postfix(Queue<Token*> infix); //change infix and conver to postfix
};

ShuntingYard::ShuntingYard(){
    Queue<Token*> q;
    _infixQueue = q;
}

ShuntingYard::ShuntingYard(const Queue<Token*>& infix)
{
    _infixQueue = infix;
}

void ShuntingYard::infix(Queue<Token*> infix){
    _infixQueue = infix;
}

Queue<Token*> ShuntingYard::postfix(){
    Stack<Token*> opStack;
    Queue<Token*> postfixQueue;
    for (Queue<Token*>::Iterator it = _infixQueue.begin();
        it != _infixQueue.end() ;it++)
    {
        TOKEN_TYPES type = it->_item->type();
        switch (type)
        {
        case INTEGER: 
            postfixQueue.push(new Integer(it->_item->Num()));
            break;
        case OPERATOR: {
            //handle numbers high precedence on stack
            if (opStack.size() == 0)   //handle empty opStack
            {
                opStack.push(new Operator(it->_item->op()));
            }
            else 
            {
                //move opstack if item precedence is lower or equal to
                while (opStack.size() != 0 &&
                         it->_item->prec() <= opStack.top()->prec() ) 
                {
                    Token* highOp = opStack.pop();
                    postfixQueue.push(highOp);
                }
                opStack.push(new Operator(it->_item->op()));
            }
            break;
        }
        case FUNCTION:{
            if (it->_item->op() == "X") //handle variable
            {
                postfixQueue.push(new Function("X"));
                break;
            }
            if (opStack.size() == 0)   //handle empty opStack
            {
                opStack.push(new Function(it->_item->op()));
            }
            else 
            {      
                //move opstack if item precedence is lower or equal to
                while (opStack.size() != 0 &&
                         it->_item->prec() <= opStack.top()->prec() ) 
                {
                    Token* highOp = opStack.pop();
                    postfixQueue.push(highOp);
                }
                opStack.push(new Operator(it->_item->op()));
            }
        break;
        }
        case LEFTPARAN:{
            opStack.push(new LeftParen());
        break;
        }
        case RIGHTPARAN:{
            Token* topStack = opStack.top();
            while (topStack->type() != LEFTPARAN)
            {
                postfixQueue.push(opStack.pop());
                topStack = opStack.top();
            }
            opStack.pop(); //pop remaining Left Paretheses
        break;
        }
        // default case to handle ALPHA and TK_STRING:
        default:
            cout << "invalid token or parameter(Shunting Yard)" << endl;
            break;
        }
    }
    // push rest of operator to postfix Queue
    while (opStack.size() != 0)
    {
        Token* op = opStack.pop();
        postfixQueue.push(op);
    }
    
    return postfixQueue;
}

Queue<Token*> ShuntingYard::postfix(Queue<Token*> infix){
    _infixQueue = infix;
    return postfix();
}

#endif // CONSTANTS_SHUNTING_YARD_H