#ifndef ENCHANT_HPP
#define ENCHANT_HPP

#include "Effect.hpp"
#include <string>
#include <iostream>

class Unit;
class Character;
class Mob;

class Enchant: public Effect{
private:
    int attackDamageDiff;
public:
    Enchant();
    ~Enchant();
    //Ngasih effect di suatu unit
    void apply(Unit *unit, Unit *other = nullptr) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit, Unit *other = nullptr) override;
};

#endif