#include "system.h"

System::System()
{
    graph_info* newInfo = new graph_info;
    _g = Graph(newInfo);
}

System::System(graph_info* infoInput)
{
    _g = Graph(infoInput);
}

// System::~System(){
//     // delete _info;
// }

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
