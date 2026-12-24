#pragma once
#include"Predator.h"
#include"Item.h"
class Game;
class Tiger:public Predator
{
public:
    void update();
    ~Tiger() override = default;
    Tiger(Game*, int, int);
};
