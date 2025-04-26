
#include <iostream>
#include <vector>
#include <random>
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
    // int mobNum

Chamber::Chamber(bool bossRoom, float scalingFactor, int min, int max, int bossLevel, int mobNum){
    this->bossRoom = bossRoom;
    this->scalingFactor = scalingFactor;
    this->penalty = 0;
    this->mobMinLevel = min;
    this->mobMaxLevel = max;
    this->bossLevel = bossLevel;
    this->chamberReward.first = 0;
    this->chamberReward.second = 0;
    this->mobNum = mobNum;
    // if(bossRoom){
    //      for (int i = 0; i < mobNum//2; i++){
        //     BossMob m; ada levelnya, buat sesuai level mob aja either min or max blm tau
        //     mobList.push_back(m);
        //     cout << "membuat Bossmob level" << bossLevel << endl;
    //      }
    // } else {
    //     random_device rd;
        // mt19937 gen(rd());
        // uniform_int_distribution<> distrib(mobMinLevel, mobMaxLevel);
        // for (int i = 0; i < mobNum; i++){
        //     int randomLevel = distrib(gen);
        //     // ctor mob level sekian, masukin ke mobList
        //     cout << "membuat Mob level" << randomLevel << endl;
        //     // addReward() sesuai stat mob
        //     // add penalty sesuai stat mob
        // }
    // }
}

int Chamber::initializeMobs(){
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib(mobMinLevel, mobMaxLevel);
    for (int i = 0; i < mobNum; i++){
        int randomLevel = distrib(gen);
        // ctor mob level sekian, masukin ke mobList
        cout << "membuat Mob level" << randomLevel << endl;
        // addReward() sesuai stat mob
        // add penalty sesuai stat mob
    }
}

void Chamber::addReward(int e, int g){
    chamberReward.first += e;
    chamberReward.second += g;
}

pair<int,int> Chamber::getReward() const{
    return chamberReward;
}

void Chamber::addPenalty(int p){
    penalty += p;
}

int Chamber::getPenalty() const {
    return penalty;
}

bool Chamber::isCleared() const {
    if (mobList.empty()) return true;
    else return false
}

vector<Mob> getMobs() const{
    return mobList;
}

