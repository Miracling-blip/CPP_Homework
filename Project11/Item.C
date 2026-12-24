#include"Item.h"

Item::Item(int r, int c, Game* g, Direction d, Team t, Category cate): row(r), col(c), game(g), dir(d), team(t)
{
    category = cate;
    is_exist = true;
}

pair<int, int> Item::get_toward()
{
    pair<int, int> dir_toward;
    if (dir == Item::Direction::UP)
    {
        dir_toward = {row - 1, col};
    }
    else if (dir == Item::Direction::DOWN)
    {
        dir_toward = {row + 1, col};
    }
    else if (dir == Item::Direction::LEFT)
    {
        dir_toward = {row, col - 1};
    }
    else
    {
        dir_toward = {row, col + 1};
    }
    return dir_toward;
}

pair<int, int> Item::get_forward_at(Direction d)
{
    pair<int, int> dir_toward;
    if (d == Item::Direction::UP)
    {
        dir_toward = {row - 1, col};
    }
    else if (d == Item::Direction::DOWN)
    {
        dir_toward = {row + 1, col};
    }
    else if (d == Item::Direction::LEFT)
    {
        dir_toward = {row, col - 1};
    }
    else
    {
        dir_toward = {row, col + 1};
    }
    return dir_toward;
}
