#include "Resist.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Resist::Resist(): Effect("Resist", "Reduces all incoming Attack Damage by 20%.", 1, false){}

Resist::~Resist(){}

//Ngasih effect di suatu unit
void Resist::apply(Unit *unit, Unit *other){ 
    (void)other;
    cout << "Resist effect is activated!" << endl;
    attackDamageDiff = 0.2*unit->getAttackDamage()*Effect::getRarity();
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Resist::remove(Unit *unit, Unit *other){ 
    (void)other;
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff); 
}