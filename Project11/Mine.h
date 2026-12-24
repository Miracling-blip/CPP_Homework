#pragma once
#include"Weapon.h"

class Mine:public Weapon
{
private:
    int DR[3] = {-1, 0, 1}, DC[3] = {-1, 0, 1};
public:
    Mine(int, int, Game*, Item::Team, Item::Direction, Weapon::Type);
    char get_symbol() const override;
    vector<pair<int, int>> update(int) override;
};
