#ifndef SKILL_HPP
#define SKILL_HPP

#include <string>
#include <iostream>
#include <vector>
using namespace std;

#pragma once

#define MAX_EFFECT_CAPACITY 100

class Effect;

class Skill {
private:
    const string skillName;
    const double masteryCost, damage;
    double manaCost;
    vector<float> effectChance; //[0..1]
    vector<Effect*> effects;
    int effectCount;

public:
    Skill();

    //User-defined constructor
    Skill(string skillName, double manaCost, double masteryCost, double damage);

    //Copy constructor
    Skill(const Skill&);

    //Destructor
    ~Skill();

    //Assignment operator
    Skill& operator=(const Skill&);
    bool operator==(const Skill& other) const;

    void addEffect(Effect* effect, float chance);
    void removeSkillEffect(string effectName);

    void setManaCost(double mana);
    string getSkillName() const;
    double getManaCost() const;
    double getMasteryCost() const;
    double getDamage() const;
    int getEffectCount() const;
    const vector<float>& getEffectChance() const;
    const vector<Effect*>& getEffects() const;
    float getEffectChance(int idx) const;
    bool toTarget() const;
};

#endif