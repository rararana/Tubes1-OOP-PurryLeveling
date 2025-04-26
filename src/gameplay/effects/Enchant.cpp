#include "../../../include/system/effects/Enchant.hpp"
#include "../../../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Enchant::Enchant(): Effect("Enchant", "For 4 turns, basic attacks scale with half of INT.", 4){}

Enchant::~Enchant(){}

//Ngasih effect di suatu unit
void Enchant::apply(Unit *unit, Unit *other = nullptr){ 
    attackDamageDiff = (unit->getAttackDamage()*0.5*unit->getIntelligence())-unit->getAttackDamage();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Enchant::remove(Unit *unit, Unit *other = nullptr){ 
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}