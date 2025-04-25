#include "../include/system/effects/Heal.hpp"
#include "../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

Heal::Heal(): Effect("Heal", "Restores a portion of the target's health instantly.", 1){}

Heal::~Heal(){}

//Ngasih effect di suatu unit
void Heal::apply(Unit *unit){
    // Mob* enemy = dynamic_cast<Mob*>(unit);
    // healValue = enemy.getHealValue();
    unit->setCurrentHealth(min(100, unit->getCurrentHealth()+(unit->getIntelligence()*healValue))); 
}

//Menghilangkan effect di suatu unit
void Heal::remove(Unit *unit){}