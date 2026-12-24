#include"LightTank.h"
#include"Game.h"
using namespace std;

LightTank::LightTank(int r, int c, Game* g, Item::Team team, int start_time):Tank(r, c, g, Tank::Type::light_tank, team, start_time, 100, 1.0, 20, 1, 2, 100, 100, 100)
{
}

vector<pair<int,int>> LightTank::update(int)
{
    tick_accum();
    increase_bullet(bullet_accum, 40, 20);
    increase_mine(mine_accum, 100, 1);
    set_mine_accum++;
    if(rand() % 10 == 0)
    {
        game->add_bullet_at(get_toward().first, get_toward().second, team, dir);
    }
    if(set_mine_accum >= 100)
    {
        game->add_mine_at(get_toward().first, get_toward().second, team, dir);
        set_mine_accum -= 100;
    }

    set_random_direction();

    prepare_path();
    return path;
}

char LightTank::get_symbol() const
{
    return 'o';
}

void LightTank::hit_by(Weapon* w)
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
