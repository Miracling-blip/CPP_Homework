#include"Mine.h"
#include"Game.h"

Mine::Mine(int r, int c,Game* g, Item::Team t, Item::Direction d, Weapon::Type Type):Weapon(r, c, g, t, d, Type, 1000, 1.0)
{
}

char Mine::get_symbol() const
{
    return '@';
}

vector<pair<int, int>> Mine::update(int)
{
    path.clear();
    for(int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            path.push_back({row + DR[i], col + DC[j]});
        }
    }
    move();
    if(current_distance >= distance_limit)
    {
        is_exist = false;
    }
    return path;
}
