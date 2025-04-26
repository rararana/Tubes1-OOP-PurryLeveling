#include "../../../include/system/effects/Bleed.hpp"
#include "../../../include/Unit.hpp"
#include "../../../include/Character.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

Bleed::Bleed(): Effect("Bleed", "Inflicts a deep cut that causes the target to lose health.", 1){}

Bleed::~Bleed(){}

//Ngasih effect di suatu unit
void Bleed::apply(Unit *unit, Unit *other = nullptr){ 
    //INI BARU CHARACTER SOALNYA YANG DI DEFINE LEVEL NYA BARU CHARACTER
    Character* player = dynamic_cast<Character*>(unit);
    float levelMultiplier = max(1, 2*player->getLevel()/3);
    attackDamageDiff = (unit->getAttackDamage()*levelMultiplier)-unit->getAttackDamage();
    unit->setAttackDamage(unit->getAttackDamage()+attackDamageDiff);
}

//Menghilangkan effect di suatu unit
void Bleed::remove(Unit *unit, Unit *other = nullptr){ 
    unit->setAttackDamage(unit->getAttackDamage()-attackDamageDiff); 
}