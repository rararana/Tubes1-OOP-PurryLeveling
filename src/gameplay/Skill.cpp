#include "Skill.hpp"
#include "Effect.hpp"
#include "SkillException.hpp"

#include <iostream>
#include <string>
#include <vector>
using namespace std;

Skill::Skill() : skillName("noname"), masteryCost(0), damage(0), manaCost(0), effectCount(0) {
    this->effects = {};
    this->effectChance = {};
};

//User-defined constructor
Skill::Skill(string skillName, double manaCost, double masteryCost, double damage)
    : skillName(skillName), masteryCost(masteryCost), damage(damage), manaCost(manaCost){
    effectCount = 0;
}

//Copy constructor
Skill::Skill(const Skill& other): skillName(other.skillName), masteryCost(other.masteryCost),
damage(other.damage), manaCost(other.manaCost), effectChance(other.effectChance){
    this->effectChance = other.effectChance;
    this->effects = other.effects;
}

//Destructor
Skill::~Skill(){
    for (Effect* effect : effects) {
        delete effect;  // Delete each Effect object in the vector
    }
}

//Assignment operator
Skill& Skill::operator=(const Skill& other){
    if(this != &other){
        this->effectChance = other.effectChance;
        this->effects = other.effects;
    }
    return *this;
}

bool Skill::operator==(const Skill& other) const {
    // Implementasikan logika perbandingan untuk skill
    return this->skillName == other.skillName;  // Asumsikan `id` adalah properti unik dari skill
}

void Skill::addEffect(Effect* effect, float chance){
    if (effectCount >= MAX_EFFECT_CAPACITY) {
        throw EffectCapacityFull();
    } else {
        effects.push_back(effect); 
        effectChance.push_back(chance);
        effectCount++;
    }
}

void Skill::removeSkillEffect(string effectName){
    if (effectCount == 0) {
        throw NoEffectInSkill();
    } else {
        int idx = -1;
        for(int i=0; i<effectCount; i++){
            if(effects[i]->getEffectName() == effectName){
                idx = i;
                effectChance[i] = 0;
                delete effects[i];
                effects[i] = nullptr;
                break;
            }
        }

        if(idx == -1) {
            throw NoEffectFound();
        }
        else{
            for(int i=idx; i<MAX_EFFECT_CAPACITY-1; i++) effects[i] = effects[i+1];
            for(int i=idx; i<MAX_EFFECT_CAPACITY-1; i++) effectChance[i] = effectChance[i+1];
        }
    }
}

void Skill::setManaCost(double mana) {
    manaCost = mana;
}

string Skill::getSkillName() const{
    return skillName;
}
double Skill::getManaCost() const{
    return manaCost;
}
double Skill::getMasteryCost() const{
    return masteryCost;
}
double Skill::getDamage() const{
    return damage;
}
int Skill::getEffectCount() const{
    return effectCount;
}
const vector<float>& Skill::getEffectChance() const{
    return effectChance;
}
const vector<Effect*>& Skill::getEffects() const{
    return effects;
}
float Skill::getEffectChance(int idx) const {
    return effectChance[idx];
}

bool Skill::toTarget() const{
    for(auto effect : effects){
        if (!effect->getTarget() || (effect->getTarget() && effect->getDoubleTarget())){
            return true;
        }
    }
    return false;
}