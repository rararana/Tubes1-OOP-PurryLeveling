#include "../include/system/effects/Daze.hpp"
#include "../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

Daze::Daze(): Effect("Daze", "Disorients the target, slowing their movements and reflexes.", 3){}

Daze::~Daze(){}

//Ngasih effect di suatu unit
void Daze::apply(Unit *unit){ 
    unit->setAgility(unit->getAgility()-3); 
}

//Menghilangkan effect di suatu unit
void Daze::remove(Unit *unit){ 
    unit->setAgility(unit->getAgility()+3); 
}