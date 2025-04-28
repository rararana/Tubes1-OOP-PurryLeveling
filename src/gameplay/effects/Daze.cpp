#include "Daze.hpp"
#include "Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Daze::Daze(): Effect("Daze", "Disorients the target, slowing their movements and reflexes.", 3, false){}

Daze::~Daze(){}

//Ngasih effect di suatu unit
void Daze::apply(Unit *unit, Unit *other){ 
    cout << "Drizzle effect is activated!" << endl;
    unit->setAgility(unit->getAgility()-3*Effect::getRarity()); 
}

//Menghilangkan effect di suatu unit
void Daze::remove(Unit *unit, Unit *other){ 
    unit->setAgility(unit->getAgility()+3*Effect::getRarity()); 
}