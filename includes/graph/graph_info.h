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

graph_info::graph_info()
{
    _equation = "X";
    _windowDimensions = sf::Vector2f(SCREEN_WIDTH,SCREEN_HEIGHT);
    _origin = sf::Vector2f(SCREEN_WIDTH/2,SCREEN_HEIGHT/2);
    _scale = sf::Vector2f(100,100);
    _domain = sf::Vector2f(-10,10);
    _points = 100;
}

#endif