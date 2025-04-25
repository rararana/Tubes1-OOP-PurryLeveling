#ifndef DAZE_HPP
#define DAZE_HPP

#include "../Effect.hpp"
#include <string>
#include <iostream>
using namespace std;

class Unit;

class Daze: public Effect{
public:
    Daze();
    ~Daze();
    //Ngasih effect di suatu unit
    void apply(Unit *unit) override;
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit) override;
};

#endif