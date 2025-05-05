#include "Wither.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Wither::Wither(): Effect("Wither", "For 5 turns, reduces Attack and Defense Power by 30%.", 5, true, true){}

Wither::~Wither(){}

//Ngasih effect di suatu unit
void Wither::apply(Unit *unit, Unit *other){
    target = other;
    cout << "Wither effect is activated!" << endl;
    selfDamageDiff = unit->getAttackDamage()*0.3*Effect::getRarity();
    targetDamageDiff = other->getAttackDamage()*0.3*Effect::getRarity();
    unit->setAttackDamage(unit->getAttackDamage()+selfDamageDiff);
    other->setAttackDamage(other->getAttackDamage()-targetDamageDiff);
}

//Menghilangkan effect di suatu unit
void Wither::remove(Unit *unit, Unit *other){ 
    unit->setAttackDamage(unit->getAttackDamage()-selfDamageDiff);
    other->setAttackDamage(other->getAttackDamage()+targetDamageDiff);
}