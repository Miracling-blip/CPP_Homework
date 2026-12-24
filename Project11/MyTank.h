#pragma once
#include"Tank.h"

class MyTank:public Tank
{
public:
    MyTank(int r, int c, Game* g, Item::Team team, int start_time);
    vector<pair<int,int>> update(int tick) override;
    char get_symbol() const override;
    void hit_by(Weapon* w) override;
    void hp_increase_to(int) override;
};
