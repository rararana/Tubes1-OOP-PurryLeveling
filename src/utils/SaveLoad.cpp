#include "SaveLoad.hpp"
#include "Game.hpp"
#include "Factory.hpp"
#include "SaveLoadException.hpp"
#include "Item.hpp"
#include "Inventory.hpp"
#include "Shop.hpp"
#include "Styling.hpp"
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
        string folder;
        // input folder path
        if (type == 1){
            cout << "Input folder config (folder name only): ";
            cin >> folder;
            cout << endl;
        }
        folderPath = "./data/" + folder;

        // validate folder path
        if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
            throw FolderPathInvalid();
        }
        
        // load each file
        loadItemsConfig(folderPath + "/item.txt");
        loadShopConfig(folderPath + "/shop.txt");
        loadMobLootConfig(folderPath + "/mobloot.txt");
        loadQuestConfig(folderPath + "/quest.txt");
        loadSecretCodeConfig(folderPath + "/secretcode.txt");

        if (type == 1) {
            loadBackpackConfig(folderPath + "/backpack.txt");
            loadEquipmentConfig(folderPath + "/equipment.txt");
            loadPlayerConfig(folderPath + "/player.txt");
        }

        cout << "Load success!" << endl;

        Styling::delay(3);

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

        // debug
        cout << "\nLoad Item Success!" << endl;
        for (auto& item : Game::getItemsConfig()) {
            cout << item.first << " - " << item.second.getName() << endl;
        }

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

        cout << "\nLoad Shop Success!" << endl;
        for (auto& item : Game::getShopConfig()) {
            cout << item.second.getItemName() << endl;
        }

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

        cout << "\nLoad Mob Loot Success!" << endl;
        for (auto& mob : Game::getMobLoot()) {
            cout << mob.first << " - " << mob.second.first  << endl;
        }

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

        cout << "\nLoad Backpack Success!" << endl;
        for (auto& item : Game::getBackpackConfig()) {
            cout << get<2>(item) << " - " << get<3>(item) << endl;
        }

    } else {
        throw FailedOpenFile(filePath);
    }
}

void SaveLoad::loadEquipmentConfig(const string& filePath) {
    ifstream file(filePath);
    if (file.is_open()) {
        string line, equipType, itemId, rarity;

        while (getline(file, line)) {
            istringstream iss(line);
            itemId = "";
            rarity = "";
            iss >> equipType >> itemId >> rarity;

            Game::equipmentConfig.insert({equipType, {itemId, rarity}});
        }
        file.close();

        cout << "\nLoad Equipment Success!" << endl;
        for (auto& item : Game::getEquipmentConfig()) {
            cout << item.first << " - " << item.second.first << " - " << item.second.second << endl;
        }
        cout << endl;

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
            Game::player->learnSkillPath(0, false);
        }

        for (int i = 0; i < skillPathLearned2; i++){
            Game::player->learnSkillPath(1, false);
        }

        for (const auto& entry : Game::getBackpackConfig()) {
            int row = get<0>(entry);
            int col = get<1>(entry);
            const string& idItem = get<2>(entry);

            int totStack = get<3>(entry);
            shared_ptr<Item> item = Factory::createItem(idItem);

            Game::player->getInventory().insertItemAt(item, totStack, row, col);
        }

        // setup equipment: w - ah - ab - af - 
        for (auto& equipment : Game::getEquipmentConfig()) {
            if (!equipment.second.first.empty() && !equipment.second.second.empty()) {
                shared_ptr<Item> equip = Factory::createItem(equipment.second.first);
                equip->setRarity(convertRarity(equipment.second.second[0]));
                if (equipment.first == "ARMOR_HEAD") {
                    shared_ptr<Armor> weapon = dynamic_pointer_cast<Armor>(equip);
                    weapon->setArmorType("Head");
                    Game::player->getInventory().setArmorHead(weapon);
                } else  if (equipment.first == "ARMOR_BODY") {
                    shared_ptr<Armor> weapon = dynamic_pointer_cast<Armor>(equip);
                    weapon->setArmorType("Body");
                    Game::player->getInventory().setArmorBody(weapon);
                } else  if (equipment.first == "ARMOR_FOOT") {
                    shared_ptr<Armor> weapon = dynamic_pointer_cast<Armor>(equip);
                    weapon->setArmorType("Foot");
                    Game::player->getInventory().setArmorFoot(weapon);
                } else if (equipment.first == "WEAPON") {
                    shared_ptr<Weapon> weapon = dynamic_pointer_cast<Weapon>(equip);
                    Game::player->getInventory().setWeapon(weapon);
                } else if (equipment.first == "PENDANT") {
                    shared_ptr<Pendant> weapon = dynamic_pointer_cast<Pendant>(equip);
                    Game::player->getInventory().setPendant(weapon);
                }
                Game::player->addEquipment(equip);
            }
        }

        file.close();
        cout << "Load Player Success!" << endl;

    } else {
        throw FailedOpenFile(filePath);
 
   }
}

#include <iomanip>   // std::quoted

void SaveLoad::loadQuestConfig(const std::string& filePath)
{
    std::ifstream file(filePath);
    if (!file) throw FailedOpenFile(filePath);

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);

        int  id, objectiveCount, targetCount, rewardExp, rewardGold, completedInt;
        char type;
        std::string description, objective;

        // read the quoted description with std::quoted(...) –
        // it removes the surrounding " ... " for you
        iss >> id >> std::quoted(description)
            >> type >> objective
            >> objectiveCount >> targetCount
            >> rewardExp >> rewardGold >> completedInt;

        // validate the category *before* storing it
        if (type != 'D' && type != 'M' && type != 'I') {
            std::cerr << "Quest " << id << " ignored – unknown type '" << type << "'\n";
            continue;
        }

        Quest q(id, description, type,
                objective, objectiveCount, targetCount,
                {rewardExp, rewardGold}, completedInt == 1);
        Game::getQuestManager().addQuest(q);
    }
}


void SaveLoad::saveQuestConfig(const string& filePath) {
    std::ofstream file(filePath);
    if (file.is_open()) {
        const auto& d = QuestManager::getDungeonQuests();
        const auto& m = QuestManager::getMobQuests();
        const auto& i = QuestManager::getItemQuests();
    
        std::vector<Quest> allQuests;
        allQuests.reserve(d.size() + m.size() + i.size());   // 1× alokasi
    
        allQuests.insert(allQuests.end(), d.begin(), d.end());
        allQuests.insert(allQuests.end(), m.begin(), m.end());
        allQuests.insert(allQuests.end(), i.begin(), i.end());        
        for (size_t i = 0; i < allQuests.size(); ++i) {
            const Quest& q = allQuests[i];
            file << q.getId() << " " << q.getDescription() << " " << q.getType() << " "
                 << q.getObjective() << " " << q.getObjectiveCount() << " " << q.getTargetCount() << " "
                 << q.getReward().first << " " << q.getReward().second << " " << (q.isCompleted() ? 1 : 0);
            if (i != allQuests.size() - 1) file << "\n";
        }
        file.close();
    } else {
        std::cerr << "Failed to write quest file: " << filePath << std::endl;
    }
}

void SaveLoad::loadSecretCodeConfig(const string& filePath) {
    ifstream file(filePath);
    if (file.is_open()) {
        map<int, SecretCodeConfig> loadedMap;
        int code;
        int claimed;
        while (file >> code >> claimed) {
            loadedMap[code] = SecretCodeConfig(code, claimed == 1);  // Membuat objek SecretCodeConfig
        }
        file.close();
        Game::setSecretCodeStatus(loadedMap);  // Memanggil Game::setSecretCodeStatus yang baru
    } else {
        cerr << "Failed to open file: " << filePath << endl;
    }
}

void SaveLoad::saveGame() {
    try {
        string folder;
        while(true){
            cout << "Input your folder name (folder name only): ";
            cin >> folder;
            string folderPath = "./data/" + folder;
            // validate folder path
            if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
                std::cerr << "Folder path is invalid." << std::endl;
            } else {
                break;
            }
        }

        // save state file
        saveItemsConfig(folderPath + "/item.txt");
        saveShopConfig(folderPath + "/shop.txt");
        saveMobLootConfig(folderPath + "/mobloot.txt");
        saveBackpackConfig(folderPath + "/backpack.txt");
        saveEquipmentConfig(folderPath + "/equipment.txt");
        savePlayerConfig(folderPath + "/player.txt");
        saveQuestConfig(folderPath + "/quest.txt");
        saveSecretCodeConfig("data/config/secretcode.txt");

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
            convertRaritytoString(item.second.getRarity()) << " " << item.second.getBaseStat() << " ";
            for (auto& effect : item.second.getEffectName()) {
                file << effect << " ";
            }
            count++;
            if (count != size) file << "\n";
        }
        file.close();
    } else {
        cerr << "Failed to write file: " << filePath << endl;
    }
}

void SaveLoad::saveShopConfig(const string& filePath) {
    //#<Item Name> <Item Rarity> <Base Price> <Stock>
    ofstream file(filePath);
    if (file.is_open()) {
        auto items = Game::getShopConfig();
        string name;
        int count = 0;
        int size = items.size();
        for (auto& item : items) {
            name = item.second.getItemName();
            file << name << " " << convertRaritytoString(item.second.getRarity()) << " " <<
            item.second.getBasePrice() << " " << Shop::getShopItemsStock(name);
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
        if (get<0>(player->getInventory().getInfoEquipped()[0])) {
            file << " " <<  get<1>(player->getInventory().getInfoEquipped()[0]) << " " << get<2>(player->getInventory().getInfoEquipped()[0]);
        }
        file << "\n";
        file << "ARMOR_HEAD";
        if (get<0>(player->getInventory().getInfoEquipped()[1])) {
            file << " " <<  get<1>(player->getInventory().getInfoEquipped()[1]) << " " << get<2>(player->getInventory().getInfoEquipped()[1]);
        }
        file << "\n";
        file << "ARMOR_BODY";
        if (get<0>(player->getInventory().getInfoEquipped()[2])) {
            file << " " <<  get<1>(player->getInventory().getInfoEquipped()[2]) << " " << get<2>(player->getInventory().getInfoEquipped()[2]);
        }
        file << "\n";
        file << "ARMOR_FOOT";
        if (get<0>(player->getInventory().getInfoEquipped()[3])) {
            file << " " <<  get<1>(player->getInventory().getInfoEquipped()[3]) << " " << get<2>(player->getInventory().getInfoEquipped()[3]);
        }
        file << "\n";
        file << "PENDANT";
        if (get<0>(player->getInventory().getInfoEquipped()[4])) {
            file << " " <<  get<1>(player->getInventory().getInfoEquipped()[4]) << " " << get<2>(player->getInventory().getInfoEquipped()[4]);
        }
        file.close();
    } else {
        cerr << "Failed to write file: " << filePath << endl;
    }
}

void SaveLoad::saveSecretCodeConfig(const string& filePath) {
    ofstream file(filePath);
    if (file.is_open()) {
        const auto& statusMap = Game::getSecretCodeStatus();
        for (const auto& [code, config] : statusMap) {
            file << code << " " << (config.isClaimed() ? "1" : "0") << "\n";
        }
        file.close();
    } else {
        cerr << "Failed to write file: " << filePath << endl;
    }
}

void SaveLoad::setSecretCodeStatus(const std::map<int, SecretCodeConfig>& newStatus) {
    Game::getSecretCodeStatus() = newStatus;
}
