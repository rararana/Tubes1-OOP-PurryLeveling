#ifndef SPEED_HPP
#define SPEED_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>
using namespace std;

class Unit;

class Speed: public Effect{
private:
    int attackDamageDiff;
public:
    Speed();
    ~Speed();
    //Ngasih effect di suatu unit
    void apply(Unit *unit) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit) override;
};

#endif