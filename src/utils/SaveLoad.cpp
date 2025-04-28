#include "SaveLoad.hpp"
#include "Game.hpp"
#include "SaveLoadException.hpp"
#include "Item.hpp"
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
        loadMobLootConfig(folderPath + "/mobloot.txt");

        if (type == 1) {
            loadBackpackConfig(folderPath + "/backpack.txt");
            loadEquipmentConfig(folderPath + "/equipment.txt");
            loadPlayerConfig(folderPath + "/player.txt");
        }

        cout << "Load success!" << endl;
    } catch (const FailedOpenFile& e) {
        cout << e.what() << e.getFileName() << endl;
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
        throw FailedOpenFile(filePath);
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
        throw FailedOpenFile(filePath);
    }
}

void SaveLoad::loadMobLootConfig(const string& filePath) {
    ifstream file(filePath);
    if (file.is_open()) {
        string line, mobName, idItem;
        float chance;

        while (getline(file, line)) {
            istringstream iss(line);
            iss >> mobName >> idItem >> chance;

            Game::mobLoot.insert({mobName, {idItem, chance}});
        }
        file.close();
    } else {
        throw FailedOpenFile(filePath);
    }
}

void SaveLoad::loadBackpackConfig(const string& filePath) {
    // #<ROW INDEX> <COL INDEX> <ITEM ID> <TOTAL STACK>
    ifstream file(filePath);
    if (file.is_open()) {
        string line, idItem;
        int row, col, totStack;

        while (getline(file, line)) {
            istringstream iss(line);
            iss >> row >> col >> idItem >> totStack;

            Game::backpackConfig.push_back({row, col, idItem, totStack});
        }
        file.close();
    } else {
        throw FailedOpenFile(filePath);
    }
}

void SaveLoad::loadEquipmentConfig(const string& filePath) {
    ifstream file(filePath);
    if (file.is_open()) {
        string line, equipType, itemId;

        while (getline(file, line)) {
            istringstream iss(line);
            itemId = "";
            iss >> equipType >> itemId;

            Game::equipmentConfig.insert({equipType, itemId});
        }
        file.close();
    } else {
        throw FailedOpenFile(filePath);
    }
}

void SaveLoad::loadPlayerConfig(const string& filePath) {
    ifstream file(filePath);
    if (file.is_open()) {
        string line, name, type, skillName;
        int level, exp, mastery, gold, maxHealth, healthRegen, maxMana, manaRegen, attackDamage, strength, intelligence, agility;
        int skillPathLearned1, skillPathLearned2;

        getline(file, line);
        istringstream iss(line);
        iss >> name >> level >> exp >> mastery >> gold >> type >> maxHealth >> healthRegen >> maxMana >> manaRegen >> attackDamage;

        getline(file, line);
        istringstream iss(line);
        iss >> strength >> intelligence >> agility;

        Game::player = createCharacter(name);
        Game::player->setLevel(level);
        Game::player->setExp(exp);
        Game::player->setMastery(mastery);
        Game::player->setGold(gold);
        Game::player->setType(type);
        Game::player->setMaxHealth(maxHealth);
        Game::player->setMaxMana(maxMana);
        Game::player->setManaRegen(manaRegen);
        Game::player->setAttackDamage(attackDamage);
        Game::player->setStrength(strength);
        Game::player->setIntelligence(intelligence);
        Game::player->setAgility(agility);

        getline(file, line);
        istringstream iss(line);
        iss >> skillPathLearned1 >> skillPathLearned2;

        for (int i = 0; i < skillPathLearned1; i++){
            Game::player->learnSkillPath(0);
        }

        for (int i = 0; i < skillPathLearned2; i++){
            Game::player->learnSkillPath(1);
        }

        // TO DO: setup inventory based on backpack.txt
        for (const auto& entry : Game::backpackConfig) {
            int row = std::get<0>(entry);
            int col = std::get<1>(entry);
            const string& idItem = std::get<2>(entry);
            int totStack = std::get<3>(entry);

            // Create item
            shared_ptr<Item> item = Item::createItem(idItem);

            // Set stack count
            item->setAmount(totStack);

            // Place into player's backpack
            Game::player->getInventory().insertItemAt(item, row, col);
        }
        
        for (auto& equipment : Game::getEquipmentConfig()) {
            if (equipment.second != "") {
                Game::player->addEquipment(Item::createItem(equipment.first));
            }
        }



        file.close();
    } else {
        throw FailedOpenFile(filePath);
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