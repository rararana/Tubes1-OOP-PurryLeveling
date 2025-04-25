#ifndef BLEED_HPP
#define BLEED_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>
using namespace std;

class Unit;
class Character;

class Bleed: public Effect{
private:
    int attackDamageDiff;
public:
    Bleed();
    ~Bleed();
    //Ngasih effect di suatu unit
    void apply(Unit *unit) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit) override;
};

#endif