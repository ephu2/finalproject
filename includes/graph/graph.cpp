#include "graph.h"
#include "iostream"

Graph::Graph(){
    info = nullptr;         //initialize graph info
    _points = nullptr;
}

Graph::Graph(graph_info* infoInput)
{
    set_info(infoInput);             //give graph object graph info
    update(0,infoInput);            
    _plotter.set_info(info);         //pass graph's info into plotter
    _points = _plotter();            //get vector of points from plotter
}

void Graph::set_info(graph_info* infoInput){
    // info = new graph_info(); //segfault location also leaks memory
    // info->_equation = infoInput->_equation;
    // info->_windowDimensions = infoInput->_windowDimensions;
    // info->_origin = infoInput->_origin;
    // info->_scale = infoInput->_scale;
    // info->_domain = infoInput->_domain;
    // info->_points = infoInput->_points;
    info = infoInput;
}

void Graph::update(int command, graph_info* infoInput){
    //TODO responds to commands
    switch (command) {
        //to shift left change domain and origin
        case 1:
            info->_domain.x = info->_domain.x -10;
            info->_domain.y = info->_domain.y -10;
            break;
        case 2:
            info->_domain.x = info->_domain.x +10;
            info->_domain.y = info->_domain.y +10;
            break;
            //to shift up change origin
        case 3:
            info->_origin.y = info->_origin.y +10;
            break;
        case 4:
            info->_origin.y = info->_origin.y -10;
            break;
            //to scale change difference in domain
        default:
            break;
    }
    if (command != 0){
        _plotter.set_info(info);         //pass graph's info into plotter
        delete _points;
        _points = _plotter();            
    }
}

void Graph::draw(sf::RenderWindow* window){
    //TODO draw axis using rectangle from priv member variables
    //for loop to draw
    sf::CircleShape circle(3);
    //evenly space steps
    float step = WORK_PANEL / (info->_points);
    //starting domain
    float xScreen = info->_domain.x;
    cout << info->_domain.x << ' ' << info->_domain.y << ' ' << info->_origin.y << endl; 
    for (int i = 0; i < info->_points; i++)
    {
        circle.setPosition({xScreen, _points->at(i)});
        window->draw(circle);
        xScreen = xScreen + step;
    }
}