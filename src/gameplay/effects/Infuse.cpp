#include "Infuse.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Infuse::Infuse(): Effect("Infuse", "For 3 turns, basic attack damage is multiplied by your Intelligence.", 3, true){}

Infuse::~Infuse(){}

//Ngasih effect di suatu unit
void Infuse::apply(Unit *unit, Unit *other){
    (void)other;
    cout << "Infuse effect is activated!" << endl;
    attackDamageDiff = (unit->getIntelligence()-1)*unit->getAttackDamage()*Effect::getRarity();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff); 
}

//Menghilangkan effect di suatu unit
void Infuse::remove(Unit *unit, Unit *other){
    (void)other;
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}