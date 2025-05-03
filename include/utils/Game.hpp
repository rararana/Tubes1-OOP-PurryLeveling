#ifndef GAME_HPP
#define GAME_HPP

#include "Item.hpp"
#include "Character.hpp"
#include "Inventory.hpp"
#include "Skill.hpp"
#include "Mob.hpp"
#include "Config.hpp"
#include "SkillPath.hpp"
#include "Quest.hpp"
#include "Cheat.hpp"
#include "Exception.hpp"
#include <vector>
#include <map>
#include <variant>
#include <utility>

#pragma once

/* TO DO */
// 1. destructor class game

class Game {

    friend class SaveLoad;

    private:
        // Game
        static map<string, Skill*> skillsConfig; // key = name
        static map<string, ItemsConfig> itemsConfig; // key = id, value = props
        static map<string, ShopConfig> shopConfig; // key = itemName
        static map<string, pair<string, float>> mobLoot; // <mobName, <item id, chanceLoot>>
        static map<string, Effect*> effectsConfig; // key = name
        static vector<tuple<int, int, string, int>> backpackConfig;
        static map<string, pair<string, string>> equipmentConfig;
        static map<string, vector<SkillPath>> skillPathConfig;
        static QuestManager questManager;
        static map<int, SecretCodeConfig> secretCodeStatus; // key = kode, SecretCodeConfig

        // user
        static shared_ptr<Character> player;

    public:
        // ~Game();
        static void init();
        static void home();
        static void end();
        static void startDungeon();
        static void startDungeon(const string& rank);
        static shared_ptr<Character> getPlayer();
        static map<string, Skill*> &getSkillsConfig();
        static map<string, ItemsConfig> &getItemsConfig();
        static map<string, ShopConfig>  getShopConfig();
        static map<string, pair<string, float>> &getMobLoot();
        static map<string, Effect*> &getEffectsConfig();
        static Effect* getEffectsConfig(string& name);
        static map<string, vector<SkillPath>> &getSkillsPathConfig();
        static map<string, pair<string, string>>& getEquipmentConfig();
        static vector<tuple<int, int, string, int>>& getBackpackConfig();
        static QuestManager& getQuestManager();
        // static map<int, bool>& getSecretCodeStatus();
        static map<int, SecretCodeConfig>& getSecretCodeStatus();
        static void setSecretCodeStatus(const map<int, SecretCodeConfig>& status);      static void configInit();
        static void cleanGame();

        static bool canClaimSecretCode(int code);
        static void claimSecretCode(int code);
};

#endif // GAME_HPP