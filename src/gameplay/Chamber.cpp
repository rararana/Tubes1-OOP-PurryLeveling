#include "Chamber.hpp"
#include <vector>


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
    int randomLevel = RandomGenerator::getIntRandomValue(mobMinLevel, mobMaxLevel);
    int randomMobId = RandomGenerator::getIntRandomValue(0,3);
    if(bossRoom){
         for (int i = 0; i < (int) mobNum/2; i++){
            mobList.push_back(new BossMob(randomMobId, randomLevel, scalingFactor));
            cout << "membuat Bossmob level" << bossLevel << endl;
         }
    } else {
        for (int i = 0; i < mobNum; i++){
            mobList.push_back(new BasicMob(randomMobId, randomLevel, scalingFactor));
            cout << "Membuat Mob level " << randomLevel << endl;
            int charaLevel = Game::getPlayer()->getLevel();
            setReward(getReward().first + 10, getReward().second + abs(charaLevel - randomLevel) * 10);
            setPenalty(getPenalty() + abs(charaLevel - randomLevel) * 2);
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

void Chamber::setClearedCheat(bool cleared){
    this->cleared = cleared;
}

bool Chamber::getCleared() const{
    return cleared;
}

vector<Mob*> Chamber::getMobs() const{
    return mobList;
}