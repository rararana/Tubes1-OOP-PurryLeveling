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
    int rarity = 1;
    bool isSelf;
public:
    //User-defined constructor
    Effect(string effectName, string description, int duration, bool isSelf); //set remainingDuration = duration

    //Destructor
    virtual ~Effect();
    
    //Assignment operator
    Effect& operator=(const Effect&);
    
    void setRemainingDuration(int remainingDuration);

    string getEffectName() const;
    string getDescription() const;
    int getDuration() const;
    int getRemainingDuration() const;
    bool getTarget() const; //cek tujuan effect ke self atau enemy, kalo self nilainya true, false kalo ke lawan
    int getRarity() const;

    void setRemainingDuration(int remainingDuration);

    //Ngasih effect di suatu unit
    //Saat menggunakan dua param, unit adalah self dan other adalah enemy
    virtual void apply(Unit *unit, Unit *other = nullptr) = 0;
    //Menghilangkan effect di suatu unit
    virtual void remove(Unit *unit, Unit *other = nullptr) = 0;
};

#endif