#include "../../../include/system/effects/Defense.hpp"
#include "../../../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Defense::Defense(): Effect("Defense", "Increases resistance to incoming damage, reducing physical or magical harm.", 1){}

Defense::~Defense(){}

//Ngasih effect di suatu unit
void Defense::apply(Unit *unit, Unit *other = nullptr){ 
    unit->setAttackDamage(unit->getAttackDamage()-3);
}

//Menghilangkan effect di suatu unit
void Defense::remove(Unit *unit, Unit *other = nullptr){ 
    unit->setAttackDamage(unit->getAttackDamage()+3); 
}