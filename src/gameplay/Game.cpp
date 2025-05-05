#include "Game.hpp"
#include "Item.hpp"
#include "SaveLoad.hpp"
#include "Character.hpp"
#include "Skill.hpp"
#include "Effect.hpp"
#include "Dungeon.hpp"
#include "Shop.hpp"
#include "Dungeon.hpp"

//INCLUDE EFFECT
#include "Wither.hpp"
#include "Leech.hpp"
#include "Empower.hpp"
#include "Devastate.hpp"
#include "Amplify.hpp"
#include "Speed.hpp"
#include "Burn.hpp"
#include "Daze.hpp"
#include "Weak.hpp"
#include "Poison.hpp"
#include "Wound.hpp"
#include "Bleed.hpp"
#include "Rage.hpp"
#include "Infuse.hpp"
#include "Brittle.hpp"
#include "Enchant.hpp"
#include "Drain.hpp"
#include "Strike.hpp"
#include "Defense.hpp"
#include "Heal.hpp"
#include "ManaRegen.hpp"
#include "Resist.hpp"
#include "Immunity.hpp"
#include "Reflect.hpp"

// INCLUDE CHARACTER TYPES
#include "Assassin.hpp"
#include "Berserker.hpp"
#include "Fighter.hpp"
#include "Mage.hpp"
#include "Necromancer.hpp"

#include "Styling.hpp"
#include "SaveLoad.hpp"

#include <iostream>
#include <string>
#include <limits>

map<string, Skill*> Game::skillsConfig; // key = name
map<string, Effect*> Game::effectsConfig; // key = name
map<string, ItemsConfig> Game::itemsConfig; // key = id, value = props
map<string, ShopConfig> Game::shopConfig; // key = itemName
map<string, pair<string, float>> Game::mobLoot; // <mobName, <idItem, chance>>
vector<tuple<int, int, string, int>> Game::backpackConfig; // <row, col, idItem, totStack>
map<string, pair<string, string>> Game::equipmentConfig; // <equipConfig, <idItem, rarity>>
map<string, vector<SkillPath>> Game::skillPathConfig; //<character type, vector<SkillPath>>
QuestManager Game::questManager;
map<int, SecretCodeConfig> Game::secretCodeStatus;

shared_ptr<Character> Game::player;
shared_ptr<Character> player = nullptr;

map<string, Skill*> &Game::getSkillsConfig() {
    return skillsConfig;
}
map<string, ItemsConfig> &Game::getItemsConfig() {
    return itemsConfig;
}
map<string, ShopConfig> Game::getShopConfig() {
    return shopConfig;
}

map<string, Effect*> &Game::getEffectsConfig() {
    return effectsConfig;
}

map<string, vector<SkillPath>> &Game::getSkillsPathConfig() {
    return skillPathConfig;
}

Effect* Game::getEffectsConfig(string& name) {
    return effectsConfig[name];
}

shared_ptr<Character> Game::getPlayer() {
    return player;
}

map<string, pair<string, float>> &Game::getMobLoot() {
    return mobLoot;
}

map<string, pair<string, string>>& Game::getEquipmentConfig() {
    return equipmentConfig;
}

vector<tuple<int, int, string, int>>& Game::getBackpackConfig() {
    return backpackConfig;
}

QuestManager& Game::getQuestManager() {
    return questManager;
}

map<int, SecretCodeConfig>& Game::getSecretCodeStatus() {
    return secretCodeStatus;
}

void Game::setSecretCodeStatus(const map<int, SecretCodeConfig>& status) {
    secretCodeStatus = status;
}

bool Game::canClaimSecretCode(int code) {
    auto it = secretCodeStatus.find(code);
    return it != secretCodeStatus.end() && !it->second.isClaimed();
}

void Game::claimSecretCode(int code) {
    auto it = secretCodeStatus.find(code);
    if (it != secretCodeStatus.end()) {
        it->second.setClaimed(true);
    } else {
        std::cerr << "Warning: Trying to claim unknown secret code " << code << std::endl;
    }
}

void Game::init() {
    configInit();

    cout << Styling::PicPerryHome;
    Styling::delay(5);
    cout << Styling::Home;
    Styling::delay(5);

    int choice;
    while (true) {
        try {
            cout << "Do you want to load state?\n 1. Load Game\n 2. New Game" << endl;
            cout << "Your choice (1/2): ";
            cin >> choice; cout << endl;

            if (choice == 1) {
                try {
                    SaveLoad::loadGame(1);
                    Shop::setupShopItems();
                    home();
                    break; // keluar dari while setelah berhasil
                } catch (exception& e) {
                    cout << "Failed to load game: " << e.what() << endl;
                }
            } else if (choice == 2) {
                // New Game
                try {
                    SaveLoad::loadGame(2);
                    Shop::setupShopItems();
                    bool valid = false;
                    while (!valid) {
                        cout << "Choose your character: " << endl;
                        cout << " 1. Fighter\n 2. Mage\n 3. Assassin\n 4. Necromancer\n 5. Berserker" << endl;
                        cout << "Your choice (number): ";
                        cin >> choice;
                        cout << "Enter your name: ";
                        string name;
                        cin >> name;

                        switch (choice) {
                            case 1:
                                player = make_shared<Fighter>(name);
                                valid = true;
                                break;
                            case 2:
                                player = make_shared<Mage>(name);
                                valid = true;
                                break;
                            case 3:
                                player = make_shared<Assassin>(name);
                                valid = true;
                                break;
                            case 4:
                                player = make_shared<Necromancer>(name);
                                valid = true;
                                break;
                            case 5:
                                player = make_shared<Berserker>(name);
                                valid = true;
                                break;
                            default:
                                cout << "Input must be between 1-5." << endl;
                                cin.clear();
                                cin.ignore(1000, '\n');
                        }
                    }
                    home();
                    break; // keluar dari while setelah sukses buat karakter
                } catch (exception& e) {
                    cout << "Failed to start new game: " << e.what() << endl;
                }
            } else {
                cout << "Input must be 1 or 2." << endl;
            }

            cin.clear();
            cin.ignore(1000, '\n');
        } catch (exception& e) {
            cout << "Unexpected error: " << e.what() << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}

void Game::home() {
    int choice;
    while (true) {
        bool check = true;
        vector<SkillPath*> stt = player->getSkillTree();
        for(int i = 0; i < (int)stt.size(); i++) {
            if(!stt[i]->getAdvancedSkills().empty() && stt[i] != nullptr) check = false;
        }
        if(check) player->removeBaseSkill(player->getBaseSkill());
        cout << Styling::MenuHeader;
        cout << " 1. Profile\n 2. Backpack\n 3. Explore Skill\n 4. Shop\n 5. Train in Dungeon\n 6. Quest\n 7. Cheat\n 8. Exit" << endl;
        cout << "Your choice (number): ";
        cin >> choice; cout << endl;
        switch (choice) {
            case 1:
                // Profile
                Styling::delay(1);
                cout << Styling::ProfileHeader;
                player->showProfile();
                break;
            case 2:
                // Backpack
                Styling::delay(1);
                cout << Styling::BackpackHeader;
                player->getInventory().printBackpack();
                player->getInventory().menuEquipment();
                break;
            case 3: {
                // Explore Skills
                bool first = true;
                vector<SkillPath*> st = player->getSkillTree();
                Styling::delay(1);
                cout << Styling::SkillTreeHeader;
                //for(size_t i = 0; i < st.size(); i++)
                player->showSkillPathTree();
                cout << "Your chosen path grants you: ";
                for(auto skill: player->getSkills()){
                    if(skill == nullptr) continue;
                    if(!first) cout << ", ";
                    cout << skill->getSkillName();
                    if(first) first = false;
                }
                cout << endl;
                cout << "Your current mastery: " << player->getMastery() << endl;
                cout << "What path do you want to choose?" << endl; 
                vector<int> validIndexes;
                int cnt = 1;
                bool none = true;
                for (size_t i = 0; i < st.size(); i++) {
                    auto tmp = st[i]->getAdvancedSkills();
                    if(tmp.empty()) continue;
                    none = false;
                    while(tmp.front() == nullptr) tmp.pop();
                    if (tmp.empty()) continue;

                    cout << cnt << ". Skill name: " << tmp.front()->getSkillName() << endl;
                    cout << "Mastery cost: " << tmp.front()->getMasteryCost() << endl;
                    cout << endl;

                    validIndexes.push_back(i);
                    cnt++;
                }
                if(none){
                    player->removeBaseSkill(player->getBaseSkill());
                    cout << "You have learned all skills in this Skill Path." << endl;
                    break;
                }
                cout << "Do you want to learn new skill? (type 0 to cancel): ";
                cin >> choice;

                if (choice <= 0 || choice > (int)validIndexes.size()) {
                    cout << "Input is invalid!" << endl;
                } else {
                    int skillPathIdx = validIndexes[choice - 1];
                    auto tmpQueue = st[skillPathIdx]->getAdvancedSkills();
                    if (tmpQueue.empty()) {
                        cout << "No advanced skills available for this path." << endl;
                    } else {
                        double cost = tmpQueue.front()->getMasteryCost();
                        if (player->getMastery() < cost) {
                            cout << "Your mastery is not sufficient to learn this skill." << endl;
                        } else {
                            player->learnSkillPath(skillPathIdx, false);
                            //if(none) player->removeBaseSkill(player->getBaseSkill());
                        }
                    }
                }
                    
                break;
            }
            case 4: 
                // Shop
                Styling::delay(1);
                cout << Styling::ShopHeader;
                Shop::openShopMenu();
                break;
            case 5: 
                // Train in Dungeon
                Styling::delay(1);
                cout << Styling::DungeonHeader;
                try {
                    Game::startDungeon();
                } catch (InvalidRank& e) {
                    cout << e.what() << endl;
                    cout << "Please select a valid rank." << endl;
                    cout << endl;
                    continue;
                } 
                break;
            case 6:
                cout << Styling::QuestHeader;
                QuestManager::showAllQuest();
                break;
            case 7: {
                cout << "Enter cheat code: ";
                string kodeCheat;
                cin >> kodeCheat;
                switch (stringToCheatCode(kodeCheat)) {
                    case CheatCode::FINISHDUNGEON:{
                        string rank;
                        cout << "What dungeon rank do you want to go to? ";
                        cin >> rank;
                        Dungeon d(rank);
                        Cheat::finishDungeon(&d);
                        break;
                    }
                    case CheatCode::FINISHQUEST:{
                        QuestManager::showAllQuest();
                        cout << "What quest do you want to finish? (Write the QuestId) ";
                        int id;
                        cin >> id;
                        Quest* quest = QuestManager::getQuestById(id);
                        Cheat::finishQuest(player, quest);
                        break;
                    }
                    case CheatCode::HESOYAM:
                        Cheat::hesoyam(player);
                        break;
                    case CheatCode::ADDGOLD:{
                        int gold;
                        while (true){
                            std::cout << "How much gold do you want to add? ";
                            if (std::cin >> gold && gold >= 0) {    
                                break;
                            }   
                            std::cout << "Input must be a positive whole number, and not too big, please!\n";

                            std::cin.clear();
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        }
                        Cheat::addGold(gold, player);
                        break;
                    }
                    case CheatCode::RESETEFFECTS:
                        Cheat::resetEffects(player);
                        break;
                    case CheatCode::GODMODE:
                        Cheat::godMode(player);
                        break;
                    case CheatCode::LEVELUP:{
                        int level;
                        while (true){
                            std::cout << "How many level do you want to add? ";
                            if (std::cin >> level && level >= 0)   {       
                                break;
                            }
                            std::cout << "Input must be a positive whole number, and not too big, please!\n";

                            std::cin.clear();
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        }
                        Cheat::levelUp(level, player);
                        break;
                    }
                    case CheatCode::UNLOCKSKILLPATH:{
                        Cheat::unlockSkillPath(player);
                        vector<SkillPath*> st = player->getSkillTree();
                        player->removeBaseSkill(player->getBaseSkill());
                        break;
                    }
                    default:
                        cout << "Cheat code doesn't exist." << endl;
                        continue;
                }
                //home();
                break;
            }
            case 8:
                Styling::delay(1);
                end();
                exit(0);
                break;
            
            case 135:
                if (Game::canClaimSecretCode(135)) {
                    Game::claimSecretCode(135);
                    cout << "Woww, you found a special code!\n";
                    cout << "Congratss!\n";
                    cout << "You got 135 exp!\n";
                    Game::player->addExp(135);
                    cout << "Your current gold :" << player->getGold() << endl;
                } else {
                    cout << "The code has already been claimed before. Please try to find another one!\n";
                    cout << "Good luck!\n";
                }
                break;
            case 2010:
                if (Game::canClaimSecretCode(2010)) {
                    Game::claimSecretCode(2010);
                    cout << "Woww, you found a special code!\n";
                    cout << "Congratss!\n";
                    cout << "You got 2010 gold!\n";
                    Game::player->addGold(2010);
                    cout << "Your current gold :" << player->getGold() << endl;
                } else {
                    cout << "The code has already been claimed before. Please try to find another one!\n";
                    cout << "Good luck!\n";
                }
                break;
            case 123:
                if (Game::canClaimSecretCode(123)) {
                    Game::claimSecretCode(123);
                    cout << "Woww, you found a special code!\n";
                    cout << "Congratulations!\n";
                    cout << "You got a special dungeon\n";
                    cout << "Enjoy!\n";
                    startDungeon("Special");                    
                } else {
                    cout << "The code has already been claimed before. Please try to find another one!\n";
                    cout << "Good luck!\n";
                }
                break;
            default:
                cout << "Input must between 1-8." << endl;
                cin.clear();
                cin.ignore(1000, '\n');
        }
        while (true) {
            cout << "Type 0 to back to Menu: ";
            int input;
            cin >> input;
        
            if (cin.fail()) {
                cout << "Invalid input. Please enter a number." << endl;
                cin.clear();                    // reset state
                cin.ignore(1000, '\n');         // buang sisa input
                continue;
            }
        
            if (input == 0) {
                break;
            } else {
                cout << "Invalid choice. Please enter 0 to return to Menu." << endl;
            }
        }
        Styling::delay(2);
    }
}

void Game::startDungeon(const string& rank) {
    Dungeon d(rank);
    int countChamber = 0;

    while (countChamber < d.getChamberNum() && !d.isFinished() && !d.getFled()) {
        if (!d.getChambers()[countChamber].getCleared()) {
            d.showStats(countChamber);
        }
        while (!d.getChambers()[countChamber].getCleared() && player->getCurrentHealth() > 0 && !d.getFled()) {

            bool actionDone = false;
            while (!actionDone && !d.getFled()) {
                player->setCurrentHealth(min (100, player->getCurrentHealth() + player->getHealthRegen()));
      
                cout << "YOUR TURN!!!" << endl;
                cout << "Choose action:" << endl
                     << "1) Attack " << endl
                     << "2) Use Item " << endl
                     << "3) Use Skill " << endl
                     << "4) Flee " << endl
                     << "5) Cheat" << endl
                     << "> ";
                int action;
                cin >> action;
                player->handleEffects();
                try {
                    d.handleAction(action, countChamber, &actionDone);
                    if (!d.getChambers()[countChamber].getCleared()){
                        d.showStats(countChamber);
                    }
                } catch (const OutOfRangeException& e) {
                    cout << "Invalid index! " << e.what() << endl;
                    continue;
                }
            }
            if (!d.getFled() && !d.getChambers()[countChamber].getCleared()) {
                d.mobsTurn(countChamber);
                d.showStats(countChamber);
            }
            d.getChambers()[countChamber].setCleared();
        }
        if (d.getChambers()[countChamber].checkIfCleared()) {
            cout << "You have cleared this chamber!" << endl;
            auto reward = d.getChambers()[countChamber].getReward();
            cout << "You got " << reward.first << " exp and " << reward.second << " gold!" << endl;
            if(countChamber < d.getChamberNum()-1){
                cout << "Now you're entering chamber " << countChamber + 2 << endl;
            }
            countChamber++;
        } else {
            break;
        }
    }
    d.finishDungeon();
}

void Game::startDungeon() {
    string rank;
    try {
        while (true) {
            cout << "Dungeon Rank: \n"
                << "E - Cost: 0 gold | Minimum level: 0\n"
                << "D - Cost: 0 gold | Minimum level: 10\n"
                << "C - Cost: 150 gold | Minimum level: 20\n"
                << "B - Cost: 300 gold | Minimum level: 25\n"
                << "A - Cost: 500 gold | Minimum level: 35\n"
                << "S - Cost: 1000 gold | Minimum level: 50\n"
                << "SPECIAL - Cost: 0 gold | Minimum level: 0\n";
            cout << "Select Dungeon Rank: (Type 0 to cancel) ";
            cin >> rank;
            if (rank == "0") {
                cout << "Cancelling..." << endl;
                return;
            }
            if (rank == "S" || rank == "s") {
                if (player->getLevel() < 50) {
                    cout << "You need to be at least level 50 to enter S rank dungeon." << endl;
                    continue;
                }
                if (player->getGold() < 1000) {
                    cout << "You need at least 1000 gold to enter S rank dungeon." << endl;
                    continue;
                }
            } else if (rank == "A" || rank == "a") {
                if (player->getLevel() < 35) {
                    cout << "You need to be at least level 35 to enter A rank dungeon." << endl;
                    continue;
                }
                if (player->getGold() < 500) {
                    cout << "You need at least 500 gold to enter A rank dungeon." << endl;
                    continue;
                }
            } else if (rank == "B" || rank == "b") {
                if (player->getLevel() < 25) {
                    cout << "You need to be at least level 25 to enter B rank dungeon." << endl;
                    continue;
                }
                if (player->getGold() < 300) {
                    cout << "You need at least 300 gold to enter B rank dungeon." << endl;
                    continue;
                }
            } else if (rank == "C" || rank == "c") {
                if (player->getLevel() < 20) {
                    cout << "You need to be at least level 20 to enter C rank dungeon." << endl;
                    continue;
                }
                if (player->getGold() < 150) {
                    cout << "You need at least 150 gold to enter C rank dungeon." << endl;
                    continue;
                }
            } else if (rank == "D" || rank == "d") {
                if (player->getLevel() < 10) {
                    cout << "You need to be at least level 10 to enter D rank dungeon." << endl;
                    continue;
                }
            } else if (rank == "E" || rank == "e" || rank == "SPECIAL" || rank == "special" || rank == "Special") {
            } else {
                throw InvalidRank(); 
            }
            break; 
        }
        cout << endl;
        player->addGold((-1) * Dungeon::getCost(rank)); // deduct gold cost
        startDungeon(rank); 
    } catch (const InvalidRank& e) {
        cout << "Invalid dungeon rank! " << e.what() << endl;
        cout << "Please try again with a valid dungeon rank." << endl;
    } catch (const exception& e) {
        cout << "An unexpected error occurred: " << e.what() << endl;
    }
}

void Game::end() {
    char choice;
    while (true) {
        cout << "Do you want to save the game? (y/n): ";
        cin >> choice;
        if (choice == 'y') {
            SaveLoad::saveGame();
            cout << "Game saved successfully!" << endl;
            break;
        }
        if (choice == 'n') {
            break;
        }
        cout << "Input must be either 'y' or 'n'." << endl;
        cin.ignore(1000, '\n');
    }
    cout << Styling::ExitHeader;
    Styling::delay(3);
    Styling::clearScreen();
    cout << Styling::PicPerryExit; 
}

void Game::cleanGame() {
    for (auto& effect : effectsConfig) {
        delete effect.second;
    }

    for (auto& skill : skillsConfig) {
        delete skill.second;
    }
}

void Game::configInit() {
    //SKILLS INITIALIZATION
    // Simpan skill menggunakan raw pointer
    skillsConfig["Slash"] = new Skill("Slash", 0, 0, 5);
    skillsConfig["Quick Slash"] = new Skill("Quick Slash", 0, 1, 5);
    skillsConfig["Power Strike"] = new Skill("Power Strike", 0, 3, 11);
    skillsConfig["Crushing Blow"] = new Skill("Crushing Blow", 0, 5, 15);
    skillsConfig["Fireball"] = new Skill("Fireball", 10, 0, 5);
    skillsConfig["Firestorm"] = new Skill("Firestorm", 35, 2, 10);
    skillsConfig["Exploding Fireball"] = new Skill("Exploding Fireball", 15, 1, 7);
    skillsConfig["Ember Shackles"] = new Skill("Ember Shackles", 20, 3, 9);
    skillsConfig["Stab"] = new Skill("Stab", 0, 0, 5);
    skillsConfig["Poisoned Blade"] = new Skill("Poisoned Blade", 0, 1, 6);
    skillsConfig["Lingering Venom"] = new Skill("Lingering Venom", 0, 4, 10);
    skillsConfig["Hemorrhage"] = new Skill("Hemorrhage", 0, 2, 9);
    skillsConfig["Profane Touch"] = new Skill("Profane Touch", 10, 0, 3);
    skillsConfig["Nerve Hex"] = new Skill("Nerve Hex", 15, 2, 0);
    skillsConfig["Overload Pulse"] = new Skill("Overload Pulse", 15, 3, 6);
    skillsConfig["Blood Surge"] = new Skill("Blood Surge", 15, 3, 6);
    skillsConfig["Heavy Swing"] = new Skill("Heavy Swing", 0, 0, 5);
    skillsConfig["Axe Slam"] = new Skill("Axe Slam", 0, 2, 8);
    skillsConfig["Earth Break"] = new Skill("Earth Break", 0, 4, 11);
    skillsConfig["Groundbreaker"] = new Skill("Groundbreaker", 0, 3, 9);

    // MOB SKILLS
    skillsConfig["Acidic Corrosion"] = new Skill("Acidic Corrosion", 0, 0, 7);
    skillsConfig["Sneaky Stab"] = new Skill("Sneaky Stab", 0, 0, 5);
    skillsConfig["Bone Shard"] = new Skill("Bone Shard", 0, 0, 6);
    skillsConfig["Brutal Strike"] = new Skill("Brutal Strike", 0, 0, 8);
    skillsConfig["Pulverize"] = new Skill("Pulverize", 0, 0, 12);
    skillsConfig["Soul Siphon"] = new Skill("Soul Siphon", 0, 0, 10);
    skillsConfig["Infernal Curse"] = new Skill("Infernal Curse", 0, 0, 9);
    skillsConfig["Withering Touch"] = new Skill("Withering Touch", 0, 0, 10);
    skillsConfig["Heal Mob"] = new Skill("Heal Mob", 0, 0, 0);
    skillsConfig["Rage Mob"] = new Skill("Rage Mob", 0, 0, 0);

    // Add effects (using raw pointers for effects)
    skillsConfig["Quick Slash"]->addEffect(new Speed(), 0.7);
    skillsConfig["Firestorm"]->addEffect(new Burn(), 0.5);
    skillsConfig["Exploding Fireball"]->addEffect(new Burn(), 0.2);
    skillsConfig["Poisoned Blade"]->addEffect(new Poison(), 0.3);
    skillsConfig["Lingering Venom"]->addEffect(new Wound(), 0.6);
    skillsConfig["Hemorrhage"]->addEffect(new Bleed(), 0.3);
    skillsConfig["Profane Touch"]->addEffect(new Bleed(), 0.5);
    skillsConfig["Nerve Hex"]->addEffect(new Weak(), 1);
    skillsConfig["Earth Break"]->addEffect(new Daze(), 0.2);
    skillsConfig["Groundbreaker"]->addEffect(new Daze(), 0.3);

    // MOB EFFECTS
    skillsConfig["Acidic Corrosion"]->addEffect(new Infuse(), 1);
    skillsConfig["Sneaky Stab"]->addEffect(new Immunity(), 1);
    skillsConfig["Sneaky Stab"]->addEffect(new Strike(), 1);
    skillsConfig["Bone Shard"]->addEffect(new Brittle(), 1);
    skillsConfig["Brutal Strike"]->addEffect(new Empower(), 1);
    skillsConfig["Brutal Strike"]->addEffect(new Immunity(), 0.5);
    skillsConfig["Pulverize"]->addEffect(new Devastate(), 1);
    skillsConfig["Pulverize"]->addEffect(new Immunity(), 0.9);
    skillsConfig["Soul Siphon"]->addEffect(new Amplify(), 1);
    skillsConfig["Soul Siphon"]->addEffect(new Leech(), 0.8);
    skillsConfig["Soul Siphon"]->addEffect(new Leech(), 0.8);
    skillsConfig["Infernal Curse"]->addEffect(new Wither(), 1);
    skillsConfig["Withering Touch"]->addEffect(new Enchant(), 1);
    skillsConfig["Withering Touch"]->addEffect(new Drain(), 1);
    skillsConfig["Heal Mob"]->addEffect(new Heal(), 1);
    skillsConfig["Rage Mob"]->addEffect(new Rage(), 1);


    // EFFECT INITIALIZATION
    effectsConfig.insert({"Amplify", new Amplify()});
    effectsConfig.insert({"Bleed", new Bleed()});
    effectsConfig.insert({"Burn", new Burn()});
    effectsConfig.insert({"Daze", new Daze()});
    effectsConfig.insert({"Defense", new Defense()});
    effectsConfig.insert({"Devastate", new Devastate()});
    effectsConfig.insert({"Drain", new Drain()});
    effectsConfig.insert({"Empower", new Empower()});
    effectsConfig.insert({"Enchant", new Enchant()});
    effectsConfig.insert({"Heal", new Heal()});
    effectsConfig.insert({"Immunity", new Immunity()});
    effectsConfig.insert({"Infuse", new Infuse()});
    effectsConfig.insert({"ManaRegen", new ManaRegen()});
    effectsConfig.insert({"Poison", new Poison()});
    effectsConfig.insert({"Rage", new Rage()});
    effectsConfig.insert({"Reflect", new Reflect()});
    effectsConfig.insert({"Resist", new Resist()});
    effectsConfig.insert({"Speed", new Speed()});
    effectsConfig.insert({"Strike", new Strike()});
    effectsConfig.insert({"Weak", new Weak()});
    effectsConfig.insert({"Wither", new Wither()});
    effectsConfig.insert({"Wound", new Wound()});

    // SKILL PATH INITIALIZATION
    skillPathConfig["Fighter"].push_back(SkillPath("Sword Mastery 1", "Slash"));
    skillPathConfig["Fighter"].at(0).addToSkillPath(Game::skillsConfig["Quick Slash"]);
    skillPathConfig["Fighter"].push_back(SkillPath("Sword Mastery 2", "Slash"));
    skillPathConfig["Fighter"].at(1).addToSkillPath(Game::skillsConfig["Power Strike"]);
    skillPathConfig["Fighter"].at(1).addToSkillPath(Game::skillsConfig["Crushing Blow"]);

    skillPathConfig["Mage"].push_back(SkillPath("Fire Magic 1", "Fireball"));
    skillPathConfig["Mage"].at(0).addToSkillPath(Game::skillsConfig["Firestorm"]);
    skillPathConfig["Mage"].push_back(SkillPath("Fire Magic 2", "Fireball"));
    skillPathConfig["Mage"].at(1).addToSkillPath(Game::skillsConfig["Exploding Fireball"]);
    skillPathConfig["Mage"].at(1).addToSkillPath(Game::skillsConfig["Ember Shackles"]);

    skillPathConfig["Assassin"].push_back(SkillPath("Lethal Arts 1", "Stab"));
    skillPathConfig["Assassin"].at(0).addToSkillPath(Game::skillsConfig["Hemorrhage"]);
    skillPathConfig["Assassin"].push_back(SkillPath("Lethal Arts 2", "Stab"));
    skillPathConfig["Assassin"].at(1).addToSkillPath(Game::skillsConfig["Poisoned Blade"]);
    skillPathConfig["Assassin"].at(1).addToSkillPath(Game::skillsConfig["Lingering Venom"]);

    skillPathConfig["Necromancer"].push_back(SkillPath("Dark Rituals 1", "Profone Touch"));
    skillPathConfig["Necromancer"].at(0).addToSkillPath(Game::skillsConfig["Blood Surge"]);
    skillPathConfig["Necromancer"].push_back(SkillPath("Dark Rituals 2", "Profone Touch"));
    skillPathConfig["Necromancer"].at(1).addToSkillPath(Game::skillsConfig["Nerve Hex"]);
    skillPathConfig["Necromancer"].at(1).addToSkillPath(Game::skillsConfig["Overload Pulse"]);

    skillPathConfig["Berserker"].push_back(SkillPath("Brutal Weaponry 1", "Heavy Swing"));
    skillPathConfig["Berserker"].at(0).addToSkillPath(Game::skillsConfig["Axe Slam"]);
    skillPathConfig["Berserker"].push_back(SkillPath("Brutal Weaponry 2", "Heavy Swing"));
    skillPathConfig["Berserker"].at(1).addToSkillPath(Game::skillsConfig["Earth Break"]);
    skillPathConfig["Berserker"].at(1).addToSkillPath(Game::skillsConfig["Groundbreaker"]);

    cout << "Config initialized!" << endl;
}