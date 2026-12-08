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
    // infix.push(new Integer(3));
    // infix.push(new Operator("*"));
    // infix.push(new LeftParen());
    // infix.push(new Integer(5));
    // infix.push(new Operator("+"));
    // infix.push(new Integer(6));
    // infix.push(new Operator("-"));
    infix.push(new Function("X"));
    // infix.push(new RightParen());
    // infix.push(new Operator("/"));
    // infix.push(new Integer(9));
    //2 shunting yard (returns postfix)
    ShuntingYard sy(infix);
    sy.infix(infix);
    _postfixQueue = sy.postfix();
}

Vector<float> Plot::operator()()
{
    //1 loops through between domain's min & max using graph_info
    //1.1 Local RPN
    Vector<float>* yPoints = new Vector<float>;
    RPN rpn(_postfixQueue);   
    float step = (info->_domain.y-info->_domain.x)/info->_points;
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
    return *yPoints;
}

#endif