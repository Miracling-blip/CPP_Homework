#pragma once
#include"Item.h"

class Game;
class Hunter:public Item
{
protected:
    int hp;
public:
    Hunter(Game* g, int r, int c, int h, Item::Type t);
    virtual ~Hunter() = default;
    virtual void update() = 0;
    void hp_decline_by(int d) override;
};
