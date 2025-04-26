#include "../../../include/system/effects/Drain.hpp"
#include "../../../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>

Drain::Drain(): Effect("Drain", "Instantly reduces enemy's mana by 20.", 1){}

Drain::~Drain(){}

//Ngasih effect di suatu unit
void Drain::apply(Unit *unit, Unit *other = nullptr){ 
    unit->setCurrentMana(unit->getCurrentMana()-20); 
}

//Menghilangkan effect di suatu unit
void Drain::remove(Unit *unit, Unit *other = nullptr){}