#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include "../graph/graph_info.h"
#include "../vector/vector_class.h"

using namespace std;

class Sidebar
{
public:
    Sidebar();
    Sidebar(float left, float width);
    Sidebar(sf::Event event);
    void draw(sf::RenderWindow& window);
    string& operator [](int index);
    void equationInput(sf::Event event);
    graph_info* newEquation();                 //push new equation onto sidebar
    int equationSelect(sf::Vector2f mousePos); //select graph
    int equationDelete(sf::Vector2f mousePos); //delete graph
private:
    sf::RectangleShape rect;            //sidebar rectangle
    Vector<string> items;               //strings to place on the sidebar
    sf::Font font;                      //used to draw text
    sf::Text sb_text;                   //used to draw strings on the window object
    string userInput;
    string inputText;
    float _left;
    float _width;
    int equationCount;                  //return equation number 
    Vector<sf::FloatRect> equationBounds;      //bounding boxes for clicking equation
};

#endif // SIDEBAR_H
