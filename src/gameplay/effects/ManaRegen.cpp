#include "../../../include/system/effects/ManaRegen.hpp"
#include "../../../include/Unit.hpp"
#include "../../../include/Character.hpp"
#include <iostream>
#include <string>
#include <vector>

ManaRegen::ManaRegen(): Effect("Mana Regen", "Restores a portion of the target's ManaRegen instantly.", 1){}

ManaRegen::~ManaRegen(){}

//Ngasih effect di suatu unit
void ManaRegen::apply(Unit *unit, Unit *other = nullptr){
    Character* player = dynamic_cast<Character*>(unit);
    int manaMultiplier = max(1, player->getLevel()/2);
    unit->setManaRegen(min(100, unit->getManaRegen()*manaMultiplier)); 
}

//Menghilangkan effect di suatu unit
void ManaRegen::remove(Unit *unit, Unit *other = nullptr){}