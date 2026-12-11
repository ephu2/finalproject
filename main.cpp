#include <iostream>
#include "includes/animate/animate.h"

#include <string>
#include "includes/queue/MyQueue.h"
#include "includes/stack/MyStack.h"
#include "includes/plot/plot.h"
#include "includes/vector/vector_class.h"
#include "includes/graph/graph_info.h"  
#include "includes/token/token.h"
#include "includes/token/function.h"
#include "includes/shunting_yard/shunting_yard.h"
#include "includes/shunting_yard/constants_shunting_yard.h"

using namespace std;

int main()
{
    animate game;
    game.run();
    cout << endl
         << endl
         << "------ MAIN EXITING --------------------------" << endl;
    return 0;
}
