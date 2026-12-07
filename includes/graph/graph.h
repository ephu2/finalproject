#ifndef GRAPH_H
#define GRAPH_H

#include "graph_info.h"
#include "../plot/plot.h"

    class Graph
    {
    private:
        //TODO make rectangle for axis
        graph_info* info;
        Plot _plotter;
        Vector<float> _points;
        sf::Font font;                      
    public:
        Graph();     //default constructor and doesn't change any values                                       
        Graph(graph_info* infoInput);                       
        void set_info(graph_info* infoInput);               //set info of graph_info
        void update(int command, graph_info* infoInput);    //    
        void draw();    
    };

Graph::Graph(){}

Graph::Graph(graph_info* infoInput)
{
    set_info(infoInput);
    update(0,infoInput);
    //TODO _plotter (to fill up Vector<coord> _point)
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

}

void Graph::draw(){
    //TODO draw axis using rectangle from priv member variables
    //for loop to draw
}


#endif