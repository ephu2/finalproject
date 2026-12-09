#include "coordinate_translater.h"
#include <iostream>

coordinate_translator::coordinate_translator(graph_info* infoInput){
    _info = infoInput;
}

void coordinate_translator::translate(Vector<float>* point){
    float y;
    cout << *point << endl;
    for (int i = 0; i < _info->_points; i++)
    {
        // std::cout << point->at(i) << " ";
        y = (4 * (-point->at(i))) + 400;
        std::cout << y << endl; 
        point->at(i) = y;
        //TODO include out of bounds plotting
    }
    // point = translated;
}

void coordinate_translator::operator()(Vector<float>* point){
    translate(point);
}