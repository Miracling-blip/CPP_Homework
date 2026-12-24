#include"Hunter.h"

Hunter::Hunter(Game* g, int r, int c, int h, Item::Type t):Item(g, r, c, t)
{
    hp = h;
}

void Hunter::hp_decline_by(int d)
{
    hp -= d;
    if(hp <= 0)
    {
        die();
    }
}
