#include "Animal.h"
#include"Game.h"
#include <cstdlib>

Animal::Animal(Game* g, int r, int c, int hp, Item::Type t) 
    : Item(g, r, c, t), hp(hp) {}

void Animal::hp_decline_by(int d)
{
    hp -= d;
    if(hp <= 0)
    {
        die();
    }
}

void Animal::random_move(int x_range, int y_range)
{
    if(hp <= 0)
    {
        die();
    }
    else
    {
        int random_x = row + rand() % (2*x_range + 1) - x_range;
        int random_y = col + rand() % (2*y_range + 1) - y_range;
        while(random_x < 0 || random_x > 24)
        {
            random_x = row + rand() % (2*x_range + 1) - x_range;
        }
        while(random_y < 0 || random_y > 79)
        {
            random_y = col + rand() % (2*y_range + 1) - y_range;
        }
        game->move_to(random_x, random_y, this);
        row = random_x;
        col = random_y;
    }
}

