#pragma once
#include"Animal.h"
#include"vector"
class Game;
class Predator:public Animal
{
public:
    Predator(Game*, int, int, int, Item::Type);
    virtual ~Predator() = default;
    virtual void update() = 0;
    Item* attack_hunter(Item::Type, const vector<Item*>);
};
