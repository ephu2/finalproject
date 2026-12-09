#include "coordinate_translater.h"
#include <iostream>

coordinate_translator::coordinate_translator(graph_info* infoInput){
    _info = infoInput;
}

void coordinate_translator::translate(Vector<float>* point){
    float y;
    for (int i = 0; i < _info->_points; i++)
    {
        //each unit is 384 pixels at 1536 work area with scale to 100
        y = (384 * (-point->at(i))) + 540;
        point->at(i) = y;
        //TODO include out of bounds plotting
    }
}

void coordinate_translator::operator()(Vector<float>* point){
    translate(point);
}