#include "graph.h"
#include "iostream"

Graph::Graph(){}

Graph::Graph(graph_info* infoInput)
{
    set_info(infoInput);             //give graph object graph info
    // update(0,infoInput);
    _plotter.set_info(info);         //pass graph's info into plotter
    _points = _plotter();            //get vector of points from plotter
}

void Graph::set_info(graph_info* infoInput){
    info = new graph_info();
    info->_equation = infoInput->_equation;
    info->_windowDimensions = infoInput->_windowDimensions;
    info->_origin = infoInput->_origin;
    info->_scale = infoInput->_scale;
    info->_domain = infoInput->_domain;
    info->_points = info->_points;
}

void Graph::update(int command, graph_info* infoInput){
    //TODO responds to commands
    //to shift left change domain and origin
    //to shift up change origin
    //to scale change difference in domain
}

void Graph::draw(sf::RenderWindow* window){
    //TODO draw axis using rectangle from priv member variables
    //for loop to draw
    sf::CircleShape circle(3);
    //evenly space steps
    float step = WORK_PANEL / (info->_points);
    //starting domain
    float xScreen = info->_domain.x;
    for (int i = 0; i < info->_points; i++)
    {
        circle.setPosition({xScreen, _points->at(i)});
        window->draw(circle);
        xScreen = xScreen + step;
    }
}