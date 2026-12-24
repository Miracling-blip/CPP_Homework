#pragma once
#include"Hunter.h"

class Boomer:public Hunter
{
public:
    void update();
    ~Boomer() = default;
    Boomer(Game* g, int r, int c);
};
