#include "SaveLoad.hpp"
#include "Game.hpp"
#include "Factory.hpp"
#include "SaveLoadException.hpp"
#include "Item.hpp"
#include "Inventory.hpp"
#include "Quest.hpp"
#include <sstream>

using namespace std;

string SaveLoad::folderPath = "./data/default"; // default config

static string convertItemTypetoString(const ItemType type) {
    if (type == ItemType::Weapon) return "Weapon";
    if (type == ItemType::Armor)  return "Armor";
    if (type == ItemType::Potion) return "Potion";
    if (type == ItemType::Pendant) return "Pendant";
    return "Weapon";
}

static string convertRaritytoString(Rarity rarity) {
    switch (rarity) {
        case Rarity::Common     : return "E";
        case Rarity::Uncommon   : return "D";
        case Rarity::Rare       : return "C";
        case Rarity::Epic       : return "B";
        case Rarity::Legendary  : return "A";
        case Rarity::Mythic     : return "S";
        default                 : return "E";
    }
}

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
        istringstream iss1(line);
        iss1 >> name >> level >> exp >> mastery >> gold >> type >> maxHealth >> healthRegen >> maxMana >> manaRegen >> attackDamage;

        getline(file, line);
        istringstream iss2(line);
        iss2 >> strength >> intelligence >> agility;

        Game::player = Factory::createCharacter(name);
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
        istringstream iss3(line);
        iss3 >> skillPathLearned1 >> skillPathLearned2;

        for (int i = 0; i < skillPathLearned1; i++){
            Game::player->learnSkillPath(0);
        }

        for (int i = 0; i < skillPathLearned2; i++){
            Game::player->learnSkillPath(1);
        }

        for (const auto& entry : Game::getBackpackConfig()) {
            int row = get<0>(entry);
            int col = get<1>(entry);
            const string& idItem = get<2>(entry);
            int totStack = get<3>(entry);
            shared_ptr<Item> item = Factory::createItem(idItem);

            Game::player->getInventory().insertItemAt(item, totStack, row, col);
        }
        
        for (auto& equipment : Game::getEquipmentConfig()) {
            if (equipment.second != "") {
                Game::player->addEquipment(Factory::createItem(equipment.first));
            }
        }

        file.close();
    } else {
        throw FailedOpenFile(filePath);
    }
}

void SaveLoad::loadQuestConfig(const string& filePath) {
    std::ifstream file(filePath);
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            int id, objectiveCount, targetCount, rewardExp, rewardGold, completedInt;
            std::string description, objective;
            char type;
            
            iss >> id;
            iss.ignore(1, '"');
            std::getline(iss, description, '"');
            iss >> type >> objective >> objectiveCount >> targetCount >> rewardExp >> rewardGold >> completedInt;

            Quest q(id, description, type, objective, objectiveCount, targetCount, {rewardExp, rewardGold}, completedInt == 1);
            Game::getQuestManager().addQuest(q);
        }
        file.close();
    } else {
        throw FailedOpenFile(filePath);
    }
}


void SaveLoad::saveQuestConfig(const string& filePath) {
    std::ofstream file(filePath);
    if (file.is_open()) {
        const auto& quests = Game::getQuestManager().getAllQuests();
        for (size_t i = 0; i < quests.size(); ++i) {
            const Quest& q = quests[i];
            file << q.getId() << " " << q.getDescription() << " " << q.getType() << " "
                 << q.getObjective() << " " << " " << q.getTargetCount() << " "
                 << q.getReward().first << " " << q.getReward().second << " " << (q.isCompleted() ? 1 : 0);
            if (i != quests.size() - 1) file << "\n";
        }
        file.close();
    } else {
        std::cerr << "Failed to write quest file: " << filePath << std::endl;
    }
}

void SaveLoad::saveGame() {
    try {
        // validate folder path
        if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
            std::cerr << "Folder path is invalid." << std::endl;
            return;
        } 

        // save state file
        saveItemsConfig(folderPath + "/item.txt");
        saveShopConfig(folderPath + "/shop.txt");
        saveMobLootConfig(folderPath + "/mobloot.txt");
        saveBackpackConfig(folderPath + "/backpack.txt");
        saveEquipmentConfig(folderPath + "/equipment.txt");
        savePlayerConfig(folderPath + "/player.txt");

    } catch (const exception& e) {
        cerr << "Error saving state: " << e.what() << endl;
    }
}

void SaveLoad::saveItemsConfig(const string& filePath) {
    // #<Item ID> <Item Name> <Item Type> <Rarity> <Base Atk> <Effect 1> <Effect 2> <Effect 3>
    ofstream file(filePath);
    if (file.is_open()) {
        auto& items = Game::getItemsConfig();
        int count = 0;
        int size = items.size();
        for (auto& item : items) {
            file << item.second.getId() << " " << item.second.getName() << " " <<
            convertItemTypetoString(item.second.getType()) << " " <<
            convertRaritytoString(item.second.getRarity()) << item.second.getBaseStat() << " ";
            for (auto& effect : item.second.getEffectName()) {
                file << effect;
            }
            count++;
            if (count != size) file << "\n";
        }
        file.close();
    } else {
        cerr << "Failed to write file: " << filePath << endl;
    }
}

void SaveLoad::saveMobLootConfig(const string& filePath) {
    // #<Mob> <ITEM ID> <PROBABILITY>
    ofstream file(filePath);
    if (file.is_open()) {
        auto& mobLoots = Game::getMobLoot();
        int count = 0;
        int size = mobLoots.size();
        for (auto& loot : mobLoots) {
            file << loot.first << " " << loot.second.first << " " << loot.second.first;
            count++;
            if (count != size) file << "\n";
        }
        file.close();
    } else {
        cerr << "Failed to write file: " << filePath << endl;
    }
}

void SaveLoad::saveBackpackConfig(const string& filePath) {
    // #<ROW INDEX> <COL INDEX> <ITEM ID> <TOTAL STACK>
    ofstream file(filePath);
    if (file.is_open()) {
        bool firstEntry = true;
        for (int i = 0; i < 8; i++) { // 8 = BACKPACK ROWS
            for (int j = 0; j < 4; j++) { //4 = BACKPACK COLS -> gatau kenapa error pas pake ini makanya lgsg 4 aja
                shared_ptr<Item> item = get<0>(Game::getPlayer()->getInventory().getBackpack()[i][j]);
                if (item != nullptr) {
                    if (!firstEntry) {
                        file << "\n";
                    }
                    file << i << " " << j << " " << item->getId() << " "
                         << get<1>(Game::getPlayer()->getInventory().getBackpack()[i][j]);
                    firstEntry = false;
                }
            }
        }
        file.close();
    } else {
        cerr << "Failed to write file: " << filePath << endl;
    }
}

void SaveLoad::savePlayerConfig(const string& filePath) {
    // #nama level exp mastery gold type maxHealth healthRegen maxMana manaRegen attackDamage
    // #strength intelligence aglity
    // #numskillpath udah dipake <sp1> <sp2>
    ofstream file(filePath);
    if (file.is_open()) {
        shared_ptr<Character> player = Game::getPlayer();
        file << player->getName() << " " << player->getLevel() << " " << player->getExp() << " " << player->getMastery() << " " <<
        player->getGold() << " " << player->getType() << " " << player->getMaxHealth() << " " << player->getHealthRegen() << " " <<
        player->getMaxMana() << " " << player->getManaRegen() << " " << player->getAttackDamage() << "\n";
        
        file << player->getStrength() << " " << player->getIntelligence() << " " << player->getAgility() << "\n";
        
        int skillPathLearned1 = Game::getSkillsPathConfig()[player->getType()][0].numOfSkillLeft() - player->getSkillPaths(0).numOfSkillLeft();
        int skillPathLearned2 = Game::getSkillsPathConfig()[player->getType()][1].numOfSkillLeft() - player->getSkillPaths(1).numOfSkillLeft();
        file << skillPathLearned1 << " " << skillPathLearned2;

        file.close();
    } else {
        cerr << "Failed to write file: " << filePath << endl;
    }
}

void SaveLoad::saveEquipmentConfig(const string& filePath) {
    // #<itemName> <itemId - opt>
    // WEAPON WEP
    // ARMOR_HEAD 
    // ARMOR_BODY ABY
    // ARMOR_FOOT AFT
    // PENDANT PPP
    ofstream file(filePath);
    if (file.is_open()) {
        shared_ptr<Character> player = Game::getPlayer();
        file << "WEAPON";
        if (player->getInventory().getInfoEquipped()[0].first) {
            file << " " <<  player->getInventory().getInfoEquipped()[0].second << "\n";
        }
        file << "ARMOR_HEAD";
        if (player->getInventory().getInfoEquipped()[1].first) {
            file << " " <<  player->getInventory().getInfoEquipped()[1].second << "\n";
        }
        file << "ARMOR_BODY";
        if (player->getInventory().getInfoEquipped()[2].first) {
            file << " " <<  player->getInventory().getInfoEquipped()[2].second << "\n";
        }
        file << "ARMOR_FOOT";
        if (player->getInventory().getInfoEquipped()[3].first) {
            file << " " <<  player->getInventory().getInfoEquipped()[3].second << "\n";
        }
        file << "PENDANT";
        if (player->getInventory().getInfoEquipped()[4].first) {
            file << " " <<  player->getInventory().getInfoEquipped()[4].second;
        }
        file.close();
    } else {
        cerr << "Failed to write file: " << filePath << endl;
    }
}