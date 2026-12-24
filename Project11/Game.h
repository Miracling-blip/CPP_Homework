#pragma once
#include"Gui.h"
#include<vector>
#include"Item.h"
#include"Tank.h"
#include"Weapon.h"
#include"BloodPack.h"
#include<string>
using namespace std;

struct Tensor3D
{
private:
    int first_di, second_di;
    vector<vector<Item*>> data;
public:
    Tensor3D(int n, int m)
    {
        first_di = n;
        second_di = m;
        data.resize(n * m);
    }
    vector<Item*>& get(int i, int j)
    {
        return data[i * second_di + j];
    }
    ~Tensor3D()
    {
        for (int i = 0; i < first_di; i++)
        {
            for (int j = 0; j < second_di; j++)
            {
                for (auto x : get(i, j))
                    delete x;
            }
        }
    }
};

class Game
{
private:
    Tensor3D grid;
    vector<Tank*> tanks;
    vector<Weapon*> weapons;
    vector<BloodPack*> bloodpacks;
    Gui gui;
    Tank* player;
    int row_size, col_size;
    int player_row, player_col;
    bool is_over;

    void update(int tick);
    void select_exist_item(int, int, vector<Item*>&);
    void clear_items();
    void next_level();

    int enemy_tank = 0, enemy_number_limit = 5, remainint_tank = 20;
    int bloodpack_accum = 0, bomber_accum = 0;
    int turn = 0;
    int level = 1;
    int enemy_total = 20;
    int enemy_killed = 0;
    bool level_cleared = false;

    bool whether_bomber(Item*);
public:
    bool add_bullet_at(int row, int col, Item::Team t, Item::Direction d);
    bool add_rocket_at(int row, int col, Item::Team t, Item::Direction d);
    bool add_mine_at(int row, int col, Item::Team t, Item::Direction d);

    void play();
    Game(int row, int col);
    vector<string> loadMap(const string& filename);
    void beginning_map(const vector<string>& map);
    Item::Direction get_vintage_dir(int r,int c,Item::Team shooter_team);
    Item::Direction target_at(int, int, int, int);
    
    void update_enemy();
};
