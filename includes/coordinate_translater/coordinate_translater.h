#ifndef coordinate_translator_H
#define coordinate_translator_H

#include "../graph/graph_info.h"
#include "../vector/vector_class.h"

class coordinate_translator
{
private:
    graph_info* _info;
public:
    //initialize translator object
    coordinate_translator(graph_info* infoInput);
    //translate float to screen points
    void translate(Vector<float>* point);          
    //translate float to screen points
    void operator()(Vector<float>* point);
};

#endif