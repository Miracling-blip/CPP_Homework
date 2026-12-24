#pragma once
#include"Tank.h"

class Bomber:public Tank
{
public:
    Bomber(int r, int c, Game* g, Item::Team team, int start_time);
    vector<pair<int,int>> update(int tick) override;
    char get_symbol() const override { return 'B'; }
    bool whether_destroyable() override { return true; }
};