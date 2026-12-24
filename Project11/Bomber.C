#include"Bomber.h"
#include"Game.h"
using namespace std;

Bomber::Bomber(int r, int c, Game* g, Item::Team team, int start_time):Tank(r, c, g, Tank::Type::bomber, team, start_time, 100, 2.0, 10, 1, 1, 10, 40, 40)
{
}

vector<pair<int,int>> Bomber::update(int)
{
    if(rand() % 2 == 0)
    {
        game->add_bullet_at(get_forward_at(Item::Direction::UP).first, get_forward_at(Item::Direction::UP).second, team, Item::Direction::UP);
        game->add_bullet_at(get_forward_at(Item::Direction::DOWN).first, get_forward_at(Item::Direction::DOWN).second, team, Item::Direction::DOWN);
        game->add_bullet_at(get_toward().first, get_toward().second, team, dir);
    }
    else
    {
        game->add_mine_at(row, col, team, dir);
    }
    prepare_path();
    return path;
}