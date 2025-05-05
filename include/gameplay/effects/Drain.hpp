#ifndef DRAIN_HPP
#define DRAIN_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Drain: public Effect{
public:
    Drain();
    ~Drain();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif
