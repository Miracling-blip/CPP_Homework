
#pragma once
#include"Hunter.h"

class Shooter:public Hunter
{
public:
    void update();
    ~Shooter() = default;
    Shooter(Game* g, int r, int c);
};
