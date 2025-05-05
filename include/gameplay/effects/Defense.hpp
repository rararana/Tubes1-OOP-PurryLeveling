#ifndef DEFENSE_HPP
#define DEFENSE_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Defense: public Effect{
private:
    int attackDamageDiff;
public:
    Defense();
    ~Defense();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif