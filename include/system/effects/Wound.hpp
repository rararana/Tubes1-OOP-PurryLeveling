#ifndef WOUND_HPP
#define WOUND_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>
using namespace std;

class Unit;

class Wound: public Effect{
private:
    int healthRegenDiff;
public:
    Wound();
    ~Wound();
    //Ngasih effect di suatu unit
    void apply(Unit *unit) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit) override;
};

#endif