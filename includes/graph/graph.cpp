#include "graph.h"
#include "iostream"

//Percent of Zoom IN/OUT
#define ZOOMFACTOR 0.8

Graph::Graph(){
    _info = nullptr;         //initialize graph _info
    _points = nullptr;
}

Graph::~Graph(){
    delete _points;
}
Graph& Graph::operator=(const Graph& RHS){
    if (_info == RHS._info)
    {
        return *this;
    }
    _points = new Vector<float>(*RHS._points);
    _info = RHS._info;
    _plotter = RHS._plotter;
    font = RHS.font;
    return *this;
}

Graph::Graph(graph_info* infoInput)
{
    // set_info(infoInput);             //give graph object graph info
    // update(0,infoInput);  
    _info = infoInput;          
    _plotter.set_info(_info);         //pass graph's info into plotter
    _points = _plotter();            //get vector of points from plotter
}

void Graph::set_info(graph_info* infoInput){
    // info = new graph_info(); //segfault location also leaks memory
    // info->_equation = infoInput->_equation;
    // info->_windowDimensions = infoInput->_windowDimensions;
    // info->_origin = infoInput->_origin;
    // info->_scale = pinfoInput->_scale;
    // info->_domain = infoInput->_domain;
    // info->_points = infoInput->_points;
    _info = infoInput;
    _plotter.set_info(_info);          //pass graph's info into plotter
    delete _points;                   //delete old points
    _points = _plotter();             //graph using graph's info
}

void Graph::update(int command, graph_info* infoInput){
    float distance = _info->_domain.y - _info->_domain.x; 
    float pixelPerUnit = SCREEN_HEIGHT/(_info->_domain.y-_info->_domain.x);
    switch (command) {
        
        //to shift left change domain and origin
        case 1:
            _info->_domain.x = _info->_domain.x + (distance * (1 - ZOOMFACTOR) );
            _info->_domain.y = _info->_domain.y + (distance * (1 - ZOOMFACTOR) );
        break;
        case 2:
            _info->_domain.x = _info->_domain.x - (distance * (1 - ZOOMFACTOR) );
            _info->_domain.y = _info->_domain.y - (distance * (1 - ZOOMFACTOR) );
            break;
            //to shift up change origin
        case 3:
            //move by pixel count
            _info->_origin.y = _info->_origin.y + ( pixelPerUnit * (distance * (1 - ZOOMFACTOR) ) ); 
            break;
        case 4:
            //move by pixel count
            _info->_origin.y = _info->_origin.y - ( pixelPerUnit * (distance * (1 - ZOOMFACTOR) ) ); 
            break;
            //to scale change difference in domain
        case 5:
            //zoom in
            //TODO fix scaling after panning
            {
            _info->_domain.x = _info->_domain.x + (distance * (1 - ZOOMFACTOR) ); 
            _info->_domain.y = _info->_domain.y - (distance * (1 - ZOOMFACTOR) );
            break;
            }
        case 6:
            //zoom out
            {
            _info->_domain.x = _info->_domain.x - (distance * (1 - ZOOMFACTOR) ); 
            _info->_domain.y = _info->_domain.y + (distance * (1 - ZOOMFACTOR) ); ;
            break;
            }
            //to scale change difference in domain        
        default:
            break;
    }
    if (command != 0){
        _plotter.set_info(_info);          //pass graph's info into plotter
        delete _points;                   //delete old points
        _points = _plotter();             //graph using graph's info
    }
}

void Graph::draw(sf::RenderWindow* window){
    //TODO draw axis using rectangle from priv member variables
    //for loop to draw
    sf::CircleShape circle(3);
    //evenly space steps
    float step = WORK_PANEL / (_info->_points);
    //starting domain
    float xScreen = 0;
    // cout << info->_domain.x << ' ' << info->_domain.y << ' ' << info->_origin.y << endl; 
    for (int i = 0; i < _info->_points; i++)
    {
        circle.setPosition({xScreen, _points->at(i)});
        window->draw(circle);
        xScreen = xScreen + step;
    }
}