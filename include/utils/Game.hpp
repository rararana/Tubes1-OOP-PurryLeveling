#ifndef GAME_HPP
#define GAME_HPP

#include "Item.hpp"
#include "Character.hpp"
#include "Inventory.hpp"
#include "Skill.hpp"
#include "Mob.hpp"
#include "Config.hpp"
#include <vector>
#include <map>
#include <variant>

/* TO DO */
// 1. is mob bikin derived class nya sendiri?
// 2. destructor class game
// 3. change Skill to SkillInfo

class Game {

    friend class SaveLoad;

    private:
        // Game
        static map<string, Skill> skillsConfig; // key = name
        static map<string, ItemsConfig> itemsConfig; // key = id, value = props
        static map<string, ShopConfig> shopConfig; // key = itemName
        static map<string, pair<string, float>> mobLoot;

        // user
        // static Character* player;

    public:
        static void init();
        static void home();
        static void end();
        void startDungeon();
        static map<string, Skill> &getSkillsConfig();
        static map<string, ItemsConfig> &getItemsConfig();
        static map<string, ShopConfig>  &getShopConfig();
        static map<string, pair<string, float>> &getMobLoot();
};

#endif // GAME_HPP