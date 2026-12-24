#include"HeavyTank.h"
#include"Game.h"
using namespace std;

HeavyTank::HeavyTank(int r, int c, Game* g, Item::Team team, int start_time):Tank(r, c, g, Tank::Type::heavy_tank, team, start_time, 200, 0.25, 20, 1, 2, 20, 80, 80)
{
}

vector<pair<int,int>> HeavyTank::update(int)
{
    tick_accum();
    increase_bullet(bullet_accum, 40, 20);
    increase_rocket(rocket_accum, 100, 1);
    increase_mine(mine_accum, 100, 2);
    dir = game->get_vintage_dir(row, col, Item::Team::Enemy);
    shoot_rocket_accum++;
    if(rand() % 4 == 0)
    {
        game->add_bullet_at(get_toward().first, get_toward().second, team, dir);
    }
    if(shoot_rocket_accum == 200)
    {
        if(rand() % 2 == 0)
        {
            game->add_rocket_at(get_toward().first, get_toward().second, team, dir);
        }
        shoot_rocket_accum -= 200;
    }
    prepare_path();
    return path;
}

char HeavyTank::get_symbol() const
{
    return 'H';
}

void HeavyTank::hit_by(Weapon* w)
{
    if (w->get_type() == Weapon::Type::bullet)
    {
        hp -= bullet_damage;
    }
    else if (w->get_type() == Weapon::Type::rocket)
    {
        hp -= rocket_damage;
    }
    else if (w->get_type() == Weapon::Type::mine)
    {
        hp -= mine_damage;
    }
    if (hp <= 0)
    {
        disappear();
    }
}
