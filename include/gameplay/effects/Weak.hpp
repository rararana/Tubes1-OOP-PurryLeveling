#ifndef WEAK_HPP
#define WEAK_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Weak: public Effect{
private:
    int attackDamageDiff;
public:
    Weak();
    ~Weak();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif