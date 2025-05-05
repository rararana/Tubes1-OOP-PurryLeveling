#include "Leech.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Leech::Leech(): Effect("Leech", "Upon dealing damage, there is an 0.8 chance to restore health based on the damage inflicted.", 1, true, true){}

Leech::~Leech(){}

//Ngasih effect di suatu unit
// unit = self, other = enemy
void Leech::apply(Unit *unit, Unit *other){
    target = other;
    cout << "Leech effect is activated!" << endl;
    other->setCurrentHealth(other->getCurrentHealth()-0.3*unit->getAttackDamage()*Effect::getRarity());
    unit->setCurrentHealth(unit->getCurrentHealth()+0.3*Effect::getRarity()*unit->getCurrentHealth());
}

//Menghilangkan effect di suatu unit
void Leech::remove(Unit *unit, Unit *other){
    (void)unit;
    (void)other;
}