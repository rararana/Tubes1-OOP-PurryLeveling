#include <iostream>
#include <vector>
#include <string>
#include "Dungeon.hpp"
#include "Game.hpp"
#include "Mob.hpp"
#include "Character.hpp"
#include "Unit.hpp"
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
int Dungeon::getChamberNum() const{
    return chamberNum;
}
vector<Chamber> Dungeon::getChambers() const {
    return chambers;
}

bool isCleared(){
    for (auto chamber : chambers){
        if (!chamber.isCleared()){
            return false;
        }
    }
    return true;
}

void Dungeon::showStats() {
    cout << " [HP:" << player.getCurrentHealth()
    << "/" << player.getMaxHealth() << endl;
    cout << "  Mana:" << player.getCurrentMana()
    << "/" << player.getMaxMana() << "] ";

    cout << "Enemies: ";
    for (size_t i = 0; i < chambers[chamberIdx].getMobs().size(); ++i) {
    cout << " [" << i << "] " 
            <<  chambers[i].getMobs().getName()
            << " (HP " <<  chambers[i].getMobs()[i].getCurrentHealth()
            << ") ";
    }
}

void handleAction(int action, int chamberIdx){
    if (action == 1){
        Character* player = &Game::getPlayer();
        player->attack();
        cout << "Select target's index: ";
        int idx; 
        cin >> idx;
        if (idx < chambers[chamberIdx].getMobs().size()) {
            int dmg = player.getAttackDamage();
            Mob m = chambers[chamberIdx].getMobs()[idx];
            m.takeDamage(dmg);
            cout << "You hit " <<  m.getName() << " for " << dmg << " dmg. ";
            if (m.getCurrentHealth() <= 0) {
                cout <<  m.getName() << " died. ";
                m.dropLoot();
                chambers[chamberIdx].getMobs().erase(chambers[chamberIdx].getMobs().begin()+idx);
            }
        }
    } else if (action == 2) { // item
        // if (player.getInventory().empty()) {
        //     cout << "No items! ";
        // } else {
        //     string it = player.getInventory().back();
        //     player.useItem(it);
        //     cout << "Used item: " << it << " ";
        // }
    }
    else if (action == 3) { // skills
        // if (player.getSkills().empty()) {
        //     cout << "No skills! ";
        // } else {
        //     string sk = player.getSkills().front();
        //     cout << "Using skill " << sk << " ";
        // }
    }
    else if (action == 4) { //fled
        chambers[chamberIdx].setPenalty() = 100;   
    }
}
