#include <iostream>

#include "system.h"
#include "constants.h"
#include "../graph/graph.h"

using namespace std;

System::System(){}

System::System(graph_info* infoInput)
{
    _g = Graph(infoInput);
}

void System::set_info(graph_info* infoInput){
    _g.set_info(infoInput);
}

void System::Step(int command,graph_info* infoInput)
{
    _g.update(command, infoInput);
}

void System::Draw(sf::RenderWindow* window)
{
    _g.draw(window);
}
