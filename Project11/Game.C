#include"Game.h"
#include"MyTank.h"
#include"Bullet.h"
#include"Rocket.h"
#include"Mine.h"
#include"MyTank.h"
#include"LightTank.h"
#include"NormalTank.h"
#include"HeavyTank.h"
#include"Obstacle.h"
#include"Bomber.h"
#include <sys/time.h>
#include <stdlib.h>
#include <ctime>
#include <unistd.h>
#include <iostream>
#include <cstddef>
#include <fstream>
using namespace std;

Game::Game(int row, int col):grid(row, col), row_size(row), col_size(col), is_over(false)
{
    player = new MyTank(15, 40, this, Item::Team::Player, 0);
    tanks.push_back(player);
    player_row = 15; player_col = 40;
    grid.get(player_row, player_col).push_back(player);
    bloodpack_accum = 0;
    bomber_accum = 0;
}

vector<string> Game::loadMap(const string& filename)
{
    vector<string> map;
    ifstream fin(filename);
    if (!fin.is_open())
    {
        cerr << "cannot open map file: " << filename << endl;
        return map;
    }
    string line;
    while (getline(fin, line))
    {
        map.push_back(line);
    }
    return map;
}

void Game::beginning_map(const vector<string>& map)
{
    for (int i = 0; i < (int)map.size(); i++)
    {
        for (int j = 0; j < col_size; j++)
        {
            gui.paintat(i, j, map[i][j]);
            if(map[i][j] == 'X')
            {
                grid.get(i, j).push_back(new Obstacle(i, j, this, Obstacle::Type::undestroyable));
            }
            else if(map[i][j] == '#')
            {
                grid.get(i, j).push_back(new Obstacle(i, j, this, Obstacle::Type::destroyable));
            }
        }
    }
    gui.redraw();
}

void Game::clear_items()
{
    for (int i = 0; i < row_size; i++)
    {
        for (int j = 0; j < col_size; j++)
        {
            vector<Item*>& cell = grid.get(i, j);
            for (auto* item : cell)
            {
                delete item;
            }
            cell.clear();
        }
    }
    tanks.clear();
    weapons.clear();
    bloodpacks.clear();
    player = nullptr;
    player_row = 0;
    player_col = 0;
}

void Game::next_level()
{
    level++;
    clear_items();
    enemy_tank = 0;
    enemy_killed = 0;
    enemy_total = 20;
    bloodpack_accum = 0;
    bomber_accum = 0;
    turn = 0;
    level_cleared = false;

    player = new MyTank(15, 40, this, Item::Team::Player, 0);
    tanks.push_back(player);
    player_row = 15;
    player_col = 40;
    grid.get(player_row, player_col).push_back(player);

    string map_file = (level == 1) ? "map_level1.txt" : "map_level2.txt";
    vector<string> map = loadMap(map_file);
    gui.clear();
    beginning_map(map);
}

bool Game::add_bullet_at(int row, int col, Item::Team t, Item::Direction d)
{
    if(row < 0 || row >= row_size || col < 0 || col >= col_size)
    {
        return false;
    }
    Weapon* bullet = new Bullet(row, col, this, t, d, Weapon::Type::bullet);
    grid.get(row, col).push_back(bullet);
    weapons.push_back(bullet);
    return true;
}

bool Game::add_rocket_at(int row, int col, Item::Team t, Item::Direction d)
{
    if(row < 0 || row >= row_size || col < 0 || col >= col_size)
    {
        return false;
    }
    Weapon* rocket = new Rocket(row, col, this, t, d, Weapon::Type::rocket);
    grid.get(row, col).push_back(rocket);
    weapons.push_back(rocket);
    return true;
}

bool Game::add_mine_at(int row, int col, Item::Team t, Item::Direction d)
{
    if(row < 0 || row >= row_size || col < 0 || col >= col_size)
    {
        return false;
    }
    Weapon* mine = new Mine(row, col, this, t, d, Weapon::Type::mine);
    grid.get(row, col).push_back(mine);
    weapons.push_back(mine);
    return true;
}

void Game::play()
{
    string map_file = (level == 1) ? "map_level1.txt" : "map_level2.txt";
    vector<string> map = loadMap(map_file);

    gui.clear();
    beginning_map(map);

    struct timeval time_now;
    gettimeofday(&time_now, NULL);
    long long oldTime = (long long)time_now.tv_sec * 1000 + time_now.tv_usec / 1000;
    long long currentTime = oldTime;

    while (!is_over)
    {
        bloodpack_accum++;
        bomber_accum++;

        if(bloodpack_accum >= 300)
        {
            int random_row = rand() % row_size, random_col = rand() % col_size;
            while(true)
            {
                bool is_obstacle = false;
                for(auto& item:grid.get(random_row,random_col))
                {
                    if(item->get_category() == Item::Category::Obstacle)
                    {
                        is_obstacle = true;
                        break;
                    }
                }
                if(is_obstacle == false)
                {
                    break;
                }
                else
                {
                    random_row = rand() % row_size;
                    random_col = rand() % col_size;
                }
            }
            BloodPack* bloodpack = new BloodPack(random_row, random_col, this);
            grid.get(random_row, random_col).push_back(bloodpack);
            bloodpacks.push_back(bloodpack);
            bloodpack_accum -= 300;
        }

        if(bomber_accum >= 1000)
        {
            Tank* bomber = new Bomber(row_size / 2, 4, this, Item::Team::neutral, 0);
            grid.get(row_size / 2, 4).push_back(bomber);
            tanks.push_back(bomber);
            bomber->set_direction(Item::Direction::RIGHT);
            bomber_accum -= 1000;
        }

        gettimeofday(&time_now, NULL);
        currentTime = (long long)time_now.tv_sec * 1000 + time_now.tv_usec / 1000;
        if (currentTime - oldTime < 100)
        {
            usleep(20000);
            continue;
        }

        int c = gui.get();

        int toward_row = player->get_toward().first, toward_col = player->get_toward().second;

        if (c == KEY_UP)
        {
            player->set_direction(Item::Direction::UP);
        }
        else if (c == KEY_DOWN)
        {
            player->set_direction(Item::Direction::DOWN);
        }
        else if (c == KEY_LEFT)
        {
            player->set_direction(Item::Direction::LEFT);
        }
        else if (c == KEY_RIGHT)
        {
            player->set_direction(Item::Direction::RIGHT);
        }
        else if (c == 'a' && player->get_mine() > 0)
        {
            if(add_mine_at(toward_row, toward_col, Item::Team::Player, player->get_direction()))
            {
                player->use_mine();
            }
        }
        else if (c == 'd' && player->get_rocket() > 0)
        {
            if(add_rocket_at(toward_row, toward_col, Item::Team::Player, player->get_direction()))
            {
                player->use_rocket();
            }
        }
        else if (c == ' ' && player->get_bullet() > 0)
        {
            if(add_bullet_at(toward_row, toward_col, Item::Team::Player, player->get_direction()))
            {
                player->use_bullet();
            }
        }
        else if(c == 'q')
        {
            is_over = true;
        }

        gui.clear();
        update_enemy();
        update(currentTime);
        if(player -> get_hp() <= 0)
        {
            is_over = true;
        }

        if (level_cleared == true && is_over == false)
        {
            gui.clear();
            if(level == 1)
            {
                gui.printMsg(row_size / 2, col_size / 2 - 10, "Congratulations! Level Clear!");
                gui.printMsg(row_size / 2 + 2, col_size / 2 - 10, "Press any key for next level...");
            }
            else
            {
                gui.printMsg(row_size / 2, col_size / 2 - 10, "Congratulations! You Win!");
                gui.printMsg(row_size / 2 + 2, col_size / 2 - 10, "Press any key to quit...");
            }
            gui.redraw();

            int next_key = gui.get();
            while (next_key == ERR)
            {
                usleep(20000);
                next_key = gui.get();
            }
            if(level == 1)
            {
                next_level();
                oldTime = currentTime;
                continue;
            }
            return;
        }

        gui.redraw();

        oldTime = currentTime;
    }
}

void Game::update_enemy()
{
    while(enemy_tank < enemy_number_limit)
    {
        int random = rand() % 3, which_side = rand() % 4;
        int enemy_row, enemy_col;
        bool find_it = false;
        if(which_side == 0)
        {
            for(int i = 0; i < 80; i++)
            {
                if(grid.get(0, i).size() == 0)
                {
                    find_it = true;
                    enemy_row = 0;
                    enemy_col = i;
                    break;
                }
            }
        }
        else if(which_side == 1)
        {
            for (int i = 0; i < 30; i++)
            {
                if(grid.get(i, 0).size() == 0)
                {
                    find_it = true;
                    enemy_row = i;
                    enemy_col = 0;
                    break;
                }
            }
        }
        else if(which_side == 2)
        {
            for (int i = 0; i < 80; i++)
            {
                if(grid.get(29, i).size() == 0)
                {
                    find_it = true;
                    enemy_row = 29;
                    enemy_col = i;
                    break;
                }
            }
        }
        else
        {
            for (int i = 0; i < 30; i++)
            {
                if(grid.get(i, 79).size() == 0)
                {
                    find_it = true;
                    enemy_row = i;
                    enemy_col = 79;
                    break;
                }
            }
        }
        if(find_it == true)
        {
            if(random == 0)
            {
                Tank* tank = new LightTank(enemy_row, enemy_col, this, Item::Team::Enemy, 0);
                grid.get(enemy_row, enemy_col).push_back(tank);
                tanks.push_back(tank);
            }
            else if(random == 1)
            {
                Tank* tank = new NormalTank(enemy_row, enemy_col, this, Item::Team::Enemy, 0);
                grid.get(enemy_row, enemy_col).push_back(tank);
                tanks.push_back(tank);
            }
            else
            {
                Tank* tank = new HeavyTank(enemy_row, enemy_col, this, Item::Team::Enemy, 0);
                grid.get(enemy_row, enemy_col).push_back(tank);
                tanks.push_back(tank);
            }
            enemy_tank++;
        }
    }
}

void Game::update(int tick)
{
    turn++;

    for (int i = 0; i < (int)tanks.size(); )
    {
        Tank* t = tanks[i];
        if (t->get_team() == Item::Team::Enemy && t->get_is_exist() == false)
        {
            int dr = t->get_row(), dc = t->get_col();
            vector<Item*>& cell = grid.get(dr, dc);
            for (size_t k = 0; k < cell.size(); k++)
            {
                if (cell[k] == t)
                {
                    cell.erase(cell.begin() + k);
                    break;
                }
            }
            delete t;
            tanks.erase(tanks.begin() + i);
            if (enemy_tank > 0)
            {
                enemy_tank--;
            }
            enemy_killed++;
        }
        else
        {
            i++;
        }
    }

    if (enemy_killed >= enemy_total)
    {
        level_cleared = true;
    }

    vector<vector<pair<int, int>>> tank_path;
    int tank_number = 0;

    for (auto item = bloodpacks.begin(); item != bloodpacks.end();)
    {
        int pack_row = (*item)->get_row(), pack_col = (*item)->get_col();
        if(abs(pack_row - player_row) <= 1 && abs(pack_col - player_col) <= 1)
        {
            (*item)->disappear();
            for(auto x = grid.get(pack_row, pack_col).begin(); x != grid.get(pack_row, pack_col).end(); x++)
            {
                if((*x) == (*item))
                {
                    grid.get(pack_row, pack_col).erase(x);
                    break;
                }
            }
            player->hp_increase_to(1000);
            delete (*item);
            item = bloodpacks.erase(item);
            continue;
        }
        item++;
    }

    for (int i = 0; i < (int)tanks.size(); i++)
    {
        tank_path.push_back(tanks[i]->update(tick));
        int old_r = tank_path[tank_number][0].first;
        int old_c = tank_path[tank_number][0].second;
        int new_r = old_r;
        int new_c = old_c;
        bool whether_move = false;
        for (int k = 0; k < (int)tank_path[tank_number].size(); k++)
        {
            int nr = tank_path[tank_number][k].first;
            int nc = tank_path[tank_number][k].second;
            if (nr < 0 || nr >= row_size || nc < 0 || nc >= col_size)
            {
                if(whether_bomber(tanks[i]))
                {
                    tanks[i]->disappear();
                }
                break;
            }
            bool whether_meet_obstacle = false;

            if(whether_bomber(tanks[i]) == false)
            {
                for(auto& item:grid.get(nr, nc))
                {
                    if(item->get_category() == Item::Category::Obstacle)
                    {
                        whether_meet_obstacle = true;
                    }
                }
                if(whether_meet_obstacle == true)
                {
                    break;
                }
            }
            new_r = nr;
            new_c = nc;
            whether_move = true;
        }
        if (whether_move)
        {
            vector<Item*>& old_cell = grid.get(old_r, old_c);
            for (size_t k = 0; k < old_cell.size(); k++)
            {
                if (old_cell[k] == tanks[i])
                {
                    old_cell.erase(old_cell.begin() + k);
                    break;
                }
            }

            tanks[i]->set_position(new_r, new_c);
            if(tanks[i]->get_type() == Tank::Type::my_tank)
            {
                player_row = new_r;
                player_col = new_c;
            }
            grid.get(new_r, new_c).push_back(tanks[i]);
        }
        tank_number++;
    }

    for (int i = 0; i < (int)tanks.size();)
    {
        if (tanks[i]->get_is_exist() == false && tanks[i]->get_team() == Item::Team::neutral)
        {
            int r = tanks[i]->get_row(), c = tanks[i]->get_col();
            vector<Item*>& cell = grid.get(r, c);
            for (size_t k = 0; k < cell.size(); k++)
            {
                if (cell[k] == tanks[i])
                {
                    cell.erase(cell.begin() + k);
                    break;
                }
            }
            delete tanks[i];
            tanks.erase(tanks.begin() + i);
        }
        else
        {
            i++;
        }
    }

    vector<vector<pair<int, int>>> weapon_path;
    for (int i = 0; i < (int)weapons.size(); i++)
    {
        vector<pair<int, int>> path = weapons[i]->update(tick);
        Item::Team shooter_team = weapons[i]->get_team();
        weapon_path.push_back(path);
        int old_r = weapons[i]->get_row();
        int old_c = weapons[i]->get_col();
        bool remove_weapon = false;

        if(weapons[i]->get_type() == Weapon::Type::mine)
        {
            bool whether_hit = false;
            for (auto& step:path)
            {
                int r = step.first, c = step.second;
                if (r < 0 || r >= row_size || c < 0 || c >= col_size)
                {
                    continue;
                }
                vector<Item*>& items = grid.get(r, c);
                for (auto& item:items)
                {
                    if(item->get_category() == Item::Category::Tank && item->get_is_exist() == true && item->get_category() != Item::Category::BloodPack)
                    {
                        if(whether_bomber(item))
                        {
                            continue;
                        }
                        if(shooter_team == Item::Team::neutral || item->get_team() != shooter_team)
                        {
                            whether_hit = true;
                            item->hit_by(weapons[i]);
                            break;
                        }
                    }
                }
                if(whether_hit == true)
                {
                    break;
                }
            }
            if (whether_hit == true)
            {
                remove_weapon = true;
            }
        }
        else
        {
            int new_r = old_r;
            int new_c = old_c;
            bool whether_move = false;
            bool disappear = false;
            for (int k = 0; k < (int)path.size(); k++)
            {
                int nr = path[k].first;
                int nc = path[k].second;
                if (nr < 0 || nr >= row_size || nc < 0 || nc >= col_size)
                {
                    disappear = true;
                    break;
                }
                new_r = nr;
                new_c = nc;
                whether_move = true;
            }
            if (disappear == true)
            {
                remove_weapon = true;
            }
            else if (whether_move == true)
            {
                bool whether_hit = false;
                for (auto& step:path)
                {
                    int r = step.first, c = step.second;
                    vector<Item*>& items = grid.get(r, c);
                    for (auto item = items.begin(); item != items.end(); item++)
                    {
                        if ((*item)->get_category() == Item::Category::Tank)
                        {
                            if(whether_bomber(*item) == false)
                            {
                                (*item)->hit_by(weapons[i]);
                                whether_hit = true;
                                break;
                            }
                        }
                        else if((*item)->get_team() == Item::Team::Enemy && shooter_team == Item::Team::Player)
                        {
                            (*item)->hit_by(weapons[i]);
                            whether_hit = true;
                            break;
                        }
                        else if((*item)->get_category() == Item::Category::Obstacle)
                        {
                            whether_hit = true;
                            if((*item)->whether_destroyable() == true)
                            {
                                delete (*item);
                                item = items.erase(item);
                                whether_hit = true;
                                break;
                            }
                        }
                    }
                    if (whether_hit == true)
                    {
                        break;
                    }
                }
                if (whether_hit == true)
                {
                    remove_weapon = true;
                }
                else
                {
                    vector<Item*>& old_cell = grid.get(old_r, old_c);
                    for (size_t k = 0; k < old_cell.size(); k++)
                    {
                        if (old_cell[k] == weapons[i])
                        {
                            old_cell.erase(old_cell.begin() + k);
                            break;
                        }
                    }
                    weapons[i]->set_position(new_r, new_c);
                    grid.get(new_r, new_c).push_back(weapons[i]);
                }
            }
        }
        if (remove_weapon == true)
        {
            vector<Item*>& old_cell = grid.get(old_r, old_c);
            for (size_t k = 0; k < old_cell.size(); k++)
            {
                if (old_cell[k] == weapons[i])
                {
                    old_cell.erase(old_cell.begin() + k);
                    break;
                }
            }
            weapons[i]->disappear();
            delete weapons[i];
            weapons.erase(weapons.begin() + i);
            weapon_path.erase(weapon_path.begin() + i);
            i--;
        }
    }
    
    vector<vector<Item*>> print_grid(row_size, vector<Item*>(col_size, nullptr));
    char whether_bomber[row_size][col_size] = {};
    for (int i = 0; i < row_size; i++)
    {
        for (int j = 0; j < col_size; j++)
        {
            if(whether_bomber[i][j] != '\0') { continue; }
            vector<Item*>& cell = grid.get(i, j);
            if (!cell.empty())
            {
                bool empty = true;
                vector<Item*> exist_item;
                for (auto& object:cell)
                {
                    if (object->get_is_exist() == true)
                    {
                        empty = false;
                        exist_item.push_back(object);
                    }
                }
                if(empty == false)
                {
                    print_grid[i][j] = exist_item[0];
                    for(auto& item:exist_item)
                    {
                        if(item->get_category() == Item::Category::Tank)
                        {
                            if(Game::whether_bomber(item))
                            {
                                print_grid[i][j] = item;
                                whether_bomber[i][j] = whether_bomber[i][j+1] = whether_bomber[i][j-1] = ' ';
                                whether_bomber[i][j+2] = whether_bomber[i][j+3] = whether_bomber[i][j-2] = whether_bomber[i][j-3] = '=';
                                whether_bomber[i+1][j+3] = whether_bomber[i-1][j-3] = '/';
                                whether_bomber[i-1][j+3] = whether_bomber[i+1][j-3] = '\\';
                                continue;
                            }
                        }
                        if(item->get_category() > print_grid[i][j]->get_category())
                        {
                            print_grid[i][j] = item;
                        }
                        else if(item->get_category() == print_grid[i][j]->get_category())
                        {
                            if(item->get_type_value() > print_grid[i][j]->get_type_value())
                            {
                                print_grid[i][j] = item;
                            }
                        }
                    }
                }
            }
        }
    }
    for(int i = 0; i < row_size; i++)
    {
        for (int j = 0; j < col_size; j++)
        {
            if(whether_bomber[i][j] != '\0')
            {
                gui.paintat(i, j, whether_bomber[i][j]);
            }
            else if(print_grid[i][j] != nullptr)
            {
                gui.paintat(i, j, print_grid[i][j]->get_symbol());
            }
        }
    }
    string status = "Turn: " + to_string(turn) + "   HP: " + to_string(player->get_hp()) + "   Bullet: " + to_string(player->get_bullet()) + "   Rocket: " + to_string(player->get_rocket()) + "   Mine: " + to_string(player->get_mine());
    gui.printMsg(row_size, 0, status.c_str());
}

void Game::select_exist_item(int i, int j, vector<Item*>& exist_item)
{
    Item* final_item = exist_item[0];
    for (auto& item:exist_item)
    {
        if(item->get_category() > final_item->get_category())
        {
            final_item = item;
        }
        else if(item->get_category() == final_item->get_category())
        {
            if(item->get_type_value() > final_item->get_type_value())
            {
                final_item = item;
            }
        }
    }
    gui.paintat(i, j, final_item->get_symbol());
}


Item::Direction Game::get_vintage_dir(int r,int c, Item::Team shooter_type)
{
    if (shooter_type == Item::Team::Player)
    {
        int min_distance = row_size * row_size + col_size * col_size;
        int enemy_row = 0, enemy_col = 0;
        for(auto& x:tanks)
        {
            if(x->get_type() == Tank::Type::my_tank)
            {
                continue;
            }
            int dr = abs(x->get_row() - r);
            int dc = abs(x->get_col() - c);
            int distance = dr * dr + dc * dc;
            if(distance < min_distance)
            {
                min_distance = distance;
                enemy_row = x->get_row();
                enemy_col = x->get_col();
            }
        }
        return target_at(enemy_row, enemy_col, r, c);
    }
    else
    {
        return target_at(player_row, player_col, r, c);
    }
}

Item::Direction Game::target_at(int target_row, int target_col, int shooter_row, int shooter_col)
{
    int dr = abs(target_row - shooter_row);
    int dc = abs(target_col - shooter_col);
    if (dr >= dc)
    {
        if (target_row <= shooter_row)
        {
            return Item::Direction::UP;
        }
        else
        {
            return Item::Direction::DOWN;
        }
    }
    else
    {
        if(target_col <= shooter_col)
        {
            return Item::Direction::LEFT;
        }
        else
        {
            return Item::Direction::RIGHT;
        }
    }
}

bool Game::whether_bomber(Item* item)
{
    if(item->get_category() == Item::Category::Tank)
    {
        Tank* tank = static_cast<Tank*>(item);
        if(tank->get_type() == Tank::Type::bomber)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}
