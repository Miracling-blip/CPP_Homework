#include "Game.h"
#include<algorithm>
#include<unistd.h>
#include"Rabbit.h"
#include"Grass.h"
#include"Tiger.h"
#include"Wolf.h"
#include"Boomer.h"
#include"Shooter.h"
#include <cstdlib>
#include <ctime>
#include <cstdio>
using namespace std;

Game::Game(int T, int W, int R, int S, int B):grid(25,80) {
    count = 0;
    is_over = false;
	for (int i = 0; i < T; i++)
    {
        int cur_row, cur_col;
        cur_row = rand() % 25;
        cur_col = rand() % 80;
        grid.get(cur_row, cur_col).push_back(new Tiger(this, cur_row, cur_col));
    }
    
	for (int i = 0; i < W; i++)
    {
        int cur_row, cur_col;
        cur_row = rand() % 25;
        cur_col = rand() % 80;
        grid.get(cur_row, cur_col).push_back(new Wolf(this, cur_row, cur_col));
    }
    
	for (int i = 0; i < R; i++)
    {
        int cur_row, cur_col;
        cur_row = rand() % 25;
        cur_col = rand() % 80;
        grid.get(cur_row, cur_col).push_back(new Rabbit(this, cur_row, cur_col));
    }

    for (int i = 0; i < S; i++)
    {
        int cur_row, cur_col;
        cur_row = rand() % 25;
        cur_col = rand() % 80;
        grid.get(cur_row, cur_col).push_back(new Shooter(this, cur_row, cur_col));
    }

    for (int i = 0; i < B; i++)
    {
        int cur_row, cur_col;
        cur_row = rand() % 25;
        cur_col = rand() % 80;
        grid.get(cur_row, cur_col).push_back(new Boomer(this, cur_row, cur_col));
    }

    for (int i = 0; i < 25; i++)
    {
        for (int j = 0; j < 80; j++)
        {
            grid.get(i, j).push_back(new Grass(this, i, j));
        }
    }
}

void Game::update() {
    gui.clear(); //clear everything on the screen

    count++;

    int c = gui.get();

    updateItems(c, count);

    print();

    gui.redraw(); //draw things
}

void Game::add_item(int c)
{
    if(c == 'a')
    {
        if(rand() % 2 == 0)
        {                 
            int cur_row, cur_col;
            cur_row = rand() % 25;
            cur_col = rand() % 80;
            grid.get(cur_row, cur_col).push_back(new Tiger(this, cur_row, cur_col));
        }
        else
        {
            int cur_row, cur_col;
            cur_row = rand() % 25;
            cur_col = rand() % 80;
            grid.get(cur_row, cur_col).push_back(new Wolf(this, cur_row, cur_col));
        }
    }
    else if(c == 'd')
    {
        int cur_row, cur_col;
        cur_row = rand() % 25;
        cur_col = rand() % 80;
        grid.get(cur_row, cur_col).push_back(new Rabbit(this, cur_row, cur_col));
    }
    else if(c == 'h')
    {
        int cur_row, cur_col;
        cur_row = rand() % 25;
        cur_col = rand() % 80;
        if(rand() % 2 == 0)
        {
            grid.get(cur_row, cur_col).push_back(new Boomer(this, cur_row, cur_col));
        }
        else
        {
            grid.get(cur_row, cur_col).push_back(new Shooter(this, cur_row, cur_col));
        }
    }
    else if(c == 'q')
    {
        is_over = true;
    }
}


void Game::updateItems(int c, int count) {
    add_item(c);
    if(is_over == false)
    {
        for(int i = 0; i < 25; i++)
        {
            for (int j = 0; j < 80; j++)
            {
                vector<Item*> tmp = grid.get(i, j);
                vector<Item*>::iterator bi = tmp.begin();
                while (bi != tmp.end() ) {
                    if((*bi) != nullptr && (*bi)->get_Alive() == true && (*bi)->get_Last() != count)
                    {
                        (*bi)->set_Last(count);
                        (*bi)->update();
                    }
                    bi++;
                }
            }
        }
    }
}

void Game::print()
{
    for(int i = 0; i < 25; i ++)
    {
        for (int j = 0; j < 80; j++)
        {
            paintAt(i, j);
        }
    }

    int tigers = 0, wolves = 0, rabbits = 0, boomer = 0, shooter = 0;
    for (int i = 0; i < 25; i++)
    {
        for (int j = 0; j < 80; j++)
        {
            vector<Item*>& cell = grid.get(i, j);
            for (vector<Item*>::iterator it = cell.begin(); it != cell.end(); it++)
            {
                if (*it == nullptr || (*it)->get_Alive() == false) continue;
                switch ((*it)->get_type())
                {
                    case Item::Type::Tiger:  tigers++;  break;
                    case Item::Type::Wolf:   wolves++;  break;
                    case Item::Type::Rabbit: rabbits++; break;
                    case Item::Type::Shooter: shooter++; break;
                    case Item::Type::Boomer: boomer++; break;
                    default: break;
                }
            }
        }
    }

    char buf[1000];
    snprintf(buf, sizeof(buf),
             "Day: %d    Tiger: %d    Wolf: %d    Rabbit: %d    Shooter: %d    Boomer:  %d    a:add predator    d:add rabbit    q:quit",
             count, tigers, wolves, rabbits, shooter, boomer);
    printStatus(buf);
}

void Game::printStatus(const char* s)
{
    printMsg(LINES - 1, 0, s);
}

void Game::paintAt(int r, int c) {
    char x;
    vector<Item*>::iterator bi = grid.get(r, c).begin();
    Item::Type final_item = Item::Type::Grass;
    Item* grass = nullptr;
    while(bi != grid.get(r, c).end())
    {
        if( (*bi) != nullptr && (*bi)->get_Alive() == true && (*bi)->get_type() >= final_item)
        {
            final_item = (*bi)->get_type();
            if((*bi)->get_type() == Item::Type::Grass)
            {
                grass = (*bi);
            }
        }
        bi++;
    }
    if(final_item == Item::Type::Tiger)
    {
        x = 'T';
    }
    else if(final_item == Item::Type::Wolf)
    {
        x = 'W';
    }
    else if(final_item == Item::Type::Rabbit)
    {
        x = 'R';
    }
    else if(final_item == Item::Type::Shooter)
    {
        x = 'S';
    }
    else if(final_item == Item::Type::Boomer)
    {
        x = 'B';
    }
    else
    {
        if(grass != nullptr)
        {
            x = grass->get_grass_character();
        }
        else
        {
            x = '*';
        }
    }
    gui.paintat(r, c, x);
}
void Game::printMsg(int r, int c, const char* s) {
    gui.printMsg(r, c, s);
}

Item* Game::is_sth(int row, int col, Item::Type t)
{
    vector<Item*>::iterator bi = grid.get(row, col).begin();
    while(bi != grid.get(row, col).end() && (*bi) != nullptr )
    {
        if((*bi)->get_type() == t)
        {
            if(t == Item::Type::Grass && (*bi)->get_Length() >= 3)
            {
                return *bi;
            }
            else if(t != Item::Type::Grass &&  (*bi)->get_Alive() == true)
            {
                return *bi;
            }
        }
        bi++;
    }
    return nullptr;
}

void Game::move_to(int n_row, int n_col, Item* other)
{
    int old_row = other->get_Row();
    int old_col = other->get_Col();

    vector<Item*>& old_cell = grid.get(old_row, old_col);
    old_cell.erase(remove(old_cell.begin(), old_cell.end(), other), old_cell.end());

    grid.get(n_row, n_col).push_back(other);
}

Item* Game::cur_Grass(int r, int c)
{
    vector<Item*>::iterator bi = grid.get(r, c).begin();
    while(bi != grid.get(r, c).end() && (*bi) != nullptr)
    {
        if((*bi)->get_type() == Item::Type::Grass)
        {
            return (*bi);
        }
        bi++;
    }
    return nullptr;
}

void Game::boom_around(int row, int col)
{
    for (int i = max(0, row - 3); i < min(25, row + 4); i++)
    {
        for (int j = max(0, col - 3); j < min(80, col + 4); j++)
        {
            kill_animal_at(i, j);
        }
    }
}

void Game::animal_clone(int row, int col, Item::Type t)
{
    if(rand() % 20 == 0)
    {
        if(t == Item::Type::Tiger)
        {
            grid.get(row, col).push_back(new Tiger(this, row, col));
        }
        else if(t == Item::Type::Wolf)
        {
            grid.get(row, col).push_back(new Wolf(this, row, col));
        }
        else if(t == Item::Type::Rabbit)
        {
            grid.get(row, col).push_back(new Rabbit(this, row, col));
        }
    }
}

void Game::kill_animal_at(int row, int col)
{
    for(vector<Item*>::iterator bi = grid.get(row, col).begin(); bi < grid.get(row, col).end(); bi++)
    {
        if((*bi)->get_type() == Item::Type::Rabbit || (*bi)->get_type() == Item::Type::Tiger || (*bi)->get_type() == Item::Type::Wolf)
        {
            (*bi)->die();
        }
    }
}
