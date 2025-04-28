#ifndef GAME_HPP
#define GAME_HPP

#include "Item.hpp"
#include "Character.hpp"
#include "Inventory.hpp"
#include "Skill.hpp"
#include "Mob.hpp"
#include "Config.hpp"
#include "SkillPath.hpp"
#include <vector>
#include <map>
#include <variant>

/* TO DO */
// 1. destructor class game

static shared_ptr<Character> createCharacter(string& name) {
    if (name == "Assassin")     return shared_ptr<Assassin>();
    if (name == "Berserker")    return shared_ptr<Berserker>();
    if (name == "Fighter")      return shared_ptr<Fighter>();
    if (name == "Mage")         return shared_ptr<Mage>();
    if (name == "Necromancer")  return shared_ptr<Necromancer>();
    return nullptr;
}

class Game {

    friend class SaveLoad;

    private:
        // Game
        static map<string, Skill> skillsConfig; // key = name
        static map<string, ItemsConfig> itemsConfig; // key = id, value = props
        static map<string, ShopConfig> shopConfig; // key = itemName
        static map<string, pair<string, float>> mobLoot; // <mobName, <item id, chanceLoot>>
        static map<string, Effect*> effectsConfig; // key = name
        static vector<tuple<int, int, string, int>> backpackConfig;
        static map<string, string> equipmentConfig;
        static map<string, vector<SkillPath>> skillPathConfig;

        // user
        static shared_ptr<Character> player;

    public:
        static void init();
        static void home();
        static void end();
        void startDungeon();
        static shared_ptr<Character> getPlayer();
        static map<string, Skill> &getSkillsConfig();
        static map<string, ItemsConfig> &getItemsConfig();
        static map<string, ShopConfig>  &getShopConfig();
        static map<string, pair<string, float>> &getMobLoot();
        static map<string, Effect*> &getEffectsConfig();
        static Effect* &getEffectsConfig(string& name);
        static map<string, vector<SkillPath>> &getSkillsPathConfig();
        static map<string, string>& getEquipmentConfig();
        static vector<tuple<int, int, string, int>>& getBackpackConfig();

        // TO DO: move to factory
        static unique_ptr<Effect> cloneEffect(const Effect* name);
};

#endif // GAME_HPP