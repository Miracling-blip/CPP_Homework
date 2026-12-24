#include"Boomer.h"
#include"Game.h"
#include<algorithm>

Boomer::Boomer(Game* g, int r, int c):Hunter(g, r, c, 10, Item::Type::Boomer) {}

void Boomer::update()
{
    int animal_number = 0;
    vector<Item*> animal;
    for(int i = max(0, row - 4); i < min(25, row + 5); i++)
    {
        for (int j = max(0, col - 4); j < min(80, col + 5); j++)
        {
            Item* T = game->is_sth(i, j, Item::Type::Tiger);
            if (T != nullptr)
            {
                animal.push_back(T);
                animal_number++;
            }
            Item* W = game->is_sth(i, j, Item::Type::Wolf);
            if (W != nullptr)
            {
                animal.push_back(W);
                animal_number++;
            }
            Item* R = game->is_sth(i, j, Item::Type::Rabbit);
            if (R != nullptr)
            {
                animal.push_back(R);
                animal_number++;
            }
        }
    }
    if(animal_number == 0)
    {
        hp--;
        if(hp <= 0)
        {
            die();
        }
        else
        {
            int random_x = row + rand() % 11 - 5, random_y = col + rand() % 11 - 5;
            while(random_x < 0 || random_x > 24)
            {
                random_x = row + rand() % 11 -5;
            }
            while(random_y < 0 || random_y > 79)
            {
                random_y = col + rand() % 11 - 5;
            }
            game->move_to(random_x, random_y, this);
            row = random_x;
            col = random_y;
        }
    }
    else
    {
        hp++;
        Item* final_animal = animal[rand() % animal_number];
        game->boom_around(final_animal->get_Row(), final_animal->get_Col());
    }
}

