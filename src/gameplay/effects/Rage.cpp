#include "../../../include/system/effects/Rage.hpp"
#include "../../../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Rage::Rage(): Effect("Rage", "All stats are multiplied by 1.5x once HP falls below 20%.", MAX_BATTLE_TURN){}

Rage::~Rage(){}

//Ngasih effect di suatu unit
void Rage::apply(Unit *unit, Unit *other = nullptr){ 
    strDiff = 1.5*unit->getStrength();
    intDiff = 1.5*unit->getIntelligence();
    agiDiff = 1.5*unit->getAgility();
    unit->setStrength(unit->getStrength()+strDiff);
    unit->setIntelligence(unit->getIntelligence()+intDiff);
    unit->setAgility(unit->getAgility()+agiDiff);
}

//Menghilangkan effect di suatu unit
void Rage::remove(Unit *unit, Unit *other = nullptr){ 
    unit->setStrength(unit->getStrength()-strDiff);
    unit->setIntelligence(unit->getIntelligence()-intDiff);
    unit->setAgility(unit->getAgility()-agiDiff);
}