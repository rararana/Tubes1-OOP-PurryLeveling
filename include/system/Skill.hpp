#ifndef SKILL_HPP
#define SKILL_HPP

#include <string>
#include <iostream>
#include <vector>
#include "../include/system/Effect.hpp"
using namespace std;

class Skill {
private:
    const string skillName;
    const double manaCost, masteryCost, damage;
    vector<float> effectChance; //[0..1]
    vector<Effect*> effects;
    int effectCount;
    const int MAX_SKILL_CAPACITY = 100;
public:
    //User-defined constructor
    Skill(string skillName, double manaCost, double masteryCost, double damage, vector<float> effectChance, vector<Effect*> effects);

    //Copy constructor
    Skill(const Skill&);

    //Destructor
    ~Skill();

    //Assignment operator
    Skill& operator=(const Skill&);

    void addEffect(Effect* effect, float chance);
    void removeEffect(string effectName);

    string getSkillName() const;
    double getManaCost() const;
    double getMasteryCost() const;
    double getDamage() const;
    int getEffectCount() const;
    vector<float> getEffectChance() const;
    vector<Effect*> getEffects() const;
};

#endif