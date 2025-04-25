#ifndef MANAREGEN_HPP
#define MANAREGEN_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>
using namespace std;

class Unit;
class Character;

class ManaRegen: public Effect{
public:
    ManaRegen();
    ~ManaRegen();
    //Ngasih effect di suatu unit
    void apply(Unit *unit) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit) override;
};

#endif