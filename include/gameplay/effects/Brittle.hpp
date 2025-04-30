#ifndef BRITTLE_HPP
#define BRITTLE_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Brittle: public Effect{
private:
    int attackDamageDiff;
public:
    Brittle();
    ~Brittle();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif