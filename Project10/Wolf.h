#pragma once
#include"Predator.h"
#include"Game.h"
#include"Item.h"

class Wolf:public Predator
{
public:
    void update();
    ~Wolf() override = default;
    Wolf(Game*, int, int);
};
