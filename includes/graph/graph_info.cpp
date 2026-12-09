#include "graph_info.h"

graph_info::graph_info()
{
    _equation = "X";
    _windowDimensions = sf::Vector2f(SCREEN_WIDTH,SCREEN_HEIGHT);
    _origin = sf::Vector2f(SCREEN_WIDTH/2,SCREEN_HEIGHT/2);
    _scale = sf::Vector2f(100,100);
    _domain = sf::Vector2f(-10,10);
    _points = 10000;
}