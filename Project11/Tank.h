#pragma once
#include"Item.h"
#include"Weapon.h"
#include<vector>
#include<utility>
using namespace std;

class Game;

class Tank:public Item
{
public:
    enum class Type
    {
        my_tank = 4,
        light_tank = 1,
        normal_tank = 2,
        heavy_tank = 3,
        bomber = 5
    };

    Tank(int r, int c, Game* g, Type type, Item::Team team, int start_time, int hp, double speed, int bullet, int mine, int rocket, int bullet_damage, int rocket_damage, int mine_damage);
    virtual vector<pair<int,int>> update(int tick) = 0;
    virtual char get_symbol() const = 0;
    void set_direction(Direction d) { dir = d; }
    void set_position(int r, int c) { row = r; col = c; }
    int get_row() const { return row; }
    int get_col() const { return col; }
    Type get_type() const { return type; }
    int get_type_value() const override { return static_cast<int>(type); }
    Item::Team get_team() const { return team; }
    int get_hp() const { return hp; }
    int get_rocket() const { return rocket; }
    int get_mine() const { return mine; }
    int get_bullet() const { return bullet; }
    void use_bullet() { bullet--; }
    void use_rocket() { rocket--; }
    void use_mine() { mine--; }
    void increase_bullet(int&, int, int);
    void increase_rocket(int&, int, int);
    void increase_mine(int&, int, int);
    bool whether_destroyable() override { return true; }
    void set_damage(int bullet_hurt, int rocket_hurt, int mine_hurt);
    
    void set_random_direction();
protected:
    void move();
    void tick_accum();
    void prepare_path();
    pair<int, int> toward;
    int hp, bullet, rocket, mine;
    int bullet_accum, rocket_accum, mine_accum;
    int shoot_bullet_accum, shoot_rocket_accum, set_mine_accum;
    int bullet_damage, rocket_damage, mine_damage;
    Type type;
    double speed;
    double step;
    vector<pair<int,int>> path;
};
