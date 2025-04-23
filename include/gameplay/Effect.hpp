#ifndef EFFECT_HPP
#define EFFECT_HPP

#include <string>
#include <iostream>
#include "../include/Unit.hpp"
using namespace std;

class Effect {
private:
    const string effectName, description;
    const int duration;
    int remainingDuration;
    const float currHealthDiff, maxHealthDiff, healthRegDiff, currManaDiff, //Perubahan atribut, bukan nilai baru, tapi nilai perubahannya (bisa pos/neg)
    maxManaDiff, manaRegDiff, attDmgDiff; //Perubahan atribut, bukan nilai baru, tapi nilai perubahannya (bisa pos/neg)
    int statsDiff[3];
    float prevCurrHealth, prevMaxHealth, prevHealthReg, prevCurrMana, prevMaxMana, prevManaReg, prevAttDmg;
    int prevStats[3];
public:
    //User-defined constructor
    Effect(string effectName, string description, int duration, float currHealthDiff, float maxHealthDiff, 
        float healthRegDiff, float currManaDiff, float maxManaDiff, float manaRegDiff, float attDmgDiff, int statsDiff[3]); //set remainingDuration = duration

    //Copy constructor
    Effect(const Effect&);

    //Destructor
    ~Effect();
    
    //Assignment operator
    Effect& operator=(const Effect&);
    
    void setRemainingDuration(int remainingDuration);

    string getEffectName() const;
    string getDescription() const;
    int getDuration() const;
    int getRemainingDuration() const;

    //Ngasih effect di suatu unit
    void apply(Unit *unit);
    //Menghilangkan effect di suatu unit
    void remove(Unit *unit);
};

#endif
