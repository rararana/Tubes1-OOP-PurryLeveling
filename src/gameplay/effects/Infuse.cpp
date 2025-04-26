#include "../../../include/system/effects/Infuse.hpp"
#include "../../../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Infuse::Infuse(): Effect("Infuse", "For 3 turns, basic attack damage is multiplied by your Intelligence.", 3){}

Infuse::~Infuse(){}

//Ngasih effect di suatu unit
void Infuse::apply(Unit *unit, Unit *other = nullptr){
    attackDamageDiff = (unit->getIntelligence()-1)*unit->getAttackDamage();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff); 
}

//Menghilangkan effect di suatu unit
void Infuse::remove(Unit *unit, Unit *other = nullptr){
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}