#include "../include/system/Effect.hpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

Effect::Effect(string effectName, string description, int duration, float currHealthDiff, float maxHealthDiff, float healthRegDiff, float currManaDiff, float maxManaDiff, float manaRegDiff, float attDmgDiff, int statsDiff[3]): effectName(effectName), 
description(description), duration(duration), currHealthDiff(currHealthDiff), maxHealthDiff(maxHealthDiff), healthRegDiff(healthRegDiff), currManaDiff(currManaDiff), maxManaDiff(maxManaDiff), manaRegDiff(manaRegDiff), attDmgDiff(attDmgDiff){
    this->remainingDuration = duration;
    this->statsDiff[0] = statsDiff[0];
    this->statsDiff[1] = statsDiff[1];
    this->statsDiff[2] = statsDiff[2];
}

//Copy constructor
Effect::Effect(const Effect& other): effectName(other.effectName), description(other.description), duration(other.duration), currHealthDiff(other.currHealthDiff), maxHealthDiff(other.maxHealthDiff), healthRegDiff(other.healthRegDiff), 
currManaDiff(other.currManaDiff), maxManaDiff(other.maxManaDiff), manaRegDiff(other.manaRegDiff), attDmgDiff(other.attDmgDiff){
    this->remainingDuration = other.remainingDuration;
}

//Destructor
Effect::~Effect(){}

//Assignment operator
Effect& Effect::operator=(const Effect& other){
    if(this != &other){
        this->remainingDuration = other.remainingDuration;
    }
    return *this;
}

void Effect::setRemainingDuration(int remainingDuration){
    this->remainingDuration = remainingDuration;
}

string Effect::getEffectName() const{
    return effectName;
}
string Effect::getDescription() const{
    return description;
}
int Effect::getDuration() const{
    return duration;
}
int Effect::getRemainingDuration() const{
    return remainingDuration;
}

void Effect::apply(Unit *unit){
    //Simpan state Unit sebelum apply effect
    prevCurrHealth = unit->getCurrentHealth();
    prevMaxHealth = unit->getMaxHealth();
    prevHealthReg = unit->getHealthRegen();
    prevCurrMana = unit->getCurrentMana();
    prevMaxMana = unit->getMaxMana();
    prevManaReg = unit->getManaRegen();
    prevAttDmg = unit->getAttackDamage();
    prevStats[0] = unit->getStrength();
    prevStats[1] = unit->getIntelligence();
    prevStats[2] = unit->getAgility();

    unit->setCurrentHealth(prevCurrHealth+currHealthDiff);
    unit->setMaxHealth(prevMaxHealth+maxHealthDiff);
    unit->setHealthRegen(prevHealthReg+healthRegDiff);
    unit->setCurrentMana(prevCurrMana+currManaDiff);
    unit->setMaxMana(prevMaxMana+maxManaDiff);
    unit->setManaRegen(prevManaReg+manaRegDiff);
    unit->setAttackDamage(prevAttDmg+attDmgDiff);
    unit->setStrength(prevStats[0]+statsDiff[0]);
    unit->setIntelligence(prevStats[1]+statsDiff[1]);
    unit->setAgility(prevStats[2]+statsDiff[2]);
}

void Effect::remove(Unit *unit){
    //Kemablikan ke state sebelumnya
    unit->setCurrentHealth(prevCurrHealth);
    unit->setMaxHealth(prevMaxHealth);
    unit->setHealthRegen(prevHealthReg);
    unit->setCurrentMana(prevCurrMana);
    unit->setMaxMana(prevMaxMana);
    unit->setManaRegen(prevManaReg);
    unit->setAttackDamage(prevAttDmg);
    unit->setStrength(prevStats[0]);
    unit->setIntelligence(prevStats[1]);
    unit->setAgility(prevStats[2]);
}
