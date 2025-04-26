#include "SaveLoad.hpp"
#include "Game.hpp"
#include <sstream>

using namespace std;

string SaveLoad::folderPath = "./data/default"; // default config

static Rarity convertRarity(const char& c) {
    switch (c) {
        case 'E' : return Rarity::Common;
        case 'D' : return Rarity::Uncommon;
        case 'C' : return Rarity::Rare;
        case 'B' : return Rarity::Epic;
        case 'A' : return Rarity::Legendary;
        case 'S' : return Rarity::Mythic;
        default  : return Rarity::Common;
    }
}

static ItemType convertItemType(const string& type) {
    if (type == "Weapon") return ItemType::Weapon;
    if (type == "Armor")  return ItemType::Armor;
    if (type == "Potion") return ItemType::Potion;
    if (type == "Pendant") return ItemType::Pendant;
    return ItemType::Weapon;
}

void SaveLoad::loadGame(int type) {
    try {
        // input folder path
        if (type == 1){
            cout << "Input folder config: ";
            cin >> folderPath;
            cout << endl;
        }

        // validate folder path
        if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
            cerr << "Folder path is invalid." << endl;
            return;
        }
        
        // load each file
        loadItemsConfig(folderPath + "/item.txt");
        loadShopConfig(folderPath + "/shop.txt");

        cout << "Load success!" << endl;
    } catch (const exception& e) {
        cerr << "Error loading state: " << e.what() << endl;
    }
}


void SaveLoad::loadItemsConfig(const string& filePath) {
    ifstream file(filePath);
    if (file.is_open()) {
        string line, itemID, itemName, itemType, effect;
        char rarity; int baseStat;
        while (getline(file, line)) {
            istringstream iss(line);
            iss >> itemID >> itemName >> itemType >> rarity >> baseStat;

            ItemsConfig item(itemID, itemName, convertItemType(itemType), convertRarity(rarity), baseStat);

            while (iss >> effect) {
                item.addEffect(effect);
            }

            Game::itemsConfig.insert({itemID, item});
        }
        file.close();
    } else {
        cerr << "Failed to open file: " << filePath << endl;
    }
}

void SaveLoad::loadShopConfig(const string& filePath) {
    ifstream file(filePath);
    if (file.is_open()) {
        string line, itemName;
        char rarity; int basePrice, stock;

        while (getline(file, line)) {
            istringstream iss(line);
            iss >> itemName >> rarity >> basePrice >> stock;

            Game::shopConfig.insert({itemName, ShopConfig(itemName, convertRarity(rarity), basePrice, stock)});
        }
        file.close();
    } else {
        cerr << "Failed to open file: " << filePath << endl;
    }
}



// void SaveLoad::saveGame() {
//     try {
//         // validate folder path
//         if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
//             std::cerr << "Folder path is invalid." << std::endl;
//             return;
//         } 
//         // save state file
//         for (const auto& entry : fs::directory_iterator(folderPath)) {
//             // save each file
//             if (entry.is_regular_file() && entry.path().extension() == ".txt") {
//                 saveFile(entry.path().string());
//             }
//         }
//     } catch (const exception& e) {
//         cerr << "Error saving state: " << e.what() << endl;
//     }
// }

// void SaveLoad::loadFile(const string& filePath) {
//     ifstream file(filePath);
//     if (file.is_open()) {
//         string line;
//         while (getline(file, line)) {
//             // extract filename
//             string filename = fs::path(filePath).filename().string();
//             cout << "Loaded from " << filename << ": " << line << endl;
//             // item.txt
//             if (filename == "item.txt"){ extractItemsConf(line);}
//             // shop.txt
//             if (filename == "shop.txt"){ extractShopConf(line); }
//             // mobloot.txt
//             if (filename == "mobloot.txt") { extractMobLootConf(line); }
//             // mob.txt
//             // skill.txt
//             // effect.txt
//             // backpak.txt
//             // equipment.txt
//             // player.txt
//         }
//         file.close();
//     } else {
//         cerr << "Failed to open file: " << filePath << endl;
//     }
// }

// void SaveLoad::saveFile(const std::string& filePath) {
//     ofstream file(filePath);
//     if (file.is_open()) {
//         file << "Game state data\n";
//         file.close();
//     } else {
//         cerr << "Failed to open file: " << filePath << endl;
//     }
// }

// // TO DO: more than 1 effect
// void SaveLoad::extractItemsConf(const string& line) {
//     // #<Item ID> <Item Name> <Item Type> <Rarity> <Base Atk> <Effect 1> <Effect 2> <Effect 3>
//     istringstream iss(line);

//     string itemID, itemName, itemType, effect;
//     char rarity;
//     int baseAtk;
    
//     iss >> itemID >> itemName >> itemType >> rarity >> baseAtk >> effect;

//     Game::itemsConf.insert({itemID, {itemName, itemType, rarity, baseAtk, effect}});
// }

// void SaveLoad::extractShopConf(const string& line) {
//     // #<Item Name> <Item Rarity> <Base Price> <Stock>
//     istringstream iss(line);

//     string itemName;
//     char itemRarity;
//     int basePrice, stock;

//     iss >> itemName >> itemRarity >> basePrice >> stock;

//     Game::shop.push_back({itemName, itemRarity, basePrice, stock});
// }

// void SaveLoad::extractMobLootConf(const string& line) {
//     // #<Mob> <ITEM ID> <PROBABILITY>
//     istringstream iss(line);

//     string mobName, itemId;
//     float probability;
//     Game::mobLoot.insert({mobName, {itemId, probability}});
// }