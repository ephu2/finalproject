#include "animate.h"

animate::animate() : sidebar(WORK_PANEL, SIDE_BAR)

{
    cout << "animate CTOR: TOP" << endl;
    window.create(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Graphing Calculator");
    // VideoMode class has functions to detect screen size etc.
    // RenderWindow constructor has a third argumnet to set style
    // of the window: resize, fullscreen etc.

    // System will be implemented to manage the graph_info
    //   at that point, the constructor of the System class will take the graph_info
    //   created by the animate object.
    _infoSelect = 0;
    _info.push_back(new graph_info);
    system = System(_info.at(_infoSelect));
    window.setFramerateLimit(60);

    // mouseIn = true;

    // mousePoint = sf::CircleShape();
    // mousePoint.setRadius(5.0);
    // mousePoint.setFillColor(sf::Color::Red);

    cout << "Geme CTOR. preparing to load the font." << endl;
    //--- FONT ----------
    // font file must be in the "working directory:
    //      debug folder
    // Make sure working directory is where it should be and not
    //  inside the app file:
    //  Project->RUN->Working Folder
    //
    // font must be a member of the class.
    //  Will not work with a local declaration
    if (!font.loadFromFile("arial.ttf"))
    {
        cout << "animate() CTOR: Font failed to load" << endl;
        cin.get();
        exit(-1);
    }

    //Domain info
    myTextLabel = sf::Text("Initial String for myTextLabel", font);
    myTextLabel.setCharacterSize(20);
    myTextLabel.setStyle(sf::Text::Bold);
    myTextLabel.setFillColor(sf::Color::Green);
    myTextLabel.setPosition(sf::Vector2f(10, SCREEN_HEIGHT - myTextLabel.getLocalBounds().height - 40));
    
    //disable text focus
    textFocus = false;

    //set first sidebar to sin X
    sidebar[1] = "sin X";
    cout << "animate instantiated successfully." << endl;
}

void animate::Draw()
{
    // Look at the data and based on the data, draw shapes on window object.
    sf::RenderWindow* windowPtr = &window; 
    system.Draw(windowPtr);
    // if (mouseIn)
    // {
    //     window.draw(mousePoint);
    // }

    sidebar.draw(window);

    //- - - - - - - - - - - - - - - - - - -
    // getPosition() gives you screen coords, getPosition(window) gives you window coords
    // cout<<"mosue pos: "<<sf::Mouse::getPosition(window).x<<", "<<sf::Mouse::getPosition(window).y<<endl;
    //- - - - - - - - - - - - - - - - - - -

    // drawing Test: . . . . . . . . . . . .
    // This is how you draw text:)
    window.draw(myTextLabel);

    //. . . . . . . . . . . . . . . . . . .
}

void animate::update()
{
    // cause changes to the data for the next frame
    system.Step(command,_info.at(_infoSelect));
    
    // enable textbox
    if (command == 10 && textFocus == false)
    {
        //switch to user input text
        textFocus = true;
    }
    else if (command == 10 && textFocus == true)
    {
        graph_info* graphOutput;

        //switch to graph
        textFocus = false;

        //make new graph equation
        sidebar[2] = "Equation Inputted";
        
        //handle empty input
        if (sidebar[3].length() != 1)
        {
            graphOutput = sidebar.newEquation();
            _info.push_back(graphOutput);

            //get graph from sidebar
            _infoSelect++;
            system.set_info(_info.at(_infoSelect));
        }
    } 
    //select from sidebar
    else if (command == 11)
    {
        sf::Vector2f mousePos = mouse_pos_vec(window);
        int result = sidebar.equationSelect(mousePos);
        if (result >= 0)
        {
            //get reverse due to vector pushing of functions
            _infoSelect = _info.size() - result - 1;
            graph_info* selected = _info.at(_infoSelect);
            system.set_info(selected);
        }
    }
    //remove from sidebar
    // else if (command == 12)
    // {
    //     sf::Vector2f mousePos = mouse_pos_vec(window);
    //     int result = sidebar.equationDelete(mousePos);

    //     //check if there is is at least 1 graph
    //     if (result > 0 && _info.size() != 1)
    //     {
    //         graph_info* selected;
    //         //get reverse due to vector pushing of functions
    //         _infoSelect = _info.size() - result - 1;

    //         //select delete graph_info
    //         graph_info* infoPtr = _info.at(_infoSelect);
    //         delete infoPtr;
    //         _info.erase(_infoSelect);

    //         //select first graph if not select default
    //         if (_info.size() == 1)
    //         {
    //             selected = _info.front(); 
    //         }
    //         else
    //         {
    //             selected = _info.at(2);
    //         }
    //         system.set_info(selected);
    //     }
    // }
    if (command != 0)
    {
        myTextLabel.setString("Domain: " + 
            std::to_string(_info.at(_infoSelect)->_domain.x) +
            " : " + 
            std::to_string(_info.at(_infoSelect)->_domain.y));
    }
    
    
    

    command = 0;
    // if (mouseIn)
    // {
    //     // mousePoint red dot:
    //     mousePoint.setPosition(sf::Mouseo::getPosition(window).x - 5,
    //                            sf::Mouse::getPosition(window).y - 5);

    //     // mouse location text for sidebar:
    //     sidebar[SB_MOUSE_POSITION] = mouse_pos_string(window);
    // }
}
void animate::render()
{
    window.clear();
    Draw();
    window.display();
}

void animate::processEvents()
{
    sf::Event event;
    // float mouseX, mouseY;
    while (window.pollEvent(event)) // or waitEvent
    {
        //write equation mode
        if (textFocus)
        {
            sidebar.equationInput(event);
        }
        // check the type of the event...
        switch (event.type)
        {
        // window closed
        case sf::Event::Closed:
            window.close();
            break;
        // key pressed
        case sf::Event::KeyPressed:
                switch (event.key.code)
                {
                case sf::Keyboard::Right:
                    sidebar[SB_KEY_PRESSED] = "LEFT ARROW";
                    command = 1;
                    break;
                case sf::Keyboard::Left:
                    sidebar[SB_KEY_PRESSED] = "RIGHT ARROW";
                    command = 2;
                    break;
                case sf::Keyboard::Up:
                    sidebar[SB_KEY_PRESSED] = "UP ARROW";
                    command = 3;
                    break;
                case sf::Keyboard::Down:
                    sidebar[SB_KEY_PRESSED] = "DOWN ARROW";
                    command = 4;
                    break;
                case sf::Keyboard::Enter:
                    if (event.key.shift)
                    {
                        sidebar[SB_KEY_PRESSED] = "ZOOM OUT";
                        command = 6;
                    }
                    else
                    {
                        sidebar[SB_KEY_PRESSED] = "ZOOM IN";
                        command = 5;
                    }
                    break;
                case sf::Keyboard::Escape:
                    sidebar[SB_KEY_PRESSED] = "ESC: EXIT";
                    window.close();
                    break;
                // case sf::Keyboard::Num1:
                //     sidebar[SB_KEY_PRESSED] = "Equation 1";
                //     command = 7;
                //     break;
                // case sf::Keyboard::Num2:
                //     sidebar[SB_KEY_PRESSED] = "Equation 2";
                //     command = 8;
                //     break;
                // case sf::Keyboard:: Num3:
                //     sidebar[SB_KEY_PRESSED] = "Equation 3";
                //     command = 9;
                //     break;
                case sf::Keyboard::Apostrophe:
                    sidebar[SB_KEY_PRESSED] = "Input Equation";
                    command = 10;
                    break;
                }

                break;
                // case sf::Event::MouseEntered:
                //     mouseIn = true;
                //     break;

                // case sf::Event::MouseLeft:
                //     mouseIn = false;
                //     break;

                // case sf::Event::MouseMoved:
                //     mouseX = event.mouseMove.x;
                //     mouseY = event.mouseMove.y;
                //     // Do something with it if you need to...
                //     break;

                case sf::Event::MouseButtonReleased:
                    if (event.mouseButton.button == sf::Mouse::Right)
                    {
                        sidebar[SB_KEY_PRESSED] = "RIGHT CLICK " +
                                                    mouse_pos_string(window);
                        command = 12;
                    }
                    else
                    {
                        sidebar[SB_KEY_PRESSED] = "LEFT CLICK " +
                                                    mouse_pos_string(window);
                        command = 11;
                    }
                    break;
        default:
            break;
        }
    }
}

void animate::run()
{
    while (window.isOpen())
    {
        processEvents();
        update();
        render(); // clear/draw/display
    }
    cout << endl
         << "-------ANIMATE MAIN LOOP EXITING ------------" << endl;
}

string mouse_pos_string(sf::RenderWindow &window)
{
    return "(" +
           to_string(sf::Mouse::getPosition(window).x) +
           ", " +
           to_string(sf::Mouse::getPosition(window).y) +
           ")";
}

sf::Vector2f mouse_pos_vec(sf::RenderWindow &window)
{
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    return window.mapPixelToCoords(mousePos);
}
