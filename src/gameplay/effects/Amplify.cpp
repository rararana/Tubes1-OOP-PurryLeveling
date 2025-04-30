#include "Amplify.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Amplify::Amplify(): Effect("Amplify", "Enhances your basic damage by an additional half of your Intelligence.", 1, true){}

Amplify::~Amplify(){}

//Ngasih effect di suatu unit
void Amplify::apply(Unit *unit, Unit *other){ 
    (void)other;
    cout << "Amplify effect is activated!" << endl;
    attackDamageDiff = 0.5*unit->getIntelligence();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Amplify::remove(Unit *unit, Unit *other){ 
    (void)other;
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}