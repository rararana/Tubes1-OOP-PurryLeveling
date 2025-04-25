#ifndef HEAL_HPP
#define HEAL_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>
using namespace std;

class Unit;

class Heal: public Effect{
private:
    int healValue = 2;
public:
    Heal();
    ~Heal();
    //Ngasih effect di suatu unit
    void apply(Unit *unit) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit) override;
};

#endif