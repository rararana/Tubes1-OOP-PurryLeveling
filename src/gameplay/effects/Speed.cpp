#include "Speed.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Speed::Speed(): Effect("Speed", "Attacking over time (twice) every turn.", 1, true){}

Speed::~Speed(){}

//Ngasih effect di suatu unit
void Speed::apply(Unit *unit, Unit *other){
    (void)other;
    cout << "Speed effect is activated!" << endl;
    attackDamageDiff = unit->getAttackDamage()*Effect::getRarity();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Speed::remove(Unit *unit, Unit *other){ 
    (void)other;
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}