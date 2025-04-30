#ifndef EMPOWER_HPP
#define EMPOWER_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Empower: public Effect{
private:
    int attackDamageDiff;
public:
    Empower();
    ~Empower();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif