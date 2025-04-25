#ifndef DEFENSE_HPP
#define DEFENSE_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>
using namespace std;

class Unit;

class Defense: public Effect{
private:
    int attackDamageDiff;
public:
    Defense();
    ~Defense();
    //Ngasih effect di suatu unit
    void apply(Unit *unit) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit) override;
};

#endif