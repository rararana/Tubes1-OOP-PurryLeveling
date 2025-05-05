#include "Drain.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Drain::Drain(): Effect("Drain", "Instantly reduces enemy's mana by 20.", 1, false){}

Drain::~Drain(){}

//Ngasih effect di suatu unit
void Drain::apply(Unit *unit, Unit *other){ 
    (void)other;
    cout << "Drain effect is activated!" << endl;
    unit->setCurrentMana(unit->getCurrentMana()-20*Effect::getRarity()); 
}

//Menghilangkan effect di suatu unit
void Drain::remove(Unit *unit, Unit *other){
    (void)unit;
    (void)other;
}