#pragma once
#include"Item.h"

class BloodPack:public Item
{
public:
    bool whether_destroyable() override{ return false; }
    char get_symbol() const override { return '+'; }
    BloodPack(int r, int c, Game* g);
};
