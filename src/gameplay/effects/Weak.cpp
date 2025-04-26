#include "../../../include/system/effects/Weak.hpp"
#include "../../../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Weak::Weak(): Effect("Weak", "Reduces the target's strength, lowering their attack damage.", 2){}

Weak::~Weak(){}

//Ngasih effect di suatu unit
void Weak::apply(Unit *unit, Unit *other = nullptr){ 
    attackDamageDiff = unit->getAttackDamage()*0.3;
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Weak::remove(Unit *unit, Unit *other = nullptr){ 
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}