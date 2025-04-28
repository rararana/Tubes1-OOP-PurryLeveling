#include "ManaRegen.hpp"
#include "Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

ManaRegen::ManaRegen(): Effect("Mana Regen", "Restores a portion of the target's ManaRegen instantly.", 1, true){}

ManaRegen::~ManaRegen(){}

//Ngasih effect di suatu unit
void ManaRegen::apply(Unit *unit, Unit *other = nullptr){
    cout << "Mana Regen effect is activated!" << endl;
    int manaMultiplier = max(1, unit->getLevel()/2);
    unit->setManaRegen(unit->getCurrentMana()+min(100, 10*manaMultiplier*Effect::getRarity())); 
}

//Menghilangkan effect di suatu unit
void ManaRegen::remove(Unit *unit, Unit *other = nullptr){}