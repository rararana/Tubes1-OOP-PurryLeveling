

#include <iostream>
#include <vector>
#include <string>
#include "ActiveDungeon.hpp"
#include "Dungeon.hpp"
#include "Chamber.hpp"

using namespace std;
    // private:
    //     vector<Chamber> chambers;
    //     int totalReward;
ActiveDungeon::ActiveDungeon(string rank) : Dungeon(rank) {
    totalReward = 0;
    for (int i = 0; i < chamberNum-1; i++){
        Chamber c(false, scalingFactor, mobMinLevel, mobMaxLevel);
        chambers[i] = c;
    }
    Chamber c(true, scalingFactor, mobMinLevel, mobMaxLevel);
    chambers[chamberNum-1] = c;
}

void ActiveDungeon::start(){
    cout << "--- Starting Dungeon  " << rank << " ---" << endl;
    for (int i = 0; i < chambers.size(); i++){
        int result = chambers[i].startBattle();
        if (result == 0){
            totalReward += chambers[i].getReward().gold;
            cout << "Cleared! Total Reward so far: " << totalReward << endl;
        } else if (result == 1){
            cout << "You Lost!" << endl;
            int penalty = chambers[i].getPenalty();
            totalReward = -penalty;
        } else {
            cout << "You fled from the dungeon! Cowaaaarddd" << endl;
            int penalty = chambers[i].getPenalty();
            totalReward = -penalty;
        }
    }
    result();
}
void ActiveDungeon::result(){
    cout << "===  You Got Out of Dungeon " << rank << " ===" << endl;
    cout << "Total Reward Earned: " << totalReward << endl;
}
