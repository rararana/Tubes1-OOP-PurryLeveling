#ifndef UNIT_HPP
#define UNIT_HPP
// #include "../include/system/Skill.hpp"
// #include "../include/system/Effect.hpp"
// #include "../src/gameplay/Skill.cpp"
// #include "../src/gameplay/Effect.cpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
using namespace std;

#define MAX_HEALTH 100
#define MAX_MANA 100
#define DEFAULT_HEALTH_REGEN 5
#define DEFAULT_MANA_REGEN 5
#define DEFAULT_ATTACK_DAMAGE 10
#define DEFAULT_STRENGTH 10
#define DEFAULT_INTELLIGENCE 10
#define DEFAULT_AGILITY 10

class Skill; // forward declaration
class Effect;

class Unit {
    protected:
        std::string name;
        int currentHealth;
        int maxHealth;
        int healthRegen;
        int currentMana;
        int maxMana;
        int manaRegen;
        int attackDamage;
        std::vector<std::string> skills; // temp, nanti vector of Skill
        std::vector<std::string> activeEffects; // temp, nanti vector of Effect
        int stats[3]; // 0: strength, 1: intelligence, 2: agility
        std::vector<std::string> skillPaths; // temp, nanti vector of SkillPath

    public:
        // default constructor
        Unit(std::string name);

        // user-defined constructor
        Unit(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, int intelligence, int agility);
        
        // copy constructor
        Unit(const Unit& other);
        
        // assignment operator
        Unit& operator=(const Unit& other);
        
        // destructor
        virtual ~Unit();

        // getters
        std::string getName() const;
        int getCurrentHealth() const;
        int getMaxHealth() const;
        int getHealthRegen() const;
        int getCurrentMana() const;
        int getMaxMana() const;
        int getHealthRegen() const;
        int getManaRegen() const;
        int getAttackDamage() const;
        int getStrength() const;
        int getIntelligence() const;
        int getAgility() const;

        // setters
        void setName(std::string name);
        void setCurrentHealth(int currentHealth);
        void setMaxHealth(int maxHealth);
        void setManaRegen(int manaRegen);
        void setHealthRegen(int healthRegen);
        void setCurrentMana(int currentMana);
        void setMaxMana(int maxMana);
        void setManaRegen(int manaRegen);
        void setAttackDamage(int attackDamage);
        void setStrength(int strength);
        void setIntelligence(int intelligence);
        void setAgility(int agility);

        // other methods
        virtual void attack(Unit& target); 
        virtual void takeDamage(int damage);
        virtual void heal(int amount);
        virtual void restoreMana(int amount);
        virtual void useSkill(Skill* skill, Unit& target);
        void addSkill(std::string skill);
        void removeSkill(std::string skill);
        void addSkillPath(std::string skillPath);
        void addEffect(std::string effect);
        void removeEffect(std::string effect);
        virtual void reset();
};  
#endif // UNIT_HPP