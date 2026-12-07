#ifndef PLOT_H
#define PLOT_H

#include "../vector/vector_class.h"
#include "../queue/MyQueue.h"
#include "../shunting_yard/shunting_yard.h"
#include "../rpn/rpn.h"
#include "../token/token.h"
#include "../graph/graph_info.h"
#include "../coordinate_translater/coordinate_translater.h"

class Plot
{
private:
    Queue<Token*> _postfixQueue;
    graph_info* info;
public:
    Plot();
    Plot(graph_info* infoInput);
    void set_info(graph_info* infoInput);
    Vector<float> operator()();
};

Plot::Plot(){};

Plot::Plot(graph_info* infoInput)
{
    set_info(infoInput);
}

void Plot::set_info(graph_info* infoInput)
{
    //equation (from graph_info) 
    //1 Tokenizer (returns infixQ)
    Queue<Token *> infix;
    infix.push(new Integer(3));
    infix.push(new Operator("*"));
    infix.push(new LeftParen());
    infix.push(new Integer(5));
    infix.push(new Operator("+"));
    infix.push(new Integer(6));
    infix.push(new Operator("-"));
    infix.push(new Function("X"));
    infix.push(new RightParen());
    infix.push(new Operator("/"));
    infix.push(new Integer(9));
    //2 shunting yard (returns postfix)
    ShuntingYard sy(infix);
    sy.infix(infix);
    _postfixQueue = sy.postfix();
    //3 call operator() to get screen coords
}

Vector<float> Plot::operator()()
{
    //1 loops through between domain's min & max using graph_info
    //1.1 Local RPN
    RPN rpn(_postfixQueue);   
    //perform rpn with loop number
    //push to vector

    //2 use a coordinate translator
    //object to convert graph coords to screen coords
    //return vector of screen points  
    coordinate_translator transform(info);
    //transform entire vector of floats

}

#endif