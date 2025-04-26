#include "../../../include/system/effects/Daze.hpp"
#include "../../../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Daze::Daze(): Effect("Daze", "Disorients the target, slowing their movements and reflexes.", 3){}

Daze::~Daze(){}

//Ngasih effect di suatu unit
void Daze::apply(Unit *unit, Unit *other = nullptr){ 
    unit->setAgility(unit->getAgility()-3); 
}

//Menghilangkan effect di suatu unit
void Daze::remove(Unit *unit, Unit *other = nullptr){ 
    unit->setAgility(unit->getAgility()+3); 
}