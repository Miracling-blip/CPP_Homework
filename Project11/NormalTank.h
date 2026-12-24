#pragma once
#include"Tank.h"

class NormalTank:public Tank
{
public:
    NormalTank(int r, int c, Game* g, Item::Team team, int start_time);
    vector<pair<int,int>> update(int tick) override;
    char get_symbol() const override;
    void hit_by(Weapon* w) override;
};
