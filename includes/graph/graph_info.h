#ifndef GRAPH_INFO_H
#define GRAPH_INFO_H

#include <string>
#include <SFML/Graphics.hpp>
#include "../animate/constants.h"

using namespace std;

struct graph_info
{
    string _equation;
    sf::Vector2f _windowDimensions;
    sf::Vector2f _origin;
    sf::Vector2f _scale;
    sf::Vector2f _domain;
    int _points;
    graph_info();
};

#endif