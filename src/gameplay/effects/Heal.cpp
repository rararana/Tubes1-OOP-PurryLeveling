#include "Heal.hpp"
#include "Unit.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Heal::Heal(): Effect("Heal", "Restores a portion of the target's health instantly.", 1, true){}

Heal::~Heal(){}

//Ngasih effect di suatu unit
void Heal::apply(Unit *unit, Unit *other){
    cout << "Heal effect is activated!" << endl;
    if(dynamic_cast<Mob*>(unit)){
        Mob* enemy = dynamic_cast<Mob*>(unit);
        healValue = enemy->getHealValue();
    }
    unit->setCurrentHealth(min(100, static_cast<int>(unit->getCurrentHealth()+unit->getIntelligence()*healValue*Effect::getRarity()))); 
}

//Menghilangkan effect di suatu unit
void Heal::remove(Unit *unit, Unit *other){}