#ifndef RAGE_HPP
#define RAGE_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Rage: public Effect{
private:
    int strDiff, intDiff, agiDiff;
public:
    Rage();
    ~Rage();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif