#include "../../../include/system/effects/Burn.hpp"
#include "../../../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Burn::Burn(): Effect("Burn", "Sets the target ablaze, dealing more damage.", 1){}

Burn::~Burn(){}

//Ngasih effect di suatu unit
void Burn::apply(Unit *unit, Unit *other = nullptr){ 
    unit->setAttackDamage(unit->getAttackDamage()+3);
}

//Menghilangkan effect di suatu unit
void Burn::remove(Unit *unit, Unit *other = nullptr){ 
    unit->setAttackDamage(unit->getAttackDamage()-3); 
}