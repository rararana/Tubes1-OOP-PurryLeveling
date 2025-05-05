#ifndef UNIT_HPP
#define UNIT_HPP

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "Effect.hpp"
#include "Skill.hpp"
#include "SkillPath.hpp"
#include "Factory.hpp"

#define MAX_HEALTH 100
#define MAX_MANA 100
#define DEFAULT_HEALTH_REGEN 5
#define DEFAULT_MANA_REGEN 5
#define DEFAULT_ATTACK_DAMAGE 10
#define DEFAULT_STRENGTH 10
#define DEFAULT_INTELLIGENCE 10
#define DEFAULT_AGILITY 10

class Unit {
    protected:
        std::string name;
        int level;
        int currentHealth;
        int maxHealth;
        int healthRegen;
        int currentMana;
        int maxMana;
        int manaRegen;
        int attackDamage;
        bool isStunned;
        std::vector<Skill*> skills;
        std::vector<Effect*> activeEffects;
        int stats[3]; // 0: strength, 1: intelligence, 2: agility
        std::vector<SkillPath*>skillPaths;
        bool isGod = false;

    public:
        // default constructor
        Unit(std::string name);

        // user-defined constructor
        Unit(std::string name, int level, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, int intelligence, int agility);
  
        // copy constructor
        Unit(const Unit& other);
        
        // assignment operator
        Unit& operator=(const Unit& other);
        
        // destructor
        virtual ~Unit();

        // getters
        std::string getName() const;
        int getLevel() const;
        int getCurrentHealth() const;
        int getMaxHealth() const;
        int getCurrentMana() const;
        int getMaxMana() const;
        int getHealthRegen() const;
        int getManaRegen() const;
        int getAttackDamage() const;
        int getStrength() const;
        int getIntelligence() const;
        int getAgility() const;
        bool getStunned() const;
        const SkillPath& getSkillPaths(int idx) const;
        std::vector<Skill*> getSkills() const;
        std::vector<SkillPath*> getSkillTree() const;
        std::vector<Effect*> getActiveEffects() const;
        bool getIsGod() const;

        // setters
        void setName(std::string name);
        void setLevel(int level);
        void setCurrentHealth(int currentHealth);
        void setMaxHealth(int maxHealth);
        void setManaRegen(int manaRegen);
        void setHealthRegen(int healthRegen);
        void setCurrentMana(int currentMana);
        void setMaxMana(int maxMana);
        void setAttackDamage(int attackDamage);
        void setStrength(int strength);
        void setIntelligence(int intelligence);
        void setAgility(int agility);
        void setStunned(bool isStunned);
        void setIsGod(bool isGod);
        void removeBaseSkill(string baseSkill);

        // other methods
        virtual void attack(Unit& target) = 0;
        virtual void takeDamage(int damage);
        virtual void heal(int amount);
        virtual void restoreMana(int amount);
        virtual void useSkill(Skill& skill, Unit* target);
        void addSkill(Skill* skill);
        void removeSkill(Skill* skill);
        void addSkillPath(SkillPath* skillPath);
        void addEffect(Effect* effect);
        void removeEffect(Effect& effect, Unit* target = nullptr);
        virtual void reset();
        virtual string getBaseSkill();
        void handleEffects();
};

#endif // UNIT_HPP