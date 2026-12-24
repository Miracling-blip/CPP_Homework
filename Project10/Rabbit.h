#pragma once
#include"Animal.h"
#include"Game.h"
#include"Item.h"

class Rabbit:public Animal
{
public:
    void update();
    ~Rabbit() override = default;
    Rabbit(Game*, int, int);
};

