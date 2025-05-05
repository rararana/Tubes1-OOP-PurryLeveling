#include "Defense.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Defense::Defense(): Effect("Defense", "Increases resistance to incoming damage, reducing physical or magical harm.", 1, false){}

Defense::~Defense(){}

//Ngasih effect di suatu unit
void Defense::apply(Unit *unit, Unit *other){ 
    (void)other;
    cout << "Defense effect is activated!" << endl;
    unit->setAttackDamage(unit->getAttackDamage()-3*Effect::getRarity());
}

//Menghilangkan effect di suatu unit
void Defense::remove(Unit *unit, Unit *other){ 
    (void)other;
    unit->setAttackDamage(unit->getAttackDamage()+3*Effect::getRarity()); 
}