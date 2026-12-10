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
        Vector<float>* _points;
        sf::Font font;                      
    public:
        Graph();     //default constructor and doesn't change any values                                       
        Graph& operator=(const Graph& RHS);
        ~Graph();
        Graph(graph_info* infoInput);                       
        void set_info(graph_info* infoInput);               //set info of graph_info
        void update(int command, graph_info* infoInput);    //update graph    
        void draw(sf::RenderWindow* window);                //draw object using float Vector
    };

#endif