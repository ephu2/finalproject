#ifndef PLOT_H
#define PLOT_H

#include "../vector/vector_class.h"
#include "../queue/MyQueue.h"
#include "../shunting_yard/shunting_yard.h"
#include "../rpn/rpn.h"
#include "../token/token.h"
#include "../graph/graph_info.h"
#include "../coordinate_translater/coordinate_translater.h"
#include "../token/token.h"
#include "../token/integer.h"
#include "../token/operator.h"
#include "../token/function.h"
#include "../token/leftparen.h"
#include "../token/rightparen.h"

class Plot
{
private:
    Queue<Token*> _postfixQueue;
    graph_info* info;
    Queue<Token*> Tokenize(string input);
public:
    ~Plot();
    Plot();                                 //declare plot object
    Plot(graph_info* infoInput);            //initialize plot
    void set_info(graph_info* infoInput);   //change plot info
    Vector<float>* operator()();            //run plot
};

#endif