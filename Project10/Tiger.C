#include"Tiger.h"
#include<algorithm>
#include"Game.h"
#include<vector>
Tiger::Tiger(Game* g, int row, int col):Predator(g, row, col,7, Item::Type::Tiger) {}


void Tiger::update()
{
    vector<Item*> hunter_around;
    bool whether_eat = false, whether_find_hunter = false;
    for(int i = std::max(0, row - 3); i < std::min(row + 4, 25); i++)
    {
        for(int j = std::max(0, col - 3); j < std::min(col + 4, 80); j++)
        {
            Item* p = game->is_sth(i, j, Item::Type::Rabbit);
            Item* shooter = game->is_sth(i,j,Item::Type::Shooter);
            Item* boomer = game->is_sth(i,j,Item::Type::Boomer);
            if(p != nullptr)
            {
                p -> die(); 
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
        for(int i = std::max(0, row - 3); i < std::min(row + 4, 25); i++)
        {
            for(int j = std::max(0, col - 3); j < std::min(col + 4, 80); j++)
            {
                Item* p = game->is_sth(i, j, Item::Type::Wolf);
                if(p != nullptr && rand() % 3 == 0)
                {
                    p -> die();
                    game->move_to(i, j, this);
                    row = i;
                    col = j;
                    whether_eat = true;
                    hp += 2;
                    break;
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
                random_move(3,3);
            }
            else
            {
                Item* hunter_location = attack_hunter(Item::Type::Tiger, hunter_around);
                if(hunter_location == nullptr)
                {
                    random_move(3,3);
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
}

