#include <iostream>
#include <vector>
#include <string>
#include "Dungeon.hpp"
#include "Inventory.hpp"
#include "Game.hpp"
#include "Mob.hpp"
#include "Character.hpp"
#include "Unit.hpp"
#include "Item.hpp"
#include <random>

    // string rank;
    // int minLevel;
    // int mobMinLevel;
    // int mobMaxLevel;
    // int cost;
    // int chamberNum;
    // int bossLevel;
    // float scalingFactor;
    // vector<Chamber> chambers;
    // pair<int,int> totalReward;
    // float scale;
    // bool fled;
    // bool isDoubleDungeon

Dungeon::Dungeon(string r) : rank(r){
    totalReward.first = 0;
    totalReward.second = 0;
    totalPenalty = 0;

    float doubleDungeonChance = RandomGenerator::getFloatRandomValue(0.0, 1.0);

    if (doubleDungeonChance < 0.5){ // biar gampang dulu 
        isDoubleDungeon = true;
        scale = 2.0;
        std::cout << "Double Dungeon!" << endl;
    } else {
        scale = 1.0;
    }

    if (rank == "E") {
        minLevel = 0;
        cost  = 0;
        chamberNum = 1;
        Chamber c(false, 1.0*scale, 0, 10, 0, 1);
        chambers.push_back(c); 
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
        totalPenalty += c.getPenalty();
    }
    else if (rank == "D") {
        minLevel = 10;
        cost = 0;
        chamberNum = 2;
        for (int i = 0; i < chamberNum; i++){
            Chamber c(false, 1.5*scale, 0, 25, 0, i+1);
            chambers.push_back(c);
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second; 
            totalPenalty += c.getPenalty();
        }
    }
    else if (rank == "C") {
        minLevel = 20;
        cost = 150;
        chamberNum = 3;
        for (int i = 0; i < chamberNum-1; i++){
            Chamber c(false, 2.0*scale, 10, 35, 1, i+1);
            chambers.push_back(c);
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second;
            totalPenalty += c.getPenalty();
        }
        Chamber c(true, 2.0*scale, 10, 35, 1, 1);
        chambers.push_back(c);
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
        totalPenalty += c.getPenalty();
    }
    else if (rank == "B") {
        minLevel     = 25;
        cost         = 300;
        chamberNum   = 4;
        for (int i = 0; i < chamberNum-1; i++){
            Chamber c(false, 3.0*scale, 20, 50, 2, i+1);
            chambers.push_back(c); 
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second;
            totalPenalty += c.getPenalty();
        }
        Chamber c(true, 3.0*scale, 20, 50, 2, 2);
        chambers.push_back(c);
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
        totalPenalty += c.getPenalty();
    }
    else if (rank == "A") {
        minLevel     = 35;
        cost         = 500;
        chamberNum   = 5;
        for (int i = 0; i < chamberNum-1; i++){
            Chamber c(false, 4.0*scale, 30, 70, 3, i+1);
            chambers.push_back(c); 
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second;
            totalPenalty += c.getPenalty();
        }
        Chamber c(true, 4.0*scale, 30, 70, 3, 3);
        chambers.push_back(c);
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
        totalPenalty += c.getPenalty();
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
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second;
            totalPenalty += c.getPenalty();
        }
        Chamber c(true, 5.0*scale, 50, 100, 3, 4);
        chambers.push_back(c);
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
        totalPenalty += c.getPenalty();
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
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second;
            totalPenalty += c.getPenalty();
        }
        Chamber c(true, 5.0*scale, 0, 10, distrib1(gen), mobNum);
        chambers.push_back(c);
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
        totalPenalty += c.getPenalty();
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

void Dungeon::setFled(bool f) {
    fled = f;
}

bool Dungeon::getFled(){
    return fled;
}

pair<int,int> Dungeon::getTotalReward(){
    return totalReward;
}

void Dungeon::setTotalPenalty(int p){
    totalPenalty = p;
}

int Dungeon::getTotalPenalty(){
    return totalPenalty;
}

bool Dungeon::isFinished(){
    for (auto chamber : chambers){
        if (!chamber.getCleared()){
            return false;
        }
    }
    return true;
}

std::string Dungeon::getRank() const {
    return rank;
}

void Dungeon::showStats(int chamberIdx) {
    shared_ptr<Character> player = Game::getPlayer();
    std::cout << " [HP:" << player->getCurrentHealth()
    << "/" << player->getMaxHealth() << endl;
    std::cout << "  Mana:" << player->getCurrentMana()
    << "/" << player->getMaxMana() << "] ";

    std::cout << "Enemies: ";
    for (size_t i = 0; i < chambers[chamberIdx].getMobs().size(); ++i) {
        std::cout << " [" << i << "] " 
                  << chambers[chamberIdx].getMobs()[i]->getName()
                  << " (HP " << chambers[chamberIdx].getMobs()[i]->getCurrentHealth()
                  << ") ";
    }    
}


void Dungeon::handleAction(int action, int chamberIdx){
    shared_ptr<Character> player = Game::getPlayer();
    if (action == 1){
        std::cout << "Select target's index: ";
        size_t idx; 
        std::cin >> idx;
        if (idx < chambers[chamberIdx].getMobs().size()) {
            Mob* m = chambers[chamberIdx].getMobs()[idx];
            player->attack(*m);
            std::cout << "You hit " <<  m->getName() << " for " << player->getAttackDamage() << " dmg. ";
            if (m->getCurrentHealth() <= 0) {
                std::cout <<  m->getName() << " died. ";
                shared_ptr<Item> loot = m->dropLoot();
                QuestManager::notifyEvent('I', loot->getName());
                player->getInventory().addItem(loot, 1);
                QuestManager::notifyEvent('M', m->getName());
                chambers[chamberIdx].getMobs().erase(chambers[chamberIdx].getMobs().begin()+idx);
            }
        }
    } else if (action == 2) { // item
        if (player->getInventory().getBackpack().empty()) {
            std::cout << "No items! ";
        } else {
            player->getInventory().showPotion();
            string potionChoice;
            cout << "What potion do you want to choose?" << endl;
            cin >> potionChoice;
            std::shared_ptr<Item> item = player->getInventory().findItem<std::shared_ptr<Item>>(potionChoice);
            Item* t = item.get();
            if (item->toTarget()){
                std::cout << "Select target's index: ";
                int idx; 
                std::cin >> idx;
                player->useItem(t, *chambers[chamberIdx].getMobs()[idx]);
            } else {
                player->useItem(t, *chambers[chamberIdx].getMobs()[0]);
            }
            std::cout << "Used item: " << potionChoice << " ";
        }
    }
    else if (action == 3) { // skills
        if (player->getSkills().empty()) {
            std::cout << "No skills! ";
        } else {
            std::vector<Skill> skills = player->getSkills();
            string sk;
            int skillChoice; 
            int counter = 0;
            std::cout << "Select skill: " << endl;
            for (auto& skill : player->getSkills()) {
                std::cout << counter+1 << ". ";
                sk = skill.getSkillName();
            }
            std::cin >> skillChoice;
            if (skills[skillChoice-1].toTarget()){
                std::cout << "Select target's index: ";
                int idx; 
                std::cin >> idx;
                if (idx < (int) chambers[chamberIdx].getMobs().size()) {
                    Mob* m = chambers[chamberIdx].getMobs()[idx];
                    player->useSkill(skills[skillChoice-1], chambers[chamberIdx].getMobs()[idx]);
                    if (m->getCurrentHealth() <= 0) {
                        std::cout <<  m->getName() << " died. ";
                        shared_ptr<Item> loot = m->dropLoot();
                        QuestManager::notifyEvent('I', loot->getName());
                        player->getInventory().addItem(loot, 1);
                        QuestManager::notifyEvent('M', m->getName());
                        chambers[chamberIdx].getMobs().erase(chambers[chamberIdx].getMobs().begin()+idx);
                    }
                }
            } else {
                player->useSkill(skills[skillChoice-1], chambers[chamberIdx].getMobs()[0]);
            }
                                                        // targetnya ga dipake  
            std::cout << "Using skill " << sk << " ";
        }
    }
    else if (action == 4) { //fled
        std::cout << "You Fled!" << endl;
        setTotalPenalty((int) getTotalPenalty()/2);   
        setFled(true); // TODO : kalau ga dibutuhin hapus aja atributnya
    }
}

void Dungeon::mobsTurn(int chamberIdx){
    shared_ptr<Character> player = Game::getPlayer();
    for (auto mob:chambers[chamberIdx].getMobs()){
        int randomSkill = RandomGenerator::getIntRandomValue(0, mob->getSkills().size()-1);
        mob->useSkill(mob->getSkills()[randomSkill], player.get());
        std::cout << mob->getName() << "used " << mob->getSkills()[randomSkill].getSkillName() << std::endl;
    }
}

void Dungeon::finishDungeon(){
    shared_ptr<Character> player = Game::getPlayer();
    if (player->getCurrentHealth() <= 0){
        std::cout << "For losing you got a penalty of " << getTotalPenalty() << " gold!" << endl;
        std::cout << "Current gold: " << player->getGold() << " gold" << endl;
        player->addGold((-1) * getTotalPenalty());
    } else if (isFinished()){
        std::cout << "You finished the dungeon!" << std::endl;
        QuestManager::notifyEvent('D', getRank());
        if (isDoubleDungeon) {
            player->addExp(getTotalReward().first * 3);
            std::cout << "You got " << getTotalReward().first * 3 << " exp and"; 
        }
        else {
            player->addExp(getTotalReward().first);
            std::cout << "You got " << getTotalReward().first << " exp and"; 
        }
        player->addGold(getTotalReward().second);
        std::cout << getTotalReward().second << " gold" << std::endl;
        std::cout << "Current exp: " << player->getExp() << std::endl;
        std::cout << "You can now gacha for coins." << endl;
        std::cout << "Win big or go home!" << endl;
        std::cout << "Will you win the GRAND PRIZE 300 coins?" << endl;
        std::cout << "Cost: 50 coins" << endl;
        std::cout << "Do you want to gacha for coins? (y/n)" << endl;
        char choice;
        std::cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            std::cout << "Giving luck a chance I see." << endl;
            coinGacha();
        } else {
            std::cout << "You chose not to gacha." << endl;
        }
    } else {
        std::cout << "For fleeing you got a penalty of " << getTotalPenalty() << " gold!" << endl;
        std::cout << "Current gold: " << player->getGold() << " gold" << endl;
        player->addGold((-1) * getTotalPenalty());
    }
}

void Dungeon::coinGacha() {
    std::shared_ptr<Character> player = Game::getPlayer();
    int coin = player->getGold();
    int gachaCost = 50;

    if (coin < gachaCost) {
        std::cout << "Not enough coins!" << std::endl;
        return;
    }

    player->addGold(-gachaCost);

    const int numBoxes = 5;
    int finalPos = rand() % numBoxes;
    int totalFrames = 15 + finalPos; 
    int pos;

    for (int frame = 0; frame <= totalFrames; ++frame) {
        int pos = frame % numBoxes;

        system("clear"); 
        std::cout << "[   ] [   ] [   ] [   ] [   ]\n";
        for (int i = 0; i < numBoxes; ++i) {
            if (i == pos)
                std::cout << "  ↑   ";
            else
                std::cout << "      ";
        }
        std::cout << "\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100 + frame * 10));
    }

    // hasil akhir
    system("clear");
    std::cout << "[   ] [   ] [   ] [   ] [   ]\n";
    for (int i = 0; i < numBoxes; ++i) {
        if (i == finalPos)
            std::cout << "  ↑   ";
        else
            std::cout << "      ";
    }
    std::cout << "\n";

    float winGacha = RandomGenerator::getFloatRandomValue();
    if (winGacha < 0.8) {
        std::cout << "Ouch, you only get 5 coins\n";
        player->addGold(5);
    } else {
        std::cout << "Congratulations! You win 300 coins\n";
        player->addGold(300);
    }
    std::cout << "Current coins: " << player->getGold() << std::endl;
}