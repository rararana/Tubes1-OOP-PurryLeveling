#include "../include/system/effects/Wound.hpp"
#include "../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

Wound::Wound(): Effect("Wound", "A deep injury that prevents natural recovery. Health regeneration is completely halted.", 3){}

Wound::~Wound(){}

//Ngasih effect di suatu unit
void Wound::apply(Unit *unit){
    healthRegenDiff = unit->getHealthRegen(); 
    unit->setHealthRegen(0);
}

//Menghilangkan effect di suatu unit
void Wound::remove(Unit *unit){ 
    unit->setHealthRegen(unit->getHealthRegen()+healthRegenDiff);
}