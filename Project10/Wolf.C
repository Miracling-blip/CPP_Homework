#include"Wolf.h"
#include<algorithm>
#include"Game.h"
Wolf::Wolf(Game* g, int row, int col):Predator(g, row, col, 5, Item::Type::Wolf) {}

void Wolf::update()
{
    vector<Item*> hunter_around;
    bool whether_eat = false;
    bool whether_find_hunter = false; 
    for (int i = std::max(0, row - 2); i < std::min(row + 3, 25); i++)
    {
        for(int j = std::max(0, col - 2); j < std::min(col + 3, 80); j++)
        {
            Item* p = game->is_sth(i, j, Item::Type::Rabbit);
            Item* shooter = game->is_sth(i,j,Item::Type::Shooter);
            Item* boomer = game->is_sth(i,j,Item::Type::Boomer);
            if(p != nullptr)
            {
                p ->die();
                game->move_to(i, j, this);
                row = i;
                col = j;
                whether_eat = true;
                hp++;
                break;
            }
            if(shooter != nullptr)
            {
                whether_find_hunter = true;
                hunter_around.push_back(shooter);
            }
            if(boomer != nullptr)
            {
                whether_find_hunter = true;
                hunter_around.push_back(boomer);
            }
        }
        if(whether_eat == true)
        {
            break;
        }
    }
    if(whether_eat == false)
    {
        hp--;
        if(hp <= 0)
        {
            die();
            return;
        }
        if(whether_find_hunter == false)
        {
            random_move(2,2);
        }
        else
        {
            Item* hunter_location = attack_hunter(Item::Type::Wolf, hunter_around);
            if(hunter_location == nullptr)
            {
                random_move(2,2);
            }
            else
            {
                int target_row = hunter_location->get_Row();
                int target_col = hunter_location->get_Col();
                game->move_to(target_row, target_col, this);
                row = target_row;
                col = target_col;
            }
        }
    }
}

