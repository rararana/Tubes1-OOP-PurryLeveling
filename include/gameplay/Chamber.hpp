#ifndef CHAMBER_HPP
#define CHAMBER_HPP

#include <iostream>
#include <vector>
#include "./core/Character.hpp"

class Mob;
class Item;

struct Reward {
    int exp;
    int gold;
    //Item bonusItem;

    //ctor
};

using namespace std;

class Chamber {
    private:
        bool bossRoom;
        bool cleared;
        vector<Mob> mobList;
        double scalingFactor;
        int penalty;
        int mobMinLevel;
        int mobMaxLevel;
        int mobNum;
        Reward chamberReward;

    public:
        Chamber(bool bossRoom, double scalingFactor, int min, int max);
        int startBattle(); //0 klo menang, 1 kalau  kalah, 2 kalau kabur
        void setReward(int exp, int gold); 
        Reward getReward() const;
        void setPenalty();
        int getPenalty() const;

};

#endif CHAMBER_HPP