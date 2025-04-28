#include "Mob.hpp"
#include "Item.hpp"
#include "RandomGenerator.hpp"
#include <tuple>
using namespace std;

#include <map>

vector<tuple<string, int, string>> basicMobData = {
    {"Slime", 3, "AcidicCorrosion"},
    {"Goblin", 2, "SneakyStab"},
    {"Skeleton", 3, "BoneShard"},
    {"Orc", 2, "BrutalStrike"}
};

vector<tuple<string, int, string>> bossMobData = {
    {"Ogre", 5, "Pulverize"},
    {"DarkKnight", 4, "SoulSiphon"},
    {"DemonLord", 5, "InfernalCurse"},
    {"Lich", 4, "WitheringTouch"},
};

map<string, Skill> skillData; // dari Game
map<string, pair<string, float>> mobLoot; // dari Game <mobName, <idItem, chance>>

BasicMob::BasicMob(int id, int _level, int scalingFactor) 
    : Unit(get<0>(basicMobData[id])), healValue(get<1>(basicMobData[id])) {
    string name = get<0>(basicMobData[id]);
    setLevel(_level);
    setStrength(scalingFactor * (DEFAULT_STRENGTH + (3*_level)));
    setIntelligence(scalingFactor * (DEFAULT_INTELLIGENCE + (3*_level)));
    setAgility(scalingFactor * (DEFAULT_AGILITY + (3*_level)));
    addSkill(skillData["HealMob"]);
    addSkill(skillData[name]);

    auto lootItem = mobLoot.find(name);
    if (lootItem != mobLoot.end()) {
        itemLoot = Item::createItem(lootItem->second.first);
        lootChance = lootItem->second.second;
    }
}

shared_ptr<Item> BasicMob::dropLoot() {
    RandomGenerator rng;
    if (itemLoot != nullptr && rng.roll(lootChance)) {
        return itemLoot;
    }
    return nullptr;
}

BossMob::BossMob(int id, int _level, int scalingFactor) 
    : Unit(get<0>(bossMobData[id])), healValue(get<1>(bossMobData[id])) {
    string name = get<0>(basicMobData[id]);
    setLevel(_level);
    setStrength(scalingFactor * (STRENGTH_BOSS + (3*_level)));
    setIntelligence(scalingFactor * (INTELLIGENCE_BOSS + (3*_level)));
    setAgility(scalingFactor * (AGILITY_BOSS + (3*_level)));
    setMaxHealth(MAX_HEALTH_BOSS);
    setMaxMana(MAX_MANA_BOSS);
    setAttackDamage(DAMAGE_BOSS);
    addSkill(skillData["HealMob"]);
    addSkill(skillData["RageMob"]);
    addSkill(skillData[name]);

    auto lootItem = mobLoot.find(name);
    if (lootItem != mobLoot.end()) {
        itemLoot = Item::createItem(lootItem->first);
        lootChance = lootItem->second.second;
    }
}

shared_ptr<Item> BossMob::dropLoot() {
    RandomGenerator rng;
    if (itemLoot != nullptr && rng.roll(lootChance)) {
        return itemLoot;
    }
    return nullptr;
}
