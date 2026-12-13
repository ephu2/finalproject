#include "sidebar.h"
#include "constants.h"

Sidebar::Sidebar()
{
}

Sidebar::Sidebar(float left, float width) : _left(left), _width(width)
{
    cout << "Sidebar CTOR: TOP" << endl;
    items.set_capacity(50);

    // set up the sidebar rectangle:
    rect.setFillColor(sf::Color(105, 105, 105)); //(192,192,192)); //silver
    rect.setPosition(sf::Vector2f(left, 0));
    rect.setSize(sf::Vector2f(width, SCREEN_HEIGHT));
    cout << "Sidebar CTOR: about to load font." << endl;

    ////- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    // the font file must be in the "working directory"
    //  check projects->run->working directory
    //       [Make sure it's not pointing to the app file]

    if (!font.loadFromFile("Roboto-Thin.ttf"))
    {
        cout << "Sidebar() CTOR: Font failed to load" << endl;
        cin.get();
        exit(-1);
    }
    ////- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

    cout << "Sidebar CTOR: loaded font." << endl;

    //. . . . . text / font problems: . . . . . . . .
    // initializing text object in this way caused problems
    // (hangs!)
    // only when sb_text was a private member and worked fine
    // when it was a public member. Probably not releavant,
    // but still strange!
    //
    // sb_text = sf::Text("Initial String for myTextLabel", font);
    //
    //. . . . . . . . . . . . . . . . . . . . . . . . .
    cout << "Sidebar CTOR: Text object initialized." << endl;
    sb_text.setFont(font);
    sb_text.setCharacterSize(20);
    sb_text.setStyle(sf::Text::Bold);
    sb_text.setFillColor(sf::Color::Yellow);

    ////this is how you would position text on screen:
    // sb_text.setPosition(sf::Vector2f(10, SCREEN_HEIGHT-sb_text.getLocalBounds().height-5));

    items.push_back("Current Equation: ");
    // Fill the items vector with empty strings so that we can use [] to read them:
    for (int i = 0; i < 30; i++)
    {
        items.push_back("");
    }
    //set input string to empty
    userInput = "";
    equationCount = 0;

    //initialize side bar with sin X
    cout << "Sidebar: CTOR: Exit." << endl;
}

void Sidebar::draw(sf::RenderWindow &window)
{
    const double VERTICAL_LINE_SPACING = 20.0;
    const double LEFT_MARGIN = 10.0;
    float rowAbove;
    window.draw(rect);
    float height = 10;

    while (!equationBounds.empty())
    {
        equationBounds.erase(0);
    }

    for (int i = 0; i < items.size(); i++)
    {
        bool blank = false;
        if (items.at(i).length() == 0)
        {
            // empty rows must be taken into account (getLocalBounds())
            //     but not drawn
            blank = true;
            sb_text.setString("BLANK");
        }
        else
        {
            sb_text.setString(items.at(i));
        }
        sb_text.setPosition(sf::Vector2f(_left + LEFT_MARGIN, height));
        
        //use rowAbove to find bounding boxes
        rowAbove = height;
        height += sb_text.getLocalBounds().height + VERTICAL_LINE_SPACING;
        if (!blank)
        {
            window.draw(sb_text);
            //start creating equation bounds on 5th row
            if (i >= 4)
            {
                equationBounds.push_back(sf::FloatRect(_left, rowAbove, _width, height - rowAbove));
            }
        }
    }
}

string &Sidebar::operator[](int index)
{
    return items[index];
}

void Sidebar::equationInput(sf::Event event)
{
    // Handle Backspace
    if (event.type == sf::Event::KeyPressed && 
        event.key.code == sf::Keyboard::BackSpace &&
        !userInput.empty())
    {
        userInput.pop_back();
    }
    else if (event.type == sf::Event::TextEntered) {
        // Handle Letters
        if (event.text.unicode >= 32 && event.text.unicode < 128 &&
            event.text.unicode != 39 ) {
            //avoid apostrophe input
            userInput += static_cast<char>(event.text.unicode);
        }
    }
    
    // Update displayed text (add a '_' cursor if focused)
    inputText = userInput + "_";
    items[3] = inputText;
}

graph_info* Sidebar::newEquation(){
    //insert below input
    items.insert(4,userInput);
    graph_info* graphOuput = new graph_info;
    graphOuput->_equation = userInput; 
    items[1] = userInput;

    //clear input
    inputText = "";
    userInput = "";
    items[3] = inputText;

    //increase equation count
    equationCount++;
    return graphOuput;
}

int Sidebar::equationSelect(sf::Vector2f mousePos){
    //check if in sidebar section
    if (mousePos.x >= _left)
    {
        //Check each bounding box
        for (int i = 0; i < equationBounds.size(); i++)
        {
            if (equationBounds.at(i).contains(mousePos))
            {
                //change current graph displayed
                items.at(1) = items.at(i + 4);
                return i;
            }
        }
    }
    return -1;
}

int Sidebar::equationDelete(sf::Vector2f mousePos){
    if (mousePos.x >= _left)
    {
        
        //Check each bounding box
        for (int i = 0; i < equationBounds.size(); i++)
        {
            if (equationBounds.at(i).contains(mousePos))
            {
                //change current graph displayed
                if (equationBounds.size() == 0)
                {
                    items.at(1) = "sin X";
                }
                else 
                {
                    items.at(1) = items.at(4);
                    items.at(i + 4) = "";
                    equationCount--;
                }
                return i;
            }
        }
    }
    return -1;
}
