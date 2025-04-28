#include "Poison.hpp"
#include "Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Poison::Poison(): Effect("Poison", "Inflicts a lingering toxin, draining target's health and halting their health regeneration.", 3, false){}

Poison::~Poison(){}

//Ngasih effect di suatu unit
void Poison::apply(Unit *unit, Unit *other = nullptr){
    cout << "Poison effect is activated!" << endl;
    healthRegenDiff = unit->getHealthRegen(); 
    unit->setCurrentHealth(unit->getCurrentHealth()-5);
    unit->setHealthRegen(0);
}

//Menghilangkan effect di suatu unit
void Poison::remove(Unit *unit, Unit *other = nullptr){ 
    unit->setHealthRegen(unit->getHealthRegen()+healthRegenDiff);
}