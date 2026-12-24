#include"Predator.h"
#include"Game.h"

Predator::Predator(Game* g, int row, int col, int hp, Item::Type t):Animal(g, row, col, hp,t) {}

Item* Predator::attack_hunter(Item::Type t, const vector<Item*> hunter_around)
{
     if (hunter_around.empty())
     {
         return nullptr;
     }
     Item* hunter = hunter_around[rand() % hunter_around.size()];
     if(t == Item::Type::Tiger)
     {
         hunter->hp_decline_by(2);
         return hunter;
     }
     else if(t == Item::Type::Wolf)
     {
         hunter->hp_decline_by(1);
         return hunter;
     }
     return nullptr;
}
