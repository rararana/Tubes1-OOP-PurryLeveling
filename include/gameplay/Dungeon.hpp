#ifndef DUNGEON_HPP
#define DUNGEON_HPP

#include <iostream>
#include <vector>
#include <string>

using namespace std;


class Dungeon {
    protected:
        string rank;
        int minLevel;
        int mobMinLevel;
        int mobMaxLevel;
        int cost;
        int chamberNum;
        // int mobNum;
        float scalingFactor;
    public:
        Dungeon(string rank);
        int getCost() const; // return bdskn rank
};

#endif DUNGEON_HPP