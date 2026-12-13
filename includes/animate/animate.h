#ifndef ANIMATE_H
#define ANIMATE_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include "../graph/graph_info.h"
#include "../graph/graph.h"
#include "system.h"
#include "sidebar.h"
#include "animate.h"
#include "constants.h"

using namespace std;

class animate{
public:
    animate();
    void run();
    void processEvents();
    void update();
    void render();
    void Draw();
private:
    Vector<graph_info*> _info;
    System system;                      //container for all the animated objects
    Sidebar sidebar;                    //rectangular message sidebar
    sf::RenderWindow window;
    //sf::CircleShape mousePoint;         //The little red dot
    sf::Font font;                      //font to draw on main screen
    sf::Text myTextLabel;               //text to draw on main screen
    int command;                        //command to send to system
    //bool mouseIn;                     //mouse is in the screen
    bool textFocus;                     //text focus
    int _infoSelect;                    //select type of graph
};

string mouse_pos_string(sf::RenderWindow& window);
sf::Vector2f mouse_pos_vec(sf::RenderWindow &window);

#endif
