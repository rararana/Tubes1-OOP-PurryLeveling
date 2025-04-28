#include "Strike.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Strike::Strike(): Effect("Strike", "Delivers a precise blow that continues to deal damage over time.", 1, true){}

Strike::~Strike(){}

//Ngasih effect di suatu unit
void Strike::apply(Unit *unit, Unit *other = nullptr){ 
    cout << "Strike effect is activated!" << endl;
    attackDamageDiff = unit->getAttackDamage()*2*Effect::getRarity();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Strike::remove(Unit *unit, Unit *other = nullptr){ 
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}