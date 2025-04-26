#ifndef GAME_HPP
#define GAME_HPP

#include "Item.hpp"
#include "Character.hpp"
#include "Inventory.hpp"
#include "Skill.hpp"
#include "Mob.hpp"
#include <vector>
#include <map>
#include <variant>

struct ShopInfo {
    Rarity rarity;
    int price, stock;
};

struct ItemInfo {
    string name;
    ItemType type;
    Rarity rarity;
    int baseStat;
    vector<string> effectsName;
};

/* TO DO */
// 1. is mob bikin derived class nya sendiri?
// 2. destructor class game
// 3. change Skill to SkillInfo

class Game {

    friend class SaveLoad;

    private:
        // Game
        static map<string, Skill> skillsConfig; // key = name
        static map<string, ItemInfo> itemsConfig; // key = id, value = props
        static map<string, ShopInfo> shopConfig; // key = itemName

        // user
        // static Character* player;

    public:
        static void init();
        static void home();
        static void end();
        void startDungeon();
        static map<string, Skill> &getSkillsConfig();
        static map<string, ItemInfo> &getItemsConfig();
        static map<string, ShopInfo>  &getShopConfig();
};

#endif // GAME_HPP