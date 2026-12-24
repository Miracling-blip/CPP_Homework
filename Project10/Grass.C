#include "Grass.h"
#include "Game.h"

Grass::Grass(Game* g, int r, int c) 
    : Item(g, r, c, Item::Type::Grass)
{
    length = 3;
}

void Grass::update() {
    if(length <= 2)
    {
        length++;
    }
}

char Grass::get_grass_character() {
    char g;
    if(length == 3)
    {
        g = '*';
    }
    else if(length == 2)
    {
        g = ':';
    }
    else if(length == 1)
    {
        g = '.';
    }
    else
    {
        g = ' ';
    }
    return g;
}

Grass::~Grass() {}

