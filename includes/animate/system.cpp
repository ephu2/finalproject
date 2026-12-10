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
    // if (command <= 9 && command >= 7)
    // {
    //     switch (command)
    //     {
    //     case 7:
    //         _g.info->_equation = "X * X";
    //         break;
    //     case 8:
    //         infoInput->_equation = "X * X * X";
    //         break;
    //     case 9:
    //         infoInput->_equation = "cos X * X";
    //         break;
    //     default:
    //         break;
    //     }
    //     _g.set_info(infoInput);
    // }
    
}

void System::Draw(sf::RenderWindow* window)
{
    _g.draw(window);
}
