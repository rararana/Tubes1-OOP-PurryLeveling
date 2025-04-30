#include "Devastate.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Devastate::Devastate(): Effect("Devastate", "Deals 250% basic damage.", 1, true){}

Devastate::~Devastate(){}

//Ngasih effect di suatu unit
void Devastate::apply(Unit *unit, Unit *other){
    (void)other;
    cout << "Devastate effect is activated!" << endl; 
    attackDamageDiff = unit->getAttackDamage()*2.5*Effect::getRarity();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Devastate::remove(Unit *unit, Unit *other){ 
    (void)other;
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}