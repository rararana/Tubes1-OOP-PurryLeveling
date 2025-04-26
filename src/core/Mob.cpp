#include "Mob.hpp"
using namespace std;

#include <map>

map<string, pair<int, string>> basicMobData = {
    {"Slime", {3, "AcidicCorrosion"}},
    {"Goblin", {2, "SneakyStab"}},
    {"Skeleton", {3, "BoneShard"}},
    {"Orc", {2, "BrutalStrike"}}
};

map<string, pair<int, string>> bossMobData = {
    {"Ogre", {5, "Pulverize"}},
    {"DarkKnight", {4, "SoulSiphon"}},
    {"DemonLord", {5, "InfernalCurse"}},
    {"Lich", {4, "WitheringTouch"}},
};

map<string, Skill> skillData; // dipanggil dari Game

BasicMob::BasicMob(string _name, int _level, int scalingFactor) 
    : Unit(_name), healValue(basicMobData[_name].first) {
    setLevel(_level);
    setStrength(scalingFactor * (DEFAULT_STRENGTH + (3*_level)));
    setIntelligence(scalingFactor * (DEFAULT_INTELLIGENCE + (3*_level)));
    setAgility(scalingFactor * (DEFAULT_AGILITY + (3*_level)));
    addSkill(skillData["HealMob"]);
    addSkill(skillData[basicMobData[_name].second]);
}

BossMob::BossMob(string _name, int _level, int scalingFactor) 
    : Unit(_name), healValue(bossMobData[_name].first) {
    setLevel(_level);
    setStrength(scalingFactor * (STRENGTH_BOSS + (3*_level)));
    setIntelligence(scalingFactor * (INTELLIGENCE_BOSS + (3*_level)));
    setAgility(scalingFactor * (AGILITY_BOSS + (3*_level)));
    setMaxHealth(MAX_HEALTH_BOSS);
    setMaxMana(MAX_MANA_BOSS);
    setAttackDamage(DAMAGE_BOSS);
    addSkill(skillData["HealMob"]);
    addSkill(skillData["RageMob"]);
    addSkill(skillData[bossMobData[_name].second]);
}