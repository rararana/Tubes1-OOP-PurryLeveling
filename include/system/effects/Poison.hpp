#ifndef POISON_HPP
#define POISON_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>
using namespace std;

class Unit;

class Poison: public Effect{
private:
    int healthRegenDiff;
public:
    Poison();
    ~Poison();
    //Ngasih effect di suatu unit
    void apply(Unit *unit) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit) override;
};

#endif