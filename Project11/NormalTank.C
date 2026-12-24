#include"NormalTank.h"
#include"Game.h"
using namespace std;

NormalTank::NormalTank(int r, int c, Game* g, Item::Team team, int start_time):Tank(r, c, g, Tank::Type::normal_tank, team, start_time, 100, 0.5, 20, 1, 2, 50, 100, 100)
{
}

vector<pair<int,int>> NormalTank::update(int)
{
    tick_accum();
    increase_bullet(bullet_accum, 40, 20);
    increase_rocket(rocket_accum, 100, 1);
    increase_mine(mine_accum, 100, 2);
    if(rand() % 4 == 0)
    {
        game->add_bullet_at(get_toward().first, get_toward().second, team, dir);
    }
    set_random_direction();
    prepare_path();
    return path;
}

char NormalTank::get_symbol() const
{
    return 'N';
}

void NormalTank::hit_by(Weapon* w)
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
