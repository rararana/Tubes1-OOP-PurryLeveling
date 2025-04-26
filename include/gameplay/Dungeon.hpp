#ifndef DUNGEON_HPP
#define DUNGEON_HPP

#include <iostream>
#include <vector>
#include <string>
#include "Chamber.hpp"

using namespace std;


class Dungeon {
    private:
        string rank;
        int minLevel;
        int mobMinLevel;
        int mobMaxLevel;
        int cost;
        int chamberNum;
        int bossLevel;
        float scalingFactor;
        vector<Chamber> chambers;
        int totalReward;
        float scale;
    public:
        Dungeon(string rank);
        int getCost() const; // return bdskn rank
        int getChamberNum() const;
        vector<Chamber> getChambers() const;
        void showStats(); 
        bool isFinished();
        void handleAction(int action, int chamberIdx)

};

#endif DUNGEON_HPP