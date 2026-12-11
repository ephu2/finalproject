#include "plot.h"
#include <sstream>
#include <cstring>
#include <cctype>
#include <cassert>
#include <iostream>

Plot::~Plot(){
    // while (!_postfixQueue.empty())
    // {
    //     delete _postfixQueue.pop();
    // }
}

Plot::Plot(){};

Plot::Plot(graph_info* infoInput)
{
    info = infoInput;
}

void Plot::set_info(graph_info* infoInput)
{
    //equation (from graph_info)
    info = infoInput;
    info->_equation = "( cos X ) * X";
    Queue<Token *> infix = Tokenize(info->_equation);
    // for (Queue<Token*>::Iterator it = infix.begin(); it != infix.end(); it++)
    // {
    //     cout << *(it->_item);
    // }
    
    // Queue<Token *> infix;
    // delete info; 
    // while (!_postfixQueue.empty())
    // {
    //     delete _postfixQueue.pop();
    // }
    //1 Tokenizer (returns infixQ)
    // infix.push(new Integer(5));
    // infix.push(new Integer(10));
    // infix.push(new Operator("-"));
    // infix.push(new Integer(3.2));
    // infix.push(new LeftParen());
    // infix.push(new Function("sin"));
    // infix.push(new Function("X"));
    // infix.push(new RightParen());
    // infix.push(new Operator("+"));
    // infix.push(new LeftParen());
    // infix.push(new Function("cos"));
    // infix.push(new Function("X"));
    // infix.push(new RightParen());
    // infix.push(new Operator("*"));
    // infix.push(new Operator("/"));
    // infix.push(new Function("X"));  
    // infix.push(new Integer(0));
    //2 shunting yard (returns postfix)
    ShuntingYard sy(infix);         //initialize
    sy.infix(infix);                //duplicate?
    _postfixQueue = sy.postfix();
}

Vector<float>* Plot::operator()()
{
    //1 loops through between domain's min & max using graph_info
    //1.1 Local RPN
    Vector<float>* yPoints = new Vector<float>;
    RPN rpn(_postfixQueue);   
    //evenly space steps
    float step = (info->_domain.y-info->_domain.x) / (info->_points);
    //starting domain
    float start = info->_domain.x;
    for (int i = 0; i < info->_points; i++)
    {
        //perform rpn with loop number
        //push to vector
        yPoints->push_back(rpn(start));
        start = start + step;
    }
    //2 use a coordinate translator
    //object to convert graph coords to screen coords
    //return vector of screen points  
    //transform entire vector of floats

    coordinate_translator transform(info);
    transform(yPoints);
    return yPoints;
}

Queue<Token*> Plot::Tokenize(std::string input){
    Queue<Token*> infixQueue;
    std::istringstream stream(input);
    std::string word;
    while (stream >> word) {
        cout << word;
        if (word == "*" || word == "-" ||           
                 word == "+" || word == "/" )
        {
            infixQueue.push(new Operator(word));
        }
        else if (
                 word == "sin" || word == "cos"||
                 word == "tan" || word == "cot"||
                 word == "log" || word == "ln"||
                 word == "abs" || word == "X")
        {
            infixQueue.push(new Function(word));
        }
        else if (word == "(")
        {
            infixQueue.push(new LeftParen());
        }
        else if (word == ")")
        {
            infixQueue.push(new RightParen());
        }
        if (std::isdigit(word.at(0)))
        {
            for (int i = 0; i < word.length(); i++)
            {
                if (!std::isdigit(word.at(i)))
                {
                    assert(!std::isdigit(word.at(i)));
                }
            }
            infixQueue.push(new Integer(word));
        }    
        cout << infixQueue;
    }
    return infixQueue;
}