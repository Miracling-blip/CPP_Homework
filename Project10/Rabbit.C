#include"Rabbit.h"
#include<algorithm>
#include"Game.h"
#include <vector>
#include <utility>
Rabbit::Rabbit(Game* g, int row, int col):Animal(g, row, col, 3, Item::Type::Rabbit) {}

void Rabbit::update()
{
    game->animal_clone(row, col, Item::Type::Rabbit);
    vector<pair<int,int>> candidates;
    for (int i = std::max(0, row - 1); i < std::min(row + 2, 25); i++)
    {
        for(int j = std::max(0, col - 1); j < std::min(col + 2, 80); j++)
        {
            if (game->is_sth(i, j, Item::Type::Grass) != nullptr)
                candidates.push_back(make_pair(i, j));
        }
    }
    if (!candidates.empty())
    {
        int k = rand() % candidates.size();
        int i = candidates[k].first, j = candidates[k].second;
        Item* grass = game->cur_Grass(i, j);
        if (grass != nullptr)
        {
            grass->be_eaten();
        }
        game->move_to(i, j, this);
        row = i;
        col = j;
        hp++;
    }
    else
    {
        hp--;
        if(hp <= 0)
        {
            die();
        }
        else
        {
            random_move(1, 1);
        }
    }
}


