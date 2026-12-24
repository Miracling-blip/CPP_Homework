#include"Bullet.h"

Bullet::Bullet(int r, int c, Game* g, Item::Team t, Item::Direction d, Weapon::Type Type):Weapon(r, c, g, t, d, Type, 20, 2.0)
{
}

char Bullet::get_symbol() const
{
    if(dir == Item::Direction::UP || dir == Item::Direction::DOWN)
    {
        return '|';
    }
    else
    {
        return '-';
    }
}

vector<pair<int, int>> Bullet::update(int)
{
    path.clear();
    move();
    if(current_distance >= distance_limit)
    {
        is_exist = false;
    }
    return path;
}
