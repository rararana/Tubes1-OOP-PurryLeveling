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
            // print bossmob header here
            cout << "Making a level " << bossLevel << " Boss Mob." << endl;
         }
         cout << endl;
         cout << Styling::BossHeader;
    } else {
        for (int i = 0; i < mobNum; i++){
            // print mob header here
            cout << "Making a level " << randomLevel << " Mob." << endl;
            int charaLevel = Game::getPlayer()->getLevel();
            int randomLevel = RandomGenerator::getIntRandomValue(mobMinLevel, mobMaxLevel);
            int randomMobId = RandomGenerator::getIntRandomValue(0, 3);
            mobList.push_back(new BasicMob(randomMobId, randomLevel, scalingFactor));
            setReward(getReward().first + 10, getReward().second + abs(charaLevel - randomLevel) * 10);
            setPenalty(getPenalty() + abs(charaLevel - randomLevel) * 2);
        }
        cout << endl;
        cout << Styling::MobHeader;
    }
}

Chamber::~Chamber(){
    for (auto& mob : mobList) {
        delete mob;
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

vector<Mob*>& Chamber::getMobsChamber() {
    return mobList;
}

bool Chamber::checkIfCleared() {
    for (auto& mob : mobList) {
        if (mob->getCurrentHealth() > 0) {
            return false; // If any mob is still alive, the chamber isn't cleared
        }
    }
    return true; // All mobs are defeated
}
Chamber::Chamber(const Chamber& other) {
    bossRoom = other.bossRoom;
    cleared = other.cleared;
    scalingFactor = other.scalingFactor;
    penalty = other.penalty;
    mobMinLevel = other.mobMinLevel;
    mobMaxLevel = other.mobMaxLevel;
    bossLevel = other.bossLevel;
    chamberReward = other.chamberReward;
    mobNum = other.mobNum;
    for (auto mob : other.mobList) {
        mobList.push_back(mob->clone());  // pastikan ada metode clone() virtual di Mob
    }
}

Chamber& Chamber::operator=(const Chamber& other) {
    if (this != &other) {
        // hapus yang lama
        for (auto mob : mobList) delete mob;
        mobList.clear();
        // copy field
        bossRoom = other.bossRoom;
        cleared = other.cleared;
        scalingFactor = other.scalingFactor;
        penalty = other.penalty;
        mobMinLevel = other.mobMinLevel;
        mobMaxLevel = other.mobMaxLevel;
        bossLevel = other.bossLevel;
        chamberReward = other.chamberReward;
        mobNum = other.mobNum;
        for (auto mob : other.mobList) {
            mobList.push_back(mob->clone());
        }
    }
    return *this;
}
