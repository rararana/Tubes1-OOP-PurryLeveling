#include "Mob.hpp"
#include "Item.hpp"
#include "Factory.hpp"
#include "RandomGenerator.hpp"
#include "Game.hpp"
#include <tuple>
using namespace std;

#include <map>

// <mobName, damage, skill, skillChance>
vector<tuple<string, int, string, float>> basicMobData = {
    {"Slime", 3, "Acidic Corrosion", 0.2},
    {"Goblin", 2, "Sneaky Stab", 0.2},
    {"Skeleton", 3, "Bone Shard", 0.25},
    {"Orc", 2, "Brutal Strike", 0.15}
};

vector<tuple<string, int, string, float>> bossMobData = {
    {"Ogre", 5, "Pulverize", 0.3},
    {"DarkKnight", 4, "Soul Siphon", 0.35},
    {"DemonLord", 5, "Infernal Curse", 0.15},
    {"Lich", 4, "Withering Touch", 0.2},
};

Mob::Mob(string name, int healVal, int _level) 
    : Unit(name), healValue(healVal) {
    setLevel(_level);
    //skillChance.push_back(0.05);
    auto lootItem = Game::getMobLoot().find(name);
    if (lootItem != Game::getMobLoot().end()) {
        itemLoot = Factory::createItem(lootItem->second.first);
        lootChance = lootItem->second.second;
    }
}

Mob::~Mob() {}

int Mob::getHealValue() const {
    return healValue;
}

void Mob::attack(Unit& target) {
    if (!skills.empty() && skills[0] != nullptr && RandomGenerator::roll(skillChance[0])) { // skill heal
        useSkill(*skills[0], &target);
        cout << "Mob " << getName() << " used " << skills[0]->getSkillName() << '.' << endl;
    } else if (skills.size() > 1 && skills[1] != nullptr) {
        if (RandomGenerator::roll(skillChance[1])) {
            useSkill(*skills[1], &target);
            cout << "Mob " << getName() << " used " << skills[1]->getSkillName() << '.' << endl;
        } else {
            target.takeDamage(attackDamage);
            cout << "Mob " << getName() << " attacked " << target.getName() << " for " << attackDamage << " damage." << endl;
        }
    } else {
        target.takeDamage(attackDamage);
        cout << "Mob " << getName() << " attacked " << target.getName() << " for " << attackDamage << " damage." << endl;
    }
}

string Mob::getBaseSkill(){
    return "";
}

void BossMob::attack(Unit& target) {
    if (skills.size() < 3) {
        target.takeDamage(attackDamage);
        cout << "Mob " << getName() << " attacked " << target.getName()
             << " for " << attackDamage << " damage (fallback due to missing skills)." << endl;
        return;
    }

    if (skills[2] != nullptr && currentHealth < 0.2 * maxHealth) {
        useSkill(*skills[2], &target); // rage mob
        cout << "Mob " << getName() << " used " << skills[2]->getSkillName() << '.' << endl;
    } else if (skills[0] != nullptr && RandomGenerator::roll(skillChance[0])) {
        useSkill(*skills[0], &target);
        cout << "Mob " << getName() << " used " << skills[0]->getSkillName() << '.' << endl;
    } else if (skills[1] != nullptr && RandomGenerator::roll(skillChance[1])) {
        useSkill(*skills[1], &target);
        cout << "Mob " << getName() << " used " << skills[1]->getSkillName() << '.' << endl;
    } else {
        target.takeDamage(attackDamage);
        cout << "Mob " << getName() << " attacked " << target.getName()
             << " for " << attackDamage << " damage." << endl;
    }
}

shared_ptr<Item> Mob::dropLoot() {
    RandomGenerator rng;
    if (itemLoot != nullptr && rng.roll(lootChance)) {
        return itemLoot;
    }
    return nullptr;
}

BasicMob::BasicMob(int id, int _level, int scalingFactor) 
    : Mob(get<0>(basicMobData[id]), get<1>(basicMobData[id]), _level) {
    string& skill = get<2>(basicMobData[id]);
    setStrength(scalingFactor * (DEFAULT_STRENGTH + (3*_level)));
    setIntelligence(scalingFactor * (DEFAULT_INTELLIGENCE + (3*_level)));
    setAgility(scalingFactor * (DEFAULT_AGILITY + (3*_level)));
    setAttackDamage(DEFAULT_ATTACK_DAMAGE+2*(_level-1));
    addSkill(Game::getSkillsConfig()["Heal Mob"]);
    //cout << "Added skill: " << skill << endl;
    skillChance.push_back(0.05);
    //addSkill(Game::getSkillsConfig()[skill]);
    cout << "Added skill: " << skill << endl;
    skillChance.push_back(get<3>(basicMobData[id]));
}

BossMob::BossMob(int id, int _level, int scalingFactor) 
    : Mob(get<0>(bossMobData[id]), get<1>(bossMobData[id]), _level) {
    string& skill = get<2>(bossMobData[id]);
    setStrength(scalingFactor * (STRENGTH_BOSS + (3*_level)));
    setIntelligence(scalingFactor * (INTELLIGENCE_BOSS + (3*_level)));
    setAgility(scalingFactor * (AGILITY_BOSS + (3*_level)));
    setMaxHealth(MAX_HEALTH_BOSS);
    setMaxMana(MAX_MANA_BOSS);
    setAttackDamage(DAMAGE_BOSS+2*(_level-1));
    addSkill(Game::getSkillsConfig()["Heal Mob"]);
    skillChance.push_back(0.05);
    addSkill(Game::getSkillsConfig()[skill]);
    skillChance.push_back(get<3>(bossMobData[id]));
    addSkill(Game::getSkillsConfig()["Rage Mob"]); // rage mob always last, skills[2]
}

BossMob* BossMob::clone() const {
    return new BossMob(*this);
}
BasicMob* BasicMob::clone() const {
    return new BasicMob(*this);
}
