#pragma once
#include<vector>
#include<utility>
#include"Item.h"

class Game;

class Weapon:public Item
{
protected:
    vector<pair<int, int>> path;
    int current_distance, distance_limit;
public:
    enum class Type
    {
        bullet,
        rocket,
        mine
    };
    virtual char get_symbol() const = 0;
    virtual vector<pair<int, int>> update(int) = 0;
    Weapon(int r, int c, Game* g, Item::Team t, Item::Direction dir, Weapon::Type, int, double);
    void move();
    void set_position(int, int);
    bool whether_destroyable() override { return true; }
    Type get_type() const { return type; }
    int get_type_value() const override { return static_cast<int>(type); }
private:
    Type type;
    double speed, step_accum;
};
