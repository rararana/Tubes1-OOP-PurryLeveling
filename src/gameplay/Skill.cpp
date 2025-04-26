#include "../../include/system/Skill.hpp"
#include "../../include/system/Effect.hpp"
//#include "Effect.cpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

Skill::Skill() : skillName("default"), manaCost(0), masteryCost(0), damage(0), effectCount(0);

//User-defined constructor
Skill::Skill(string skillName, double manaCost, double masteryCost, double damage/*, vector<float> effectChance, vector<Effect*> effects*/): 
skillName(skillName), manaCost(manaCost), masteryCost(masteryCost), damage(damage){
    // this->effects = effects; 
    // this->effectChance = effectChance;
    // this->effectCount = effects.size();
    effectCount = 0;
}

//Copy constructor
Skill::Skill(const Skill& other): skillName(other.skillName), manaCost(other.manaCost), masteryCost(other.masteryCost), damage(other.damage), effectChance(other.effectChance){
    this->effectChance = other.effectChance;
    this->effects = other.effects;
}

//Destructor
Skill::~Skill(){
    for(int i = 0; i < effectCount; i++){
        if(effects[i]){
            delete effects[i];
            effects[i] = nullptr;
        }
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

void Skill::addEffect(Effect* effect, float chance){
    if (effectCount >= MAX_SKILL_CAPACITY) {
        cout << "Penuh:(" << endl;
    } else {
        effects.push_back(effect); 
        effectChance.push_back(chance);
        effectCount++;
    }
}
void Skill::removeEffect(string effectName){
    if(effectCount == 0) cout << "Kosong:(" << endl; //NTAR KASIH EXCEPTION
    else{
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
        if(idx == -1) cout << "Effect dengan nama " << effectName << " tidak ditemukan" << endl; //JADIIN EXCEPTION
        else{
            for(int i=idx; i<MAX_SKILL_CAPACITY-1; i++) effects[i] = effects[i+1];
            for(int i=idx; i<MAX_SKILL_CAPACITY-1; i++) effectChance[i] = effectChance[i+1];
        }
    }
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
vector<float> Skill::getEffectChance() const{
    return effectChance;
}
vector<Effect*> Skill::getEffects() const{
    return effects;
}