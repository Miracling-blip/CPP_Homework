#pragma once
#include"Weapon.h"

class Rocket:public Weapon
{
public:
    Rocket(int, int, Game*, Item::Team, Item::Direction, Weapon::Type);
    char get_symbol() const override;
    vector<pair<int, int>> update(int) override;
};
