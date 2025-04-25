#ifndef BURN_HPP
#define BURN_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>
using namespace std;

class Unit;

class Burn: public Effect{
public:
    Burn();
    ~Burn();
    //Ngasih effect di suatu unit
    void apply(Unit *unit) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit) override;
};

#endif