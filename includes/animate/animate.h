#ifndef GAME_H
#define GAME_H
#include <SFML/Graphics.hpp>
#include "system.h"
#include "sidebar.h"
class animate{
public:
    animate();
    void run();
    void processEvents();
    void update();
    void render();
    void Draw();
private:
    graph_info* _info;
    System system;                      //container for all the animated objects
    Sidebar sidebar;                    //rectangular message sidebar
    sf::RenderWindow window;
    //sf::CircleShape mousePoint;         //The little red dot
    sf::Font font;                      //font to draw on main screen
    sf::Text myTextLabel;               //text to draw on main screen
    int command;                        //command to send to system
    //bool mouseIn;                       //mouse is in the screen

};

// string mouse_pos_string(sf::RenderWindow& window);

#endif // GAME_H
