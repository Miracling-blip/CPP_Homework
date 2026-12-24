#include"Weapon.h"
using namespace std;

Weapon::Weapon(int r, int c, Game* g, Item::Team t, Item::Direction dir, Weapon::Type Type, int dis_limit, double sp):Item(r, c, g, dir, t, Item::Category::Weapon), distance_limit(dis_limit), type(Type)
{
    current_distance = 0;
    step_accum = 0;
    speed = sp;
}

void Weapon::move()
{
    step_accum += speed;
    if (step_accum >= 1.0)
    {
        int step = (int)step_accum;
        current_distance += step;
        step_accum -= step;
        int nr = row + DR[static_cast<int>(dir)];
        int nc = col + DC[static_cast<int>(dir)];
        path.push_back({nr, nc});
    }
}

void Weapon::set_position(int new_r, int new_c)
{
    row = new_r;
    col = new_c;
}
