#ifndef RUIN_HPP
#define RUIN_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;

class Ruin: public Effect{
public:
    Ruin();
    ~Ruin();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif