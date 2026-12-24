#include "Obstacle.h"

Obstacle::Obstacle(int r, int c, Game* g, Obstacle::Type t): Item(r, c, g, Item::Direction::NO, Item::Team::neutral, Item::Category::Obstacle)
{
    type = t;
}

char Obstacle::get_symbol() const
{
    if(type == Obstacle::Type::destroyable)
    {
        return '#';
    }
    else
    {
        return 'X';
    }
}

bool Obstacle::whether_destroyable()
{
    if(type == Obstacle::Type::destroyable)
    {
        return true;
    }
    else
    {
        return false;
    }
}
