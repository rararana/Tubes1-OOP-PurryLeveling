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
#include "Shop.hpp"
#include "Factory.hpp"
#include <random>

Dungeon::Dungeon(string r) : rank(r){
    totalReward.first = 0;
    totalReward.second = 0;
    fled = false;

    float doubleDungeonChance = RandomGenerator::getFloatRandomValue(0.0, 1.0);

    if (doubleDungeonChance < 0.2) {  
        isDoubleDungeon = true;
        scale = 2.0;
        std::cout << "Double Dungeon!" << endl;
        cout << "Double the difficulty, but triple the reward." << endl;
        cout << endl;
    } else {
        isDoubleDungeon = false;
        scale = 1.0;
    }
    if (rank == "E" || rank == "e") {
        chamberNum = 1;
        totalPenalty = 10;
        std::cout << "Number of chambers: " << chamberNum << std::endl; // Debugging
        Chamber c(false, 1.0 * scale, 0, 10, 0, 1);
        chambers.push_back(c);
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
    } 
    else if (rank == "D" || rank == "d") {
        chamberNum = 2;
        totalPenalty = 20;
        std::cout << "Number of chambers: " << chamberNum << std::endl; // Debugging
        for (int i = 0; i < chamberNum; i++) {
            Chamber c(false, 1.5 * scale, 0, 25, 0, i + 1);
            chambers.push_back(c);
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second;
        }
    } 
    else if (rank == "C" || rank == "c") {  
        totalPenalty = 75;
        chamberNum = 3;
        std::cout << "Number of chambers: " << chamberNum << std::endl; // Debugging
        for (int i = 0; i < chamberNum - 1; i++) {
            Chamber c(false, 2.0 * scale, 10, 35, 1, i + 1);
            chambers.push_back(c);
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second;
        }
        Chamber c(true, 2.0 * scale, 10, 35, 1, 1);
        chambers.push_back(c);
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
    } 
    else if (rank == "B" || rank == "b") {
        chamberNum = 4;
        totalPenalty = 150;
        std::cout << "Number of chambers: " << chamberNum << std::endl; // Debugging
        for (int i = 0; i < chamberNum - 1; i++) {
            Chamber c(false, 3.0 * scale, 20, 50, 2, i + 1);
            chambers.push_back(c); 
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second;
        }
        Chamber c(true, 3.0 * scale, 20, 50, 2, 2);
        chambers.push_back(c);
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
    } 
    else if (rank == "A" || rank == "a") {
        chamberNum = 5;
        totalPenalty = 250;
        std::cout << "Number of chambers: " << chamberNum << std::endl; // Debugging
        for (int i = 0; i < chamberNum - 1; i++) {
            Chamber c(false, 4.0 * scale, 30, 70, 3, i + 1);
            chambers.push_back(c); 
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second;
        }
        Chamber c(true, 4.0 * scale, 30, 70, 3, 3);
        chambers.push_back(c);
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
    } 
    else if (rank == "S" || rank == "s") {
        chamberNum = 6;
        totalPenalty = 500;
        scalingFactor = 5.0;
        std::cout << "Number of chambers: " << chamberNum << std::endl; // Debugging
        for (int i = 0; i < chamberNum - 1; i++) {
            Chamber c(false, 5.0 * scale, 50, 100, 4, i + 1);
            chambers.push_back(c); 
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second;
        }
        Chamber c(true, 5.0 * scale, 50, 100, 4, 4);
        chambers.push_back(c);
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
    } 
    else if (rank == "SPECIAL" || rank == "special" || rank == "Special") {
        int mobNum = RandomGenerator::getIntRandomValue(1,100);
        int bossLevel = RandomGenerator::getIntRandomValue(1,5);
        chamberNum = 100;
        totalPenalty = 10;
        std::cout << "Number of chambers: " << chamberNum << std::endl; // Debugging
        for (int i = 0; i < chamberNum - 1; i++) {
            Chamber c(false, 5.0 * scale, 0, i, bossLevel, mobNum);
            chambers.push_back(c); 
            totalReward.first += c.getReward().first;
            totalReward.second += c.getReward().second;
        }
        Chamber c(true, 5.0 * scale, 0, 10, bossLevel, mobNum);
        chambers.push_back(c);
        totalReward.first += c.getReward().first;
        totalReward.second += c.getReward().second;
    }    
    cout << endl;
}

int Dungeon::getCost(string rank){
    if (rank == "E" || rank == "e") {
        return 0;
    } else if (rank == "D" || rank == "d") {
        return 0;
    } else if (rank == "C" || rank == "c") {
        return 150;
    } else if (rank == "B" || rank == "b") {
        return 300;
    } else if (rank == "A" || rank == "a") {
        return 500;
    } else if (rank == "S" || rank == "s") {
        return 1000;
    } else if (rank == "SPECIAL" || rank == "special" || rank == "Special") {
        return 0;
    }
    return -1; // Invalid rank
}
int Dungeon::getChamberNum() const{
    return chamberNum;
}
vector<Chamber>& Dungeon::getChambers() {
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
    std::cout << "[Player]" << std::endl;
    std::cout << "[Lv. " << player->getLevel() << ']' << std::endl;
    std::cout << " HP: " << player->getCurrentHealth()
    << "/" << player->getMaxHealth() << std::endl;
    std::cout << " Mana: " << player->getCurrentMana()
    << "/" << player->getMaxMana() << std::endl;

    std::cout << "[Enemies]" << std::endl;
    for (size_t i = 0; i < chambers[chamberIdx].getMobs().size(); ++i) {
        std::cout << " [" << i + 1 << "] " 
                  << chambers[chamberIdx].getMobs()[i]->getName() << " [Lv. " << chambers[chamberIdx].getMobs()[i]->getLevel() << ']'
                  << " (HP: " << chambers[chamberIdx].getMobs()[i]->getCurrentHealth()
                  << ") " << std::endl;
    }    
    std::cout << std::endl;
}

void Dungeon::handleAction(int action, int chamberIdx, bool *actionDone) {
    shared_ptr<Character> player = Game::getPlayer();
    try {
        auto& mobs = chambers[chamberIdx].getMobsChamber();

        if (action == 1) {
            std::cout << "Select target's index: ";
            size_t idx;
            std::cin >> idx;
            idx--;
            if (idx < mobs.size()) {
                Mob* m = mobs[idx];
                std::string mobName = m->getName();
                player->attack(*m);
                std::cout << "You hit " << mobName << " for " << player->getAttackDamage() << " damage." << std::endl;
                *actionDone = true;
                if (m->getCurrentHealth() <= 0) {
                    std::cout << mobName << " died. " << std::endl;
                    shared_ptr<Item> loot = m->dropLoot();
                    if (loot) {               
                        loots.push_back(loot);                      
                    }
                    QuestManager::notifyEvent('M', mobName);
                    mobs.erase(mobs.begin() + idx);
                }
            } else {
                throw OutOfRangeException();
            }
        } else if (action == 2) { // item
            if (player->getInventory().getBackpack().empty() || player->getInventory().countPotion() == 0) {
                std::cout << "No potions to use! ";
            } else {
                player->getInventory().showPotion();
                std::string potionChoice;
                std::cout << "What potion do you want to choose? ";
                std::cin >> potionChoice;
                std::shared_ptr<Item> item = player->getInventory().findItem<std::shared_ptr<Item>>(potionChoice);
                if (!item) {
                    std::cout << "Item not found.\n";
                    return;                                     
                }
                Item* t = item.get();
                if (item->toTarget()) {
                    std::cout << "Select target's index: ";
                    int idx;
                    std::cin >> idx;
                    idx--;
                    if (idx < 0 || idx >= (int) mobs.size()) {
                        throw OutOfRangeException();
                    } 
                    player->useItem(t, *mobs[idx]);
                    Mob* m = mobs[idx];
                    std::string mobName = m->getName();
                    if (m->getCurrentHealth() <= 0) {
                        std::cout << mobName << " died. ";
                        shared_ptr<Item> loot = m->dropLoot();
                        if (loot) {               
                            loots.push_back(loot);                      
                        }
                        QuestManager& qm = Game::getQuestManager();
                        qm.notifyEvent('M', mobName);   
                        qm.checkComplete();
                        mobs.erase(mobs.begin() + idx);
                    }
                } else {
                    if (!mobs.empty()) {
                        player->useItem(t, *mobs[0]);
                    }
                }
                std::cout << "Used item: " << potionChoice << std::endl;
                *actionDone = true;
            }
        } else if (action == 3) { // skills
            if (player->getSkills().empty()) {
                std::cout << "No skills! ";
            } else {
                std::vector<Skill*> skills = player->getSkills();
                int counter = 0;
                std::cout << "Select skill: " << std::endl;
                for (auto& skill : skills) {
                    std::cout << counter + 1 << ". " << skill->getSkillName() << '(' << "Mana Cost: " << skill->getManaCost() << ')' << std::endl;
                    counter++;
                }
                int skillChoice;
                std::cin >> skillChoice;
                if (skillChoice <= 0 || skillChoice > (int)skills.size()) {
                    throw OutOfRangeException();
                }
                Skill& chosenSkill = *skills[skillChoice - 1];
                std::string sk = chosenSkill.getSkillName();

                if (chosenSkill.toTarget()) {
                    std::cout << "Select target's index: ";
                    int idx;
                    std::cin >> idx;
                    idx--;
                    if (idx < 0 || idx >= (int)mobs.size()) {
                        throw OutOfRangeException();
                    }
                    Mob* m = mobs[idx];
                    std::string mobName = m->getName();
                    player->useSkill(chosenSkill, m);
                    if (m->getCurrentHealth() <= 0) {
                        std::cout << mobName << " died. ";
                        shared_ptr<Item> loot = m->dropLoot();
                        if (loot) {               
                            loots.push_back(loot);                      
                        }
                        QuestManager& qm = Game::getQuestManager();
                        qm.notifyEvent('M', mobName);   
                        qm.checkComplete();
                        mobs.erase(mobs.begin() + idx);
                    }
                } else {
                    if (!mobs.empty()) {
                        player->useSkill(chosenSkill, mobs[0]);
                    }
                }
                //std::cout << "Using skill " << sk << std::endl;
                *actionDone = true;
            }
        } else if (action == 4) { // fled
            std::cout << "You Fled!" << std::endl;
            setTotalPenalty(getTotalPenalty() / 2);
            setFled(true);
            *actionDone = true;
        } else if (action == 5){ // cheat
            while (true) {
                cout << "Enter cheat code (or type 'cancel' to skip): ";
                string kodeCheat;
                cin >> kodeCheat;
                if (kodeCheat == "cancel") {
                    break; 
                }
                CheatCode code = stringToCheatCode(kodeCheat);
                if (code == CheatCode::ADDHP) {
                    int hp;
                    while (true) {
                        cout << "How much HP do you want to add? ";
                        if (cin >> hp && hp >= 0) {
                            break;
                        }
                        cout << "Input must be a positive whole number, and not too big, please!\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    }
                    Cheat::addHP(hp, player);
                    break; 
                } else if (code == CheatCode::RESETEFFECTS){
                    Cheat::resetEffects(player);
                    //*actionDone = true;
                    break; 
                } else if (code == CheatCode::CLEARCHAMBER){
                    Cheat::clearChamber(this, chamberIdx);
                    *actionDone = true;
                    return;
                    break; 
                } else {
                    cout << "Invalid cheat code. Try again or type 'cancel' to skip.\n";
                }
            }
        }
        else {
            throw OutOfRangeException();
        }
    } catch (OutOfRangeException& e) {
        std::cout << "Invalid index! " << e.what() << std::endl;
    }catch (ManaCostNotEnough& e) {
        std::cout << "Invalid index! " << e.what() << std::endl;
    }
}

void Dungeon::mobsTurn(int chamberIdx) {
    shared_ptr<Character> player = Game::getPlayer();
    std::cout << std::endl << "ENEMY'S TURN!!!" << std::endl;
    for (auto mob : chambers[chamberIdx].getMobs()) {
        if (mob->getCurrentHealth() <= 0) {
            continue; 
        } else {
            if (auto boss = dynamic_cast<BossMob*>(mob)) {
                boss->attack(*player);
            } else {
                //std::cerr << "Warning: unknown Mob type for " << mob->getName() << ", using base attack.\n";
                mob->attack(*player); // fallback — pastikan aman kalau ini dipanggil
            }
        }
    }


    std::cout << std::endl;
}

void Dungeon::finishDungeon() {
    //cout << Styling::GameOverHeader;
    shared_ptr<Character> player = Game::getPlayer();
    if (player->getCurrentHealth() <= 0) {
        std::cout << Styling::GameOverHeader;
        std::cout << "For losing you got a penalty of " << getTotalPenalty() << " gold!" << std::endl;
        std::cout << "Current gold: " << player->getGold() << " gold" << std::endl;
        player->addGold((-1) * getTotalPenalty());
    } else if (isFinished()) {
        std::cout << "You finished the dungeon!" << std::endl;
        QuestManager& qm = Game::getQuestManager();
        qm.notifyEvent('D', getRank());   
        qm.checkComplete();
        if (isDoubleDungeon) {
            player->addExp(getTotalReward().first * 3);
            std::cout << "You got " << getTotalReward().first * 3 << " exp and " << getTotalReward().second * 3 << " gold!" << std::endl;
        } else {
            player->addExp(getTotalReward().first);
            std::cout << "You got " << getTotalReward().first << " exp and " << getTotalReward().second << " gold!" << std::endl;
        }
        player->addGold(getTotalReward().second);
        if (!loots.empty()){
            std::cout << "Items you got: " << std::endl;
            for (auto& loot : loots) {
                std::cout << loot->getName() << std::endl;
                QuestManager& qm = Game::getQuestManager();
                qm.notifyEvent('I', loot->getName());   
                qm.checkComplete();
                player->getInventory().addItem(loot, 1);
            }
        }

        map<string, ItemsConfig>& items = Game::getItemsConfig();
        int randomItemIndex = RandomGenerator::getIntRandomValue(0, items.size() - 1);
        std::cout << "You got a random item!" << std::endl;
        auto it = items.begin();
        std::advance(it, randomItemIndex);
        string itemId = it->first;
        shared_ptr<Item> bonusItem = Factory::createItem(itemId);
        std::cout << "You got: " << bonusItem->getName() << std::endl;
        player->getInventory().addItem(bonusItem, 1);

        std::cout << "You can now gacha for coins." << std::endl;
        std::cout << "Wanna give it a try to win the GRAND PRIZE of 300 coins?" << std::endl;
        std::cout << "Cost: 50 coins" << std::endl;
        std::cout << "Do you want to gacha for coins? (y/n) ";
        char choice;
        std::cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            std::cout << "Giving luck a chance I see." << std::endl;
            cout << Styling::CoinGachaHeader;
            coinGacha();
        } else {
            std::cout << "You chose not to gacha." << std::endl;
        }
    } else if (getFled()) {
        std::cout << "For fleeing you got a penalty of " << getTotalPenalty() << " gold!" << std::endl;
        player->addGold((-1) * getTotalPenalty());
        std::cout << "Current gold: " << player->getGold() << " gold" << std::endl;
    }
    player->reset();
    Shop::restockShop();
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

    // final display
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