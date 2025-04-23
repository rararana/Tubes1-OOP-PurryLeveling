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
        int minLevelMob;
        int maxLevelMob;
    public:
        Chamber(bool bossRoom, string rank, double scalingFactor, int min, int max);
        void generateMob();
        void generateBossMob();
        int startBattle(); //0 klo menang, 1 kalau  kalah, 2 kalau kabur
        void setReward(); 
        Reward getReward() const;
        void setPenalty();

};

#endif CHAMBER_HPP