#include "rpn.h"
#include <iostream>

RPN::RPN(Queue<Token*> input){
    _postfixQueue = input;
}

RPN::~RPN()
{
    while (!_postfixQueue.empty())
    {
        delete _postfixQueue.front();
        _postfixQueue.pop();
    }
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
            //TODO handle multiple parameters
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

double RPN::operator ()(float variable){
        Stack<Token*> evalStack;
    for (Queue<Token*>::Iterator it = _postfixQueue.begin();
        it != _postfixQueue.end() ;it++)
    {
        TOKEN_TYPES type = it->_item->type();
        // cout << *(it->_item);
        switch (type)
        {
        case INTEGER: 
            evalStack.push(new Integer(it->_item->Num()));
            break;
        case OPERATOR: {
            Token* RHSPtr = evalStack.pop();
            Token* LHSPtr = evalStack.pop();
            double RHS = RHSPtr->Num();
            double LHS = LHSPtr->Num();
            delete RHSPtr;
            delete LHSPtr;
            double result = RPN::evalOperator(LHS,RHS,it);
            evalStack.push(new Integer(result));
            break;
        }
        case FUNCTION:{
            double result;
            string fnType = it->_item->op();
            // if (fnType == "max" || fnType == "min") 
            //handle multiple parameter functions
            // {   
                //TODO handle multiple parameters
                //double parameter = (evalStack.pop())->Num();
                //double parameter2 = (evalStack.pop())->Num();
                //result = evalFunctionMultiple(parameter,it); 
            // }
            if (fnType == "X") //handle variable
            {
                result = variable;
            }
            else //handle single paramter function
            {
                Token* paramterPtr = evalStack.pop();
                double parameter = paramterPtr->Num();
                delete paramterPtr;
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
        // cout << evalStack << endl;
    }   
    Token* resultPtr = evalStack.pop();
    double result = resultPtr->Num();
    delete resultPtr;
    return (result);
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
    else if (opString == "^")
    {
        return pow(LHS, RHS);
    }
    cout << "invalid operator in RPN eval" << endl; 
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
    cout << "invalid function in RPN eval" << endl;
    return -1;
}

