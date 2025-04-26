#ifndef CHAMBER_HPP
#define CHAMBER_HPP

#include <iostream>
#include <vector>
#include <utility>
#include "./core/Character.hpp"

class Mob;
class Item;

using namespace std;

class Chamber {
    private:
        bool bossRoom;
        bool cleared;
        vector<Mob> mobList;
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
        void addReward(int exp, int gold); 
        pair<int, int> getReward() const;
        void addPenalty(int p);
        int getPenalty() const;
        bool Chamber::isCleared() const;
        vector<Mob> getMobs() const;

};

#endif CHAMBER_HPP