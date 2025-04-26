#include "../../include/system/Effect.hpp"
#include "../../include/Unit.hpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

Effect::Effect(string effectName, string description, int duration): effectName(effectName), description(description), duration(duration){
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