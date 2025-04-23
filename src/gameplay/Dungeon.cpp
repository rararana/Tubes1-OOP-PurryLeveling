#include <iostream>
#include <vector>
#include <string>
#include "Dungeon.hpp"

using namespace std;


    // protected:
    //     DungeonRank rank;
    //     int minLevel;
    //     int mobMinLevel;
    //     int mobMaxLevel;
    //     int cost;
    //     int chamberNum;
    //     int mobNum;

Dungeon::Dungeon(string r) : rank(r){
    if (rank == "E") {
        minLevel = 0;
        cost  = 0;
        chamberNum = 1;
        mobMinLevel = 0;
        mobMaxLevel = 10;
        scalingFactor =  1.0;
    }
    else if (rank == "D") {
        minLevel = 10;
        cost = 0;
        chamberNum = 2;
        mobMinLevel = 0;
        mobMaxLevel = 25;
        scalingFactor =  1.5;
    }
    else if (rank == "C") {
        minLevel = 20;
        cost = 150;
        chamberNum = 3;
        mobMinLevel = 10;
        mobMaxLevel = 35;
        scalingFactor =  2.0;
    }
    else if (rank == "B") {
        minLevel     = 25;
        cost         = 300;
        chamberNum   = 4;
        mobMinLevel  = 20;
        mobMaxLevel  = 50;
        scalingFactor =  3.0;
    }
    else if (rank == "A") {
        minLevel     = 35;
        cost         = 500;
        chamberNum   = 5;
        mobMinLevel  = 30;
        mobMaxLevel  = 70;
        scalingFactor =  4.0;
    }
    else if (rank == "S") {
        minLevel     = 50;
        cost         = 1000;
        chamberNum   = 6;
        mobMinLevel  = 50;
        mobMaxLevel  = 100;
        scalingFactor = 5.0;
    }
    else if (rank == "SPECIAL") {
        minLevel     = 0;
        cost         = 0;
        chamberNum   = 100;
        mobMinLevel  = 0;
        mobMaxLevel  = 999;  // or any upper bound you like
    }
    else {
        throw std::invalid_argument("Unknown dungeon rank: " + rank);
    }
}

    int Dungeon::getCost() const{
    return cost;
}
