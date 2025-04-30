#include "Bleed.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Bleed::Bleed(): Effect("Bleed", "Inflicts a deep cut that causes the target to lose health.", 1, true){}

Bleed::~Bleed(){}

//Ngasih effect di suatu unit
void Bleed::apply(Unit *unit, Unit *other){ 
    (void)other;
    cout << "Bleed effect is activated!" << endl;
    float levelMultiplier = max(1, 2*unit->getLevel()/3);
    attackDamageDiff = (unit->getAttackDamage()*levelMultiplier*Effect::getRarity())-unit->getAttackDamage();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Bleed::remove(Unit *unit, Unit *other){ 
    (void)other;
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}