#include "../../../include/system/effects/Strike.hpp"
#include "../../../include/Unit.hpp"
#include "../../../include/Character.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Strike::Strike(): Effect("Strike", "Delivers a precise blow that continues to deal damage over time.", 1){}

Strike::~Strike(){}

//Ngasih effect di suatu unit
void Strike::apply(Unit *unit, Unit *other = nullptr){ 
    Character* player = dynamic_cast<Character*>(unit);
    attackDamageDiff = unit->getAttackDamage();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Strike::remove(Unit *unit, Unit *other = nullptr){ 
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}