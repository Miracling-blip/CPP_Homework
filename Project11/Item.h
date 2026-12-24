#pragma once
#include<iostream>
using namespace std;
class Game;
class Weapon;

class Item
{
public:
    enum class Direction
    {
        UP = 0,
        DOWN = 1,
        LEFT = 2,
        RIGHT = 3,
        NO = 4
    };
    enum class Team
    {
        Player,
        Enemy,
        neutral
    };
    enum class Category
    {
        Weapon = 0,
        Tank = 1,
        BloodPack = 2,
        Obstacle = 3
    };
    int get_row() const { return row; }
    int get_col() const { return col; }
    pair<int, int> get_toward();
    pair<int, int> get_forward_at(Direction d);
    Team get_team() const { return team; }
protected:
    int row, col;
    Game* game;
    Direction dir;
    Team team;
    bool is_exist;
    Category category;
public:
    Item(int r, int c, Game* g, Direction d, Team t, Category cate);
    virtual ~Item() {}
    virtual bool whether_destroyable() = 0;
    virtual char get_symbol() const = 0;
    Direction get_direction() const { return dir; }
    int DR[4] = {-1, 1, 0, 0};
    int DC[4] = {0, 0, -1, 1};
    bool get_is_exist() const { return is_exist; }
    Category get_category() const { return category; }
    virtual int get_type_value() const { return 0; }
    void disappear() { is_exist = false; }
    virtual void hit_by(Weapon*) {}
    virtual void hp_increase_to(int) {}
};
