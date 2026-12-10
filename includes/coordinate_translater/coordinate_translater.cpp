#include "coordinate_translater.h"
#include <iostream>

coordinate_translator::coordinate_translator(graph_info* infoInput){
    _info = infoInput;
}

void coordinate_translator::translate(Vector<float>* point){
    float y;
    //divide screen height by y domain to find pixelPerUnit 
    float pixelPerUnit = SCREEN_HEIGHT/(_info->_domain.y-_info->_domain.x);
    for (int i = 0; i < _info->_points; i++)
    {
        y = (pixelPerUnit * (-point->at(i))) + _info->_origin.y;
        // std::cout << _info->_origin.y << endl;
        point->at(i) = y;
    }
}

void coordinate_translator::operator()(Vector<float>* point){
    translate(point);
}