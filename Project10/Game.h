#ifndef _GAME_H_
#define _GAME_H_
#include "Gui.h"
#include<vector>
#include"Item.h"
using namespace std;
class Tensor3D
{
private:
    vector<vector<Item*>> data;
    int X = 25, Y = 80;
public:
    Tensor3D(int x, int y):X(x), Y(y)
    {
        data.resize(X * Y);
    }
    vector<Item*>& get(int x, int y)
    {
        return data[x*Y + y];
    }
    ~Tensor3D()
    {
        for (int i = 0; i < X; i++)
        {
            for (int j = 0; j < Y; j++)
            {
                vector<Item*>::iterator bi = get(i, j).begin();
                while(bi != get(i, j).end())
                {
                    delete *bi;
                    bi++;
                }
            }
        }
    }
};

class Game {
public:
    void animal_clone(int,int,Item::Type);
    void add_item(int);
    bool getIs_over()
    {
	    return is_over;
    }
    Game(int, int, int, int, int) ;
    ~Game() {gui.end();}
    void print();
    void printStatus(const char* s);
    void paintAt(int r, int c);
    void printMsg(int r, int c, const char* s);
    void update();
    void updateItems(int c, int count);
    Item* is_sth(int, int, Item::Type);
    void move_to(int ,int, Item*);
    Item* cur_Grass(int,int);
    void kill_animal_at(int, int);
    void boom_around(int,int);
private:
    Gui gui;
    int count;
    bool is_over;
    Tensor3D grid;
};
#endif
