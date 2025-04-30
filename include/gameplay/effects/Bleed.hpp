#ifndef BLEED_HPP
#define BLEED_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Bleed: public Effect{
private:
    int attackDamageDiff;
public:
    Bleed();
    ~Bleed();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif