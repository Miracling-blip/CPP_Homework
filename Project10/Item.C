#include "Item.h"

Item::Item() : row (0), col (0), last(0) {}
Item::Item(Game* g, int r, int c, Type t) 
    : game(g), row (r), col (c), last(0), type(t)
{
    alive = true;
}

