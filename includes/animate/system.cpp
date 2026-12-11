#include "system.h"

System::System()
{
    graph_info* newInfo = new graph_info;
    _g = Graph(newInfo);
    for (int i = 0; i < 3; i++)
    {
        graphType.push_back(new Graph(newInfo));
    }    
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
    //         // infoInput->_equation = "X * X";
    //         _g = *(graphType.at(1));
    //         break;
    //     case 8:
    //         _g = *(graphType.at(1));
    //         _g.set_info();
            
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
