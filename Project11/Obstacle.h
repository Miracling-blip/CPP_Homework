#pragma once
#include"Item.h"

class Game;

class Obstacle:public Item
{
public:
    enum class Type
    {
        destroyable,
        undestroyable
    };
    char get_symbol() const override;
    bool whether_destroyable() override;
    int get_type_value() const override { return static_cast<int>(type); }
    Obstacle(int r, int c, Game* g, Obstacle::Type t);
    Type get_type() { return type; }
private:
    Type type;
};
