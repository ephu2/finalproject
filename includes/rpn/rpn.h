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
    RPN(Queue<Token*> input);
    double operator()();
    void set_input(Queue<Token*> input);
    double operator()(int variable);
};

RPN::RPN(Queue<Token*> input)
{
    _postfixQueue = input;
}

double RPN::operator ()(){ 
    Stack<Token*> evalStack;
    for (Queue<Token*>::Iterator it = _postfixQueue.begin();
        it != _postfixQueue.end() ;it++)
    {
        TOKEN_TYPES type = it->_item-> type();
        switch (type)
        {
        case INTEGER: 
            evalStack.push(new Integer(it->_item->Num()));
            break;
        case OPERATOR: {
            double RHS = (evalStack.pop())->Num();
            double LHS = (evalStack.pop())->Num();
            double result = RPN::evalOperator(LHS,RHS,it);
            evalStack.push(new Integer(result));
            break;
        }
        case FUNCTION:{
            double number = (evalStack.pop())->Num();
            string fnType = it->_item->op();
            //handle multiple parameter functions
            // if (fnType == "max" ||
            //     fnType == "min")
            // {
            //     //TODO
            // }
            // else //handle single paramter funtion
            // {
                double result = RPN::evalFunctionSingle(number,it);
            // }
            evalStack.push(new Integer(result));
            break;
            }
        // default case to handle ALPHA and TK_STRING:
        default:
            cout << "invalid token or parameter";
            break;
        }
    }   
    return (evalStack.pop()->Num());
}

void RPN::set_input(Queue<Token*> input)
{
    _postfixQueue = input;
}

double RPN::operator ()(int variable){
        Stack<Token*> evalStack;
    for (Queue<Token*>::Iterator it = _postfixQueue.begin();
        it != _postfixQueue.end() ;it++)
    {
        TOKEN_TYPES type = it->_item->type();
        switch (type)
        {
        case INTEGER: 
            evalStack.push(new Integer(it->_item->Num()));
            break;
        case OPERATOR: {
            double RHS = (evalStack.pop())->Num();
            double LHS = (evalStack.pop())->Num();
            double result = RPN::evalOperator(LHS,RHS,it);
            evalStack.push(new Integer(result));
            break;
        }
        case FUNCTION:{
            double result;
            string fnType = it->_item->op();
            if (fnType == "max" || fnType == "min") 
            //handle multiple parameter functions
            {   
                //TODO
                //double parameter = (evalStack.pop())->Num();
                //double parameter2 = (evalStack.pop())->Num();
                //result = evalFunctionMultiple(parameter,it); 
            }
            else if (fnType == "X") //handle variable
            {
                result = variable;
            }
            else //handle single paramter function
            {
                double parameter = (evalStack.pop())->Num();
                result = RPN::evalFunctionSingle(parameter,it);
            }
            evalStack.push(new Integer(result));
            break;
        }
        // default case to handle ALPHA and TK_STRING:
        default:
            cout << "invalid token or parameter(RPN Eval)";
            break;
        }
    }   
    return (evalStack.pop()->Num());
}

double RPN::evalOperator(double LHS,double RHS, Queue<Token *>::Iterator it){
    string opString = it->_item->op();
    if (opString == "+")
    {
        return LHS + RHS;
    }
    else if (opString == "*")
    {
        return LHS * RHS;
    }
    else if (opString == "-")
    {
        return LHS - RHS;
    }
    else if (opString == "/")
    {
        return LHS / RHS;
    }
    return -1;
}

double RPN::evalFunctionSingle(double number,Queue<Token *>::Iterator it){
    string fnString = it->_item->op(); 
    if (fnString == "sin")
    {
        return sin(number);
    }
    else if (fnString == "cos")
    {
        return cos(number);
    }
    else if (fnString == "tan")
    {
        return tan(number);
    }
    else if (fnString == "cot")
    {
        return 1.0 / tan(number);
    }
    else if (fnString == "log")
    {
        return (log(number) / log(10));
    }
    else if (fnString == "ln")
    {
        return log(number);
    }
    else if (fnString == "abs")
    {
        return abs(number);
    }
    return -1;
}


#endif