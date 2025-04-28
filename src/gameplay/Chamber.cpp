#include "Chamber.hpp"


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
    this->cleared = false;
    this->scalingFactor = scalingFactor;
    this->penalty = 0;
    this->mobMinLevel = min;
    this->mobMaxLevel = max;
    this->bossLevel = bossLevel;
    this->chamberReward.first = 0;
    this->chamberReward.second = 0;
    this->mobNum = mobNum;
    if(bossRoom){
         for (int i = 0; i < (int) mobNum/2; i++){
            // BossMob m("Slime", 1, 1.0); 
            // mobList.push_back(m);
            cout << "membuat Bossmob level" << bossLevel << endl;
         }
    } else {
        for (int i = 0; i < mobNum; i++){
            int randomLevel = RandomGenerator::getRandomValue(mobMinLevel, mobMaxLevel);
            int randomMobId = RandomGenerator::getRandomValue(0,3);
            BasicMob bm(randomMobId, randomLevel, scalingFactor);
            mobList.push_back(bm);
            cout << "Membuat Mob level" << randomLevel << endl;
            int charaLevel = Game::getPlayer()->getLevel();
            //setReward(getReward() + abs(charaLevel - randomLevel) * 10);
            // add penalty sesuai stat mob
        }
    }
}

void Chamber::setReward(int e, int g){
    chamberReward.first = e;
    chamberReward.second = g;
}

pair<int,int> Chamber::getReward() const{
    return chamberReward;
}

void Chamber::setPenalty(int p){
    penalty += p;
}

int Chamber::getPenalty() const {
    return penalty;
}

void Chamber::setCleared() {
    if (mobList.empty()) {
        cleared = true;
    }
    else {
        cleared = false;
    }
}

bool Chamber::getCleared() const{
    return cleared;
}

vector<Mob> getMobs() const{
    return mobList;
}

