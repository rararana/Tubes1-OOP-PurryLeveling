#ifndef MANAREGEN_HPP
#define MANAREGEN_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class ManaRegen: public Effect{
public:
    ManaRegen();
    ~ManaRegen();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif