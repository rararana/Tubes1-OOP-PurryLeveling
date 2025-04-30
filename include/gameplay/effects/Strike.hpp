#ifndef STRIKE_HPP
#define STRIKE_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Strike: public Effect{
private:
    int attackDamageDiff;
public:
    Strike();
    ~Strike();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif