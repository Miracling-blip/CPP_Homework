#include <ncurses.h>
#include "Gui.h"
#include <sys/time.h>
#include <stdlib.h>
#include <ctime>
#include <unistd.h>
#include <iostream>
#include <cstddef>
#include "Game.h"
#include <algorithm>
using namespace std;


int main()
{
    srand(time(0));
    Game game(30, 80);
    game.play();
    return 0;
}
