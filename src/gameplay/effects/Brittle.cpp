#include "Brittle.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Brittle::Brittle(): Effect("Brittle", "Next attack deals 0.02 increased basic damage.", 1, true){}

Brittle::~Brittle(){}

//Ngasih effect di suatu unit
void Brittle::apply(Unit *unit, Unit *other){
    (void)other;
    cout << "Brittle effect is activated!" << endl;
    attackDamageDiff = Effect::getRarity()*1.02*unit->getAttackDamage()-unit->getAttackDamage();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff); 
}

//Menghilangkan effect di suatu unit
void Brittle::remove(Unit *unit, Unit *other){
    (void)other;
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}