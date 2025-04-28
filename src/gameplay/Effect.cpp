#include "Effect.hpp"
#include "Unit.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

Effect::Effect(string effectName, string description, int duration)
    : effectName(effectName), description(description), duration(duration){
    this->remainingDuration = duration;
}

Effect::Effect(const Effect& e, int _duration) : Effect(e.effectName, description, _duration) {
    remainingDuration = _duration;
}

Effect::~Effect(){}

void Effect::setRemainingDuration(int remainingDuration){
    this->remainingDuration = remainingDuration;
}

void Effect::setDuration(int dur) {
    duration = dur;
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