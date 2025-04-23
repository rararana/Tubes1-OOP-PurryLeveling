
#include <iostream>
#include <vector>
#include "Chamber.hpp"
#include "Character.hpp"
#include "Mob.hpp"

using namespace std;

    // private:
    //     bool bossRoom;
    //     bool cleared;
    //     vector<Mob> mobList;
    //     double scalingFactor;
    //     int penalty;
    //     int mobMinLevel;
    //     int mobMaxLevel;

Chamber::Chamber(bool bossRoom, double scalingFactor, int min, int max){
    this->bossRoom = bossRoom;
    this->cleared = false;
    this-> scalingFactor = scalingFactor;
    this->penalty = 0;
    this->mobMinLevel = min;
    this->mobMaxLevel = max;
    // if(bossRoom){
    //     BossMob m;
    //     mobList.push_back(m);
    // } else {
    //     for (int i = 0; i < 5; i++){
    //         //random pilih mob
    //         mobList.push_back();
    //     }
    // }
}

int Chamber::startBattle(Character& player){

}
void Chamber::setReward(){

}
Reward Chamber::getReward() const{}
int Chamber::getPenalty() const {
    return penalty;
}

