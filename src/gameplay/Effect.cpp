#include "Effect.hpp"
#include "Unit.hpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

Effect::Effect(string effectName, string description, int duration, bool isSelf): effectName(effectName), description(description), duration(duration), isSelf(isSelf){
    this->remainingDuration = duration;
}

//Destructor
Effect::~Effect(){}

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
bool Effect::getTarget() const{
    return isSelf;
}
int Effect::getRarity() const{
    return rarity;
}

void Effect::setRemainingDuration(int remainingDuration){
    this->remainingDuration = remainingDuration;
}