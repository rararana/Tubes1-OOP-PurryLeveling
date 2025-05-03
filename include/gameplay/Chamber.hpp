#ifndef CHAMBER_HPP
#define CHAMBER_HPP

#include <iostream>
#include <vector>
#include <utility>
#include <cstdlib>
#include "Character.hpp"
#include "RandomGenerator.hpp"
#include "Mob.hpp"
#include "Game.hpp"
#include "Styling.hpp"

#pragma once

class Mob;
class Item;

using namespace std;

class Chamber {
    private:
        bool bossRoom;
        bool cleared;
        vector<Mob*> mobList;
        float scalingFactor;
        int penalty;
        int mobMinLevel;
        int mobMaxLevel;
        int bossLevel;
        int mobNum;
        pair<int, int> chamberReward;

    public:
        Chamber(bool bossRoom, float scalingFactor, int min, int max, int bossLevel, int mobNum);
        int initializeMobs(); 
        void setReward(int exp, int gold); 
        pair<int, int> getReward() const;
        void setPenalty(int p);
        int getPenalty() const;
        void setCleared();
        void setClearedCheat(bool cleared);
        vector<Mob*> getMobs() const;
        vector<Mob*>& getMobsChamber();
        bool getCleared() const;
        bool checkIfCleared();
        ~Chamber();
        Chamber(const Chamber& other);
        Chamber& operator=(const Chamber& other);
};

#endif //CHAMBER_HPP