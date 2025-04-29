#include "Immunity.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Immunity::Immunity(): Effect("Immunity", "Enemy not getting attack for 1 turn", 1, false){}

Immunity::~Immunity(){}

//Ngasih effect di suatu unit
void Immunity::apply(Unit *unit, Unit *other){ 
    cout << "Immunity effect is activated!" << endl;
    unit->setStunned(true);
}

//Menghilangkan effect di suatu unit
void Immunity::remove(Unit *unit, Unit *other){ 
    unit->setStunned(false);
}