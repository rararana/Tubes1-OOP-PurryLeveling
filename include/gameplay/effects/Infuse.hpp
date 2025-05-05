#ifndef INFUSE_HPP
#define INFUSE_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Infuse: public Effect{
private:
    int attackDamageDiff;
public:
    Infuse();
    ~Infuse();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif