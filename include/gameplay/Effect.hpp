#ifndef EFFECT_HPP
#define EFFECT_HPP

#include <string>
#include <iostream>
#define MAX_BATTLE_TURN 1000

using namespace std;

#pragma once

class Unit;
class Character;
class Mob;

class Effect {
protected:
    const string effectName, description;
    int duration;
    int remainingDuration;
    float rarity = 1.0f;
    bool isSelf;
    bool doubleTarget;
    Unit* target = nullptr;
public:
    //User-defined constructor
    Effect(string effectName, string description, int duration, bool isSelf, bool doubleTarget= false); //set remainingDuration = duration

    //Destructor
    virtual ~Effect();
    
    //Assignment operator
    Effect& operator=(const Effect&);
    
    void setDuration(int duration);
    void setRemainingDuration(int remainingDuration);
    void setRarity(float rarity);

    string getEffectName() const;
    string getDescription() const;
    int getDuration() const;
    int getRemainingDuration() const;
    bool getTarget() const; //cek tujuan effect ke self atau enemy, kalo self nilainya true, false kalo ke lawan
    bool getDoubleTarget() const;
    Unit* getTargetPtr() const;
    float getRarity() const;

    //Ngasih effect di suatu unit
    //Saat menggunakan dua param, unit adalah self dan other adalah enemy
    virtual void apply(Unit *unit, Unit *other = nullptr) = 0;
    //Menghilangkan effect di suatu unit
    virtual void remove(Unit *unit, Unit *other = nullptr) = 0;
};

#endif