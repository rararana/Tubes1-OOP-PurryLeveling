#ifndef EFFECT_HPP
#define EFFECT_HPP

#include <string>
#include <iostream>
#define MAX_BATTLE_TURN 1000
using namespace std;

class Unit;

class Effect {
private:
    const string effectName, description;
    int duration;
    int remainingDuration;

public:
    Effect(string effectName, string description, int duration);
    Effect(const Effect& e, int duration);

    virtual ~Effect();
    
    Effect& operator=(const Effect&);
    
    void setRemainingDuration(int remainingDuration);
    void setDuration(int dur);
    
    string getEffectName() const;
    string getDescription() const;
    int getDuration() const;
    int getRemainingDuration() const;

    //Ngasih effect di suatu unit
    //Saat hanya menggunakan satu param, definisi unit sesuai dengan kamus effect
    //Saat menggunakan dua param, unit adalah self dan other adalah enemy
    virtual void apply(Unit& unit, Unit *other = nullptr) = 0;
    //Menghilangkan effect di suatu unit
    virtual void remove(Unit& unit, Unit *other = nullptr) = 0;
};

#endif