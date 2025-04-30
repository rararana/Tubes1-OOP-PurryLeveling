#ifndef DEVASTATE_HPP
#define DEVASTATE_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Devastate: public Effect{
private:
    int attackDamageDiff;
public:
    Devastate();
    ~Devastate();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif