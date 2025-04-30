#include "Empower.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Empower::Empower(): Effect("Empower", "Deals 150% basic damage.", 1, true){}

Empower::~Empower(){}

//Ngasih effect di suatu unit
void Empower::apply(Unit *unit, Unit *other){ 
    (void)other;
    cout << "Empower effect is activated!" << endl;
    attackDamageDiff = unit->getAttackDamage()*1.5*Effect::getRarity();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Empower::remove(Unit *unit, Unit *other){ 
    (void)other;
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}