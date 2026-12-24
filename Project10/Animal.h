#pragma once
#include "Item.h"
#include <iostream>
using namespace std;
class Game;
class Animal:public Item {
public:
    Animal(Game* g, int r, int c,int hp, Item::Type);
    virtual void update() = 0;
    void hp_decline_by(int d) override;
    void random_move(int,int);
protected:
    int hp;
};
