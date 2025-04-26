#include "Game.hpp"
#include "Item.hpp"
#include "SaveLoad.hpp"
#include "Character.hpp"
#include "Dungeon.hpp"

#include <iostream>
#include <string>

using namespace std;

map<string, Skill> Game::skillsConfig; // key = name
map<string, ItemInfo> Game::itemsConfig; // key = id, value = props
map<string, ShopInfo> Game::shopConfig; // key = itemName
Character* player = nullptr;

map<string, Skill> &Game::getSkillsConfig() {
    return skillsConfig;
}
map<string, ItemInfo> &Game::getItemsConfig() {
    return itemsConfig;
}
map<string, ShopInfo> &Game::getShopConfig() {
    return shopConfig;
}

Character* &Game::getPlayer()  {
    return player;
}

void Game::init() {
    cout << "Welcome to Purry Levelling!" << endl;

    int choice;
    while (true) {
        cout << "Do you want to load state?\n 1. Load Game\n 2. New Game" << endl;
        cout << "Your choice (1/2): ";
        cin >> choice; cout << endl;

        SaveLoad::loadGame(choice);

        for (auto it = itemsConfig.begin(); it != itemsConfig.end(); ++it){
            ItemInfo info = it->second;
            cout << it->first << " - " << info.name << " " << info.baseStat << " ";
            for (auto eff : info.effectsName) {
                cout << eff << ", ";
            }
            cout << endl;
        }

        for (auto it = shopConfig.begin(); it != shopConfig.end(); ++it){
            ShopInfo info = it->second;
            cout << it->first << " - " << info.price << " " << info.stock << endl;
        }

        if (choice == 1) {
            // SaveLoad::loadState();
            break;
        }
        if (choice == 2) {
            bool valid = false;
            while (!valid) {
                cout << "Choose your character: " << endl;
                cout << " 1. Fighter\n 2. Mage\n 3. Assassin\n 4. Necromancer\n 5. Berserker" << endl;
                cout << "Your choice (number): ";
                cin >> choice; cout << endl;
                switch (choice) {
                    case 1:
                        // player = new Fighter();
                        valid = true;
                        break;
                    case 2:
                        // player = new Mage();
                        valid = true;
                        break;
                    case 3:
                        // player = new Assassin();
                        valid = true;
                        break;
                    case 4:
                        // player = new Necromancer();
                        valid = true;
                        break;
                    case 5:
                        // player = new Berserker();
                        valid = true;
                        break;
                    default:
                        cout << "Input must between 1-5." << endl;
                        cin.clear();
                        cin.ignore(1000, '\n');
                }

            }
            home(); // go to Home
            return;
        }
        cout << "Input must between 1-2." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    

}

void Game::home() {
    int choice;
    while (true) {
        cout << "Menu: " << endl;
        cout << " 1. Profile\n 2. Backpack\n 3. Explore Skill\n 4. Shop\n 5. Train in Dungeon\n 6. Exit" << endl;
        cout << "Your choice (number): ";
        cin >> choice; cout << endl;
        switch (choice) {
            case 1:
                // print profile/character info, equipped items
                break;
            case 2:
                // print inventory backpack
                break;
            case 3:
                // print skill tree
                break;
            case 4: 
                // go to shop, leaving Game::home()
                break;
            case 5: 
                // enter dungeon, leaving Game::home()
                break;
            case 6:
                end();
                return;
            default:
                cout << "Input must between 1-6." << endl;
                cin.clear();
                cin.ignore(1000, '\n');
        }
    }
}


void Game::startDungeon(){
    int level = player->getLevel();
    int gold = player->getGold();
    string rank;
    cout << "Select Dungeon Rank:" << endl;
    cout << "E - D - C - B - A - S - SPECIAL" << endl;
    cin << rank; 
    cout << endl;
    // add try catch block
    Dungeon d(rank);
    int countChamber = 0
    while (countChamber < d.getChamberNum && !d.isCleared()){
        (while !d.getChambers()[countChamber].isCleared() && player->getHealth > 0){
            cout << "Choose action: "
            << "1) Attack "
            << "2) Use Item "
            << "3) Use Skill "
            << "4) Flee "
            << "> ";
            int action;
            cin << action;
            Dungeon::handleAction(action, countChamber); 
        }  
        countChamber++; 
    }
}

void Game::end() {
    char choice;
    while (true) {
        cout << "Do you want to save the game? (y/n): ";
        cin >> choice;
        if (choice == 'y') {
            // SaveLoad::saveGame();
            cout << "See you later!" << endl;
            // delete player;
            return;
        }
        if (choice == 'n') {
            cout << "See you later!" << endl;
            // delete player;
            return;
        }
        cout << "Input must be either 'y' or 'n'." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
}