#ifndef coordinate_translator_H
#define coordinate_translator_H

#include "../graph/graph_info.h"
#include "../vector/vector_class.h"

class coordinate_translator
{
private:
    graph_info* _info;
public:
    coordinate_translator(graph_info* infoInput);
    void translate(Vector<float> point);
    void operator()(Vector<float> point);
};

coordinate_translator::coordinate_translator(graph_info* infoInput)
{
    //use graph info to set up
}

void coordinate_translator::translate(Vector<float> point){
    //translate using _info
}
void coordinate_translator::operator()(Vector<float> point){
    //calls translate
}


#endif