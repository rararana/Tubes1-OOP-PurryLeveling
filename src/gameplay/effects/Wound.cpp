#include "Wound.hpp"
#include "Unit.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include <iostream>
#include <string>
#include <vector>

Wound::Wound(): Effect("Wound", "A deep injury that prevents natural recovery. Health regeneration is completely halted.", 3, false){}

Wound::~Wound(){}

//Ngasih effect di suatu unit
void Wound::apply(Unit *unit, Unit *other){
    (void)other;
    cout << "Wound effect is activated!" << endl;
    healthRegenDiff = unit->getHealthRegen(); 
    unit->setHealthRegen(0);
}

//Menghilangkan effect di suatu unit
void Wound::remove(Unit *unit, Unit *other){
    (void)other; 
    unit->setHealthRegen(unit->getHealthRegen()+healthRegenDiff);
}