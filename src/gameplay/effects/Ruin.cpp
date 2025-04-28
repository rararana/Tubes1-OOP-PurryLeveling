#include "Ruin.hpp"
#include "Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Ruin::Ruin(): Effect("Ruin", "Next turn target loses 0.3 of dealt damage", 1, true){}

Ruin::~Ruin(){}

//Ngasih effect di suatu unit
// unit = self, other = enemy
void Ruin::apply(Unit *unit, Unit *other){
    cout << "Ruin effect is activated!" << endl;
    other->setCurrentHealth(other->getCurrentHealth()-0.3*unit->getAttackDamage()*Effect::getRarity());
}

//Menghilangkan effect di suatu unit
void Ruin::remove(Unit *unit, Unit *other){}