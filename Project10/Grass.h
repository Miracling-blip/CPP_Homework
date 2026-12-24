#pragma once
#include "Item.h"
#include <iostream>
using namespace std;
class Grass:public Item {
public:
    Grass(Game* g, int r, int c);
    void update();
    char get_grass_character();
    ~Grass();
    int get_Length() const override
    {
        return length;
    }
    void be_eaten() override
    {
        length = 0;
    }
    void hp_decline_by(int) override
    {
        return;
    }
private:
    int length;
};
