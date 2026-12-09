#ifndef GRAPH_INFO_H
#define GRAPH_INFO_H

#include <string>
#include <SFML/Graphics.hpp>
#include "../animate/constants.h"

using namespace std;

struct graph_info
{
    string _equation;                   //equation of graph
    sf::Vector2f _windowDimensions;     //window's size (defined in constant.h)   
    sf::Vector2f _origin;               //graph's 0,0 in screen coordinates
    sf::Vector2f _scale;                //Scale 100% by default 
    sf::Vector2f _domain;               //Units for left and right side
    int _points;
    graph_info();
};

#endif