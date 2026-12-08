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
    void translate(Vector<float>*& point);
    void operator()(Vector<float>*& point);
};

coordinate_translator::coordinate_translator(graph_info* infoInput)
{
    _info = infoInput;
}

void coordinate_translator::translate(Vector<float>*& point){
    Vector<float>* translated = new Vector<float>;
    float y;
    for (int i = 0; i < _info->_points; i++)
    {
        y = (4 * (-point->at(i)) ) + 400;
        translated->push_back(y);
        //TODO include out of bounds plotting
    }
    point = translated;
}
void coordinate_translator::operator()(Vector<float>*& point){
    translate(point);
}


#endif