#include "Reflect.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Reflect::Reflect(): Effect("Reflect", "Reflects a portion of incoming attack damage back to the attacker.", 1, true){}

Reflect::~Reflect(){}

//Ngasih effect di suatu unit
void Reflect::apply(Unit *unit, Unit *other){
    (void)other; 
    cout << "Reflect effect is activated!" << endl;
    int reflectedDamage = other->getAttackDamage()*0.5*Effect::getRarity();
    unit->setCurrentHealth(unit->getCurrentHealth()-reflectedDamage);
}

//Menghilangkan effect di suatu unit
void Reflect::remove(Unit *unit, Unit *other){
    (void)unit;
    (void)other;
}