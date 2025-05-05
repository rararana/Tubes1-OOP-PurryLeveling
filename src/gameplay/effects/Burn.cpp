#include "Burn.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Burn::Burn(): Effect("Burn", "Sets the target ablaze, dealing more damage.", 1, true){}

Burn::~Burn(){}

//Ngasih effect di suatu unit
void Burn::apply(Unit *unit, Unit *other){ 
    (void)other;
    cout << "Burn effect is activated!" << endl;
    unit->setAttackDamage(unit->getAttackDamage()+Effect::getRarity()*3);
}

//Menghilangkan effect di suatu unit
void Burn::remove(Unit *unit, Unit *other){ 
    (void)other;
    unit->setAttackDamage(unit->getAttackDamage()-Effect::getRarity()*3); 
}