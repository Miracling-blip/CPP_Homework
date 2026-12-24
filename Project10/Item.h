#ifndef _ITEM_H_
#define _ITEM_H_
#include <iostream>
using namespace std;
class Game;
class Item 
{
public:
    enum class Type
    {
        Boomer = 5,
        Shooter = 4,
        Tiger = 3,
        Wolf = 2,
        Rabbit = 1,
        Grass = 0
    };
    bool get_Alive()
    {
        return alive;
    }
    Game* game;
    Item(Game*, int, int, Type t);
    Item();
    virtual ~Item() 
    {
        game = nullptr;
    }
    Item(Game* g, int, int);
    virtual void update() = 0;
    virtual char get_grass_character()
    {
        return '\0';
    }
    virtual int get_Length() const
    {
        return 0;
    }
    virtual void be_eaten()
    {
        return;
    }
    void die()
    {
        alive = false;
    }
    Type get_type()
    {
        return type;
    }
    int get_Row()
    {
        return row;
    }
    int get_Col()
    {
        return col;
    }
    int get_Last() const
    {
        return last;
    }
    void set_Last(int c)
    {
        last = c;
    }
    virtual void hp_decline_by(int) = 0;
protected:
    int row, col;
    int last;
    Type type;
    bool alive;
};
#endif
