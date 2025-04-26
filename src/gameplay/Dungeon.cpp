#include <iostream>
#include <vector>
#include <string>
#include "Dungeon.hpp"
#include <random>

using namespace std;

    // protected:
    //     DungeonRank rank;
    //     int minLevel;
    //     int cost;
    //     int chamberNum;
    //     vector<Chamber> chambers;
    //     int totalReward;

Dungeon::Dungeon(string r) : rank(r){
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib(1, 5);
    if (distrib(gen) == 1){
        scale = 2.0;
        cout << "Double Dungeon!" << endl;
    } else {
        scale = 1.0;
    }

    if (rank == "E") {
        minLevel = 0;
        cost  = 0;
        chamberNum = 1;
        Chamber c(false, 1.0*scale, 0, 10, 0, 1);
        chambers.push_back(c); 
    }
    else if (rank == "D") {
        minLevel = 10;
        cost = 0;
        chamberNum = 2;
        for (int i = 0; i < chamberNum; i++){
            Chamber c(false, 1.5*scale, 0, 25, 0, i+1);
            chambers.push_back(c); 
        }
    }
    else if (rank == "C") {
        minLevel = 20;
        cost = 150;
        chamberNum = 3;
        for (int i = 0; i < chamberNum-1; i++){
            Chamber c(false, 2.0*scale, 10, 35, 1, i+1);
            chambers.push_back(c); 
        }
        Chamber c(true, 2.0*scale, 10, 35, 1, 1);
        chambers.push_back(c);
    }
    else if (rank == "B") {
        minLevel     = 25;
        cost         = 300;
        chamberNum   = 4;
        for (int i = 0; i < chamberNum-1; i++){
            Chamber c(false, 3.0*scale, 20, 50, 2, i+1);
            chambers.push_back(c); 
        }
        Chamber c(true, 3.0*scale, 20, 50, 2, 2);
        chambers.push_back(c);
    }
    else if (rank == "A") {
        minLevel     = 35;
        cost         = 500;
        chamberNum   = 5;
        for (int i = 0; i < chamberNum-1; i++){
            Chamber c(false, 4.0*scale, 30, 70, 3, i+1);
            chambers.push_back(c); 
        }
        Chamber c(true, 4.0*scale, 30, 70, 3, 3);
        chambers.push_back(c);
    }
    else if (rank == "S") {
        minLevel     = 50;
        cost         = 1000;
        chamberNum   = 6;
        mobMinLevel  = 50;
        mobMaxLevel  = 100;
        scalingFactor = 5.0;
        for (int i = 0; i < chamberNum-1; i++){
            Chamber c(false, 5.0*scale, 50, 100, 4, i+1);
            chambers.push_back(c); 
        }
        Chamber c(true, 5.0*scale, 50, 100, 3, 4);
        chambers.push_back(c);
    }
    else if (rank == "SPECIAL") {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> distrib(0, 100);
        uniform_int_distribution<> distrib1(1, 5);
        minLevel     = 0;
        cost         = 0;
        chamberNum   = 100;
        int mobNum  = distrib(gen);  
        for (int i = 0; i < chamberNum-1; i++){
            Chamber c(false, 5.0*scale, 0, i, distrib1(gen), mobNum);
            chambers.push_back(c); 
        }
        Chamber c(true, 5.0*scale, 0, 10, distrib1(gen), mobNum);
        chambers.push_back(c);
    }
}

int Dungeon::getCost() const{
    return cost;
}
