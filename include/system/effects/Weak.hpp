#ifndef WEAK_HPP
#define WEAK_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>
using namespace std;

class Unit;

class Weak: public Effect{
private:
    int attackDamageDiff;
public:
    Weak();
    ~Weak();
    //Ngasih effect di suatu unit
    void apply(Unit *unit) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit) override;
};

#endif