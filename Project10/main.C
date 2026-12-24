#include <ncurses.h>
#include "Gui.h"
#include <sys/time.h>
#include <stdlib.h>
#include <ctime>
#include <unistd.h>
#include <iostream>
#include <cstddef>
#include "Game.h"
#include<algorithm>
using namespace std;


int main()
{
	int T_number, R_number, W_number, H_number, B_number;
    srand(time(0));
    struct timeval time_now;
    cin >> T_number >> W_number >> R_number >>H_number>>B_number;
    gettimeofday(&time_now, NULL);
    time_t oldTime = (time_now.tv_sec * 1000) + (time_now.tv_usec / 1000);
    time_t currentTime =  oldTime;
    Game game(T_number, W_number, R_number, H_number, B_number);
    while (game.getIs_over() == false) {
        gettimeofday(&time_now, NULL);
        currentTime = (time_now.tv_sec * 1000) + (time_now.tv_usec / 1000);
        if (currentTime - oldTime < 60) {usleep(22);continue;}
        game.update();
        oldTime = currentTime;
    }
    return 0;
}
