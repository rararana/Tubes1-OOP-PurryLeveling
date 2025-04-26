#include "../../../include/system/effects/Absorb.hpp"
#include "../../../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Absorb::Absorb(): Effect("Absorb", "Next turn target loses 30% of dealt damage. 80% chance it heals instead.", 2){}

Absorb::~Absorb(){}

//Ngasih effect di suatu unit
// unit = self, other = enemy
void Absorb::apply(Unit *unit, Unit *other){
    if(getRemainingDuration() == 1){
        unit->setCurrentHealth(unit->getCurrentHealth()+0.3*unit->getAttackDamage());
        other->setCurrentHealth(unit->getCurrentHealth()-0.3*unit->getAttackDamage());
    }
}

//Menghilangkan effect di suatu unit
void Absorb::remove(Unit *unit, Unit *other){}