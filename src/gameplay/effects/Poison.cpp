#include "../include/system/effects/Poison.hpp"
#include "../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

Poison::Poison(): Effect("Poison", "Inflicts a lingering toxin, draining target's health and halting their health regeneration.", 3){}

Poison::~Poison(){}

//Ngasih effect di suatu unit
void Poison::apply(Unit *unit){
    healthRegenDiff = unit->getHealthRegen(); 
    unit->setCurrentHealth(unit->getCurrentHealth()-5);
    unit->setHealthRegen(0);
}

//Menghilangkan effect di suatu unit
void Poison::remove(Unit *unit){ 
    unit->setHealthRegen(unit->getHealthRegen()+healthRegenDiff);
}