#include "Effect.hpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

Effect::Effect(string effectName, string description, int duration, bool isSelf, bool doubleTarget)
    : effectName(effectName), description(description), duration(duration), isSelf(isSelf), doubleTarget(doubleTarget){
    this->remainingDuration = duration;
}

//Destructor
Effect::~Effect(){
    //delete target;
}

void Effect::setDuration(int duration){
    this->duration = duration;
}
void Effect::setRemainingDuration(int remainingDuration){
    this->remainingDuration = remainingDuration;
}
void Effect::setRarity(float rarity){
    this->rarity = rarity;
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
bool Effect::getTarget() const{
    return isSelf;
}
bool Effect::getDoubleTarget() const{
    return doubleTarget;
}
Unit* Effect::getTargetPtr() const{
    return target;
}
float Effect::getRarity() const{
    return rarity;
}