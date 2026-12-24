#include"Tank.h"
#include"Game.h"
using namespace std;

Tank::Tank(int r, int c, Game* g, Type type, Item::Team team, int, int hp, double speed, int bullet, int mine, int rocket, int bullet_damage, int rocket_damage, int mine_damage):Item(r, c, g, Direction::UP, team, Item::Category::Tank), hp(hp), bullet(bullet), rocket(rocket), mine(mine), bullet_damage(bullet_damage), rocket_damage(rocket_damage), mine_damage(mine_damage), type(type), speed(speed)
{
    step = 0.0;
    bullet_accum = rocket_accum = mine_accum = 0;
    shoot_bullet_accum = shoot_rocket_accum = set_mine_accum = 0;
}

void Tank::increase_bullet(int& bullet_accum, int accum_speed, int max_volumn)
{
    if(bullet_accum >= accum_speed && bullet <= max_volumn)
    {
        bullet++;
        bullet_accum -= accum_speed;
    }
}

void Tank::increase_mine(int& mine_accum, int accum_speed, int max_volumn)
{
    if(mine_accum >= accum_speed && mine <= max_volumn)
    {
        mine++;
        mine_accum -= accum_speed;
    }
}

void Tank::increase_rocket(int& rocket_accum, int accum_speed, int max_volumn)
{
    if(rocket_accum >= accum_speed && rocket <= max_volumn)
    {
        rocket++;
        rocket_accum -= accum_speed;
    }
}

void Tank::tick_accum()
{
    bullet_accum++;
    rocket_accum++;
    mine_accum++;
}

void Tank::prepare_path()
{
    path.clear();
    path.push_back({row, col});
    move();
}

void Tank::move()
{
    step += speed;
    while (step >= 1.0)
    {
        int nr = row + DR[static_cast<int>(dir)];
        int nc = col + DC[static_cast<int>(dir)];
        path.push_back({nr, nc});
        step -= 1.0;
    }
}

void Tank::set_random_direction()
{
    int random = rand() % 4;
    if(random == 0)
    {
        dir = Item::Direction::UP;
    }
    else if(random == 1)
    {
        dir = Item::Direction::DOWN;
    }
    else if(random == 2)
    {
        dir = Item::Direction::LEFT;
    }
    else
    {
        dir = Item::Direction::RIGHT;
    }
}

void Tank::set_damage(int bullet_hurt, int rocket_hurt, int mine_hurt)
{
    bullet_damage = bullet_hurt;
    rocket_damage = rocket_hurt;
    mine_damage = mine_hurt;
}
