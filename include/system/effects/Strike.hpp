#ifndef STRIKE_HPP
#define STRIKE_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>
using namespace std;

class Unit;
class Character;

class Strike: public Effect{
private:
    int attackDamageDiff;
public:
    Strike();
    ~Strike();
    //Ngasih effect di suatu unit
    void apply(Unit *unit) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit) override;
};

#endif