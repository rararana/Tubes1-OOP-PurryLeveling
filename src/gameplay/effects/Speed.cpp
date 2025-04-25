#include "../include/system/effects/Speed.hpp"
#include "../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Speed::Speed(): Effect("Speed", "Increases resistance to incoming damage, reducing physical or magical harm.", 1){}

Speed::~Speed(){}

//Ngasih effect di suatu unit
void Speed::apply(Unit *unit, Unit *other = nullptr){
    attackDamageDiff = unit->getAttackDamage();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Speed::remove(Unit *unit, Unit *other = nullptr){ 
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}