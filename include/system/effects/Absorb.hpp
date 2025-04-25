#ifndef ABSORB_HPP
#define ABSORB_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>

class Unit;

class Absorb: public Effect{
private:
    int AbsorbValue = 2;
public:
    Absorb();
    ~Absorb();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif