#include"MyTank.h"
using namespace std;

MyTank::MyTank(int r, int c, Game* g, Item::Team team, int start_time):Tank(r, c, g, Tank::Type::my_tank, team, start_time, 1000, 0.5, 200, 10, 20, 10, 40, 40)
{
}

vector<pair<int,int>> MyTank::update(int)
{
    tick_accum();
    increase_bullet(bullet_accum, 40, 20);
    increase_rocket(rocket_accum, 100, 1);
    increase_mine(mine_accum, 100, 2);
    prepare_path();
    return path;
}

char MyTank::get_symbol() const
{
    return 'O';
}

void MyTank::hit_by(Weapon* w)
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

void MyTank::hp_increase_to(int increase)
{
    hp = increase;
}
