#include"Rocket.h"
#include"Game.h"

Rocket::Rocket(int r, int c, Game* g, Item::Team t, Item::Direction d, Weapon::Type Type):Weapon(r, c, g, t, d, Type, 40, 2)
{
}

char Rocket::get_symbol() const
{
    return '*';
}

vector<pair<int, int>> Rocket::update(int)
{
    dir = game->get_vintage_dir(row, col, team);
    path.clear();
    move();
    if(current_distance >= distance_limit)
    {
        is_exist = false;
    }
    return path;
}
