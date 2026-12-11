#ifndef SYSTEM_H
#define SYSTEM_H

#include <SFML/Graphics.hpp>
#include "../graph/graph_info.h"
#include "../graph/graph.h"

using namespace std;
class System
{
public:
    System();   //initializes with default graph by calling graph info 
    System(graph_info* infoInput);                  //call Graph Class
    // ~System();
    //used to manage multiple graphs if needed
    void set_info(graph_info* infoInput);           //initialize system's graph
    void Step(int command,graph_info* infoInput);   //change system's graph
    void Draw(sf::RenderWindow* window);                                    //draw system's graph
private:
    Graph _g; 
    Vector<Graph*> graphType;
};

#endif // SYSTEM_H
