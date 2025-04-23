#ifndef ACTIVE_DUNGEON_HPP
#define ACTIVE_DUNGEON_HPP

#include <iostream>
#include <vector>
#include <string>
#include "Dungeon.hpp"
#include "Chamber.hpp"

using namespace std;

class ActiveDungeon : Dungeon {
    private:
        vector<Chamber> chambers;
        int totalReward;
    public:
        void start();
        void nextChamber();
        void result();
};

#endif ACTIVE_DUNGEON_HPP