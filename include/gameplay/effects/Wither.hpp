#ifndef WITHER_HPP
#define WITHER_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Wither: public Effect{
private:
    int selfDamageDiff;
    int targetDamageDiff;
public:
    Wither();
    ~Wither();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif