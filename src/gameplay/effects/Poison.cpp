#include "Poison.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Poison::Poison(): Effect("Poison", "Inflicts a lingering toxin, draining target's health and halting their health regeneration.", 3, false){}

Poison::~Poison(){}

//Ngasih effect di suatu unit
void Poison::apply(Unit *unit, Unit *other){
    (void)other;
    cout << "Poison effect is activated!" << endl;
    healthRegenDiff = unit->getHealthRegen(); 
    unit->setCurrentHealth(unit->getCurrentHealth()-10);
    unit->setHealthRegen(0);
}

//Menghilangkan effect di suatu unit
void Poison::remove(Unit *unit, Unit *other){ 
    (void)other;
    unit->setHealthRegen(unit->getHealthRegen()+healthRegenDiff);
}