#ifndef SYSTEM_H
#define SYSTEM_H

#include <SFML/Graphics.hpp>
#include "../vector/vector_class.h"
#include "../graph/graph.h"

using namespace std;
class System
{
public:
    System();   //default constructor and doesn't change any values 
    System(graph_info* infoInput);                  //call Graph Class
    //used to manage multiple graphs if needed
    void set_info(graph_info* infoInput);           //initialize system's graph
    void Step(int command,graph_info* infoInput);   //change system's graph
    void Draw(sf::RenderWindow* window);                                    //draw system's graph
private:
    Graph _g; 
};

#endif // SYSTEM_H
