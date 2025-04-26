#ifndef MOB_HPP
#define MOB_HPP

#include <string>
#include "Unit.hpp"
#include "Skill.hpp"
#include "Item.hpp"

using namespace std;

#define MAX_HEALTH_BOSS 200
#define MAX_MANA_BOSS 150
#define DAMAGE_BOSS 10
#define STRENGTH_BOSS 7
#define INTELLIGENCE_BOSS 7
#define AGILITY_BOSS 7

/* TO DO */

class BasicMob : public Unit {
    private:
        const int healValue;
        shared_ptr<Item> itemLoot = nullptr;
        float lootChance = 0.0;

    public:
        BasicMob(int id, int level, int scalingFactor);
        shared_ptr<Item> dropLoot();
};

class BossMob : public Unit {
    private:
        const int healValue;
        shared_ptr<Item> itemLoot = nullptr;
        float lootChance = 0.0;

    public:
        BossMob(int id, int level, int scalingFactor);
        shared_ptr<Item> dropLoot();
};

#endif // MOB_HPP