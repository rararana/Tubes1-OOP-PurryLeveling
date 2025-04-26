#ifndef MOB_HPP
#define MOB_HPP

#include <string>
#include "Unit.hpp"
#include "Skill.hpp"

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

    public:
        BasicMob(string _name, int level, int scalingFactor);
        void setHealValue(int _heal);
};

class BossMob : public Unit {
    private:
        const int healValue;
    public:
        BossMob(string _name, int level, int scalingFactor);
};

#endif // MOB_HPP