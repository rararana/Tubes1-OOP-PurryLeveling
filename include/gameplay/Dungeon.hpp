#ifndef DUNGEON_HPP
#define DUNGEON_HPP

#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <chrono>
#include <thread>
#include "Chamber.hpp"
#include "RandomGenerator.hpp"
#include "Quest.hpp"
#include "Styling.hpp"
#include "DungeonException.hpp"
#include "UnitException.hpp"
#include "CheatCode.hpp"

using namespace std;

class Dungeon {
    protected:
        string rank;
        int minLevel;
        int mobMinLevel;
        int mobMaxLevel;
        int cost;
        int chamberNum;
        int bossLevel;
        float scalingFactor;
        vector<Chamber> chambers;
        pair<int,int> totalReward;
        int totalPenalty;
        float scale;
        bool fled;
        bool isDoubleDungeon;
        vector<shared_ptr<Item>> loots;
    public:
        Dungeon(string rank);
        string getRank() const;
        static int getCost(string rank);
        int getChamberNum() const;
        vector<Chamber>& getChambers();
        void showStats(int chamberIdx); 
        bool isFinished();
        void handleAction(int action, int chamberIdx, bool *actionDone);
        void mobsTurn(int chamberIdx);
        void setFled(bool f);
        bool getFled();
        pair<int,int> getTotalReward();
        void setTotalPenalty(int p);
        int getTotalPenalty();
        void finishDungeon();
        void coinGacha();
};

#endif //DUNGEON_HPP