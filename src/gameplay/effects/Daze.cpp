#include "Daze.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Daze::Daze(): Effect("Daze", "Disorients the target, slowing their movements and reflexes.", 3, false){}

Daze::~Daze(){}

//Ngasih effect di suatu unit
void Daze::apply(Unit *unit, Unit *other){
    (void)other; 
    cout << "Daze effect is activated!" << endl;
    unit->setAgility(unit->getAgility()-3*Effect::getRarity()); 
}

//Menghilangkan effect di suatu unit
void Daze::remove(Unit *unit, Unit *other){
    (void)other; 
    unit->setAgility(unit->getAgility()+3*Effect::getRarity()); 
}