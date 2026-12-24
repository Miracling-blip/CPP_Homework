#pragma once
#include"Weapon.h"

class Bullet:public Weapon
{
public:
    Bullet(int, int, Game*, Item::Team, Item::Direction, Weapon::Type);
    char get_symbol() const override;
    vector<pair<int, int>> update(int) override;
};
