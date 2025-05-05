#ifndef MOB_HPP
#define MOB_HPP

#pragma once

#include <string>
#include "Unit.hpp"
#include "Skill.hpp"
#include "Item.hpp"

class Factory;

using namespace std;

#define MAX_HEALTH_BOSS 200
#define MAX_MANA_BOSS 150
#define DAMAGE_BOSS 10
#define STRENGTH_BOSS 7
#define INTELLIGENCE_BOSS 7
#define AGILITY_BOSS 7

/* TO DO */

class Mob : public Unit {
    protected:
        const int healValue;
        vector<float> skillChance;
        shared_ptr<Item> itemLoot = nullptr;
        float lootChance = 0.0;
    public:
        Mob(string name, int healValue, int _level);
        ~Mob();
        shared_ptr<Item> dropLoot(); // return nullptr if not loot
        int getHealValue() const;
        virtual void attack(Unit& target);
        virtual Mob* clone() const = 0;
        string getBaseSkill();
};

class BasicMob : public Mob {
    public:
        BasicMob(int id, int level, int scalingFactor);
        BasicMob* clone() const override;
};

class BossMob : public Mob {
    public:
        BossMob(int id, int level, int scalingFactor);
        void attack(Unit& target) override;
        BossMob* clone() const override;
};

#endif // MOB_HPP