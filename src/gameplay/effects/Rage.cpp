#include "Rage.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Rage::Rage(): Effect("Rage", "All stats are multiplied by 1.5x once HP falls below 20%.", MAX_BATTLE_TURN, true){}

Rage::~Rage(){}

//Ngasih effect di suatu unit
void Rage::apply(Unit *unit, Unit *other){ 
    (void)other;
    cout << "Rage effect is activated!" << endl;
    strDiff = 1.5*unit->getStrength()*Effect::getRarity();
    intDiff = 1.5*unit->getIntelligence()*Effect::getRarity();
    agiDiff = 1.5*unit->getAgility()*Effect::getRarity();
    unit->setStrength(unit->getStrength()+strDiff);
    unit->setIntelligence(unit->getIntelligence()+intDiff);
    unit->setAgility(unit->getAgility()+agiDiff);
}

//Menghilangkan effect di suatu unit
void Rage::remove(Unit *unit, Unit *other){ 
    (void)other;
    unit->setStrength(unit->getStrength()-strDiff);
    unit->setIntelligence(unit->getIntelligence()-intDiff);
    unit->setAgility(unit->getAgility()-agiDiff);
}