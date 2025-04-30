#include "Enchant.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Enchant::Enchant(): Effect("Enchant", "For 4 turns, basic attacks scale with half of INT.", 4, true){}

Enchant::~Enchant(){}

//Ngasih effect di suatu unit
void Enchant::apply(Unit *unit, Unit *other){ 
    (void)other;
    cout << "Enchant effect is activated!" << endl;
    attackDamageDiff = (unit->getAttackDamage()*Effect::getRarity()*0.5*unit->getIntelligence())-unit->getAttackDamage();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Enchant::remove(Unit *unit, Unit *other){ 
    (void)other;
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}