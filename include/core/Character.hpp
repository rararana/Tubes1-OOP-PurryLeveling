#ifndef CHARACTER_HPP
#define CHARACTER_HPP
#include "Item.hpp"
#include "Unit.hpp"
#include "Inventory.hpp"
#include "Factory.hpp"
#include <limits.h>

#pragma once

enum class CharacterType {
    Assassin,
    Berserker,
    Fighter,
    Mage,
    Necromancer,
};

class Character : public Unit {
    protected:
        int exp;
        int mastery;
        int gold;
        Inventory inventory;
        std::string type;
  
    public:
        // default constructor
        Character(std::string name);
        
        // user-defined constructor
        Character(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, int intelligence, int agility);
        
        // copy constructor
        Character(const Character& other);
        
        // assignment operator
        Character& operator=(const Character& other);
        
        // destructor
        virtual ~Character();
        
        // getters
        int getExp() const;
        int getMastery() const;
        int getGold() const;
        std::string getType() const; 
        
        // setters
        void setExp(int exp);
        void setMastery(int mastery);
        void setGold(int gold); 
        void setType(std::string); 
  
        
        // other methods
        void attack(Unit& target);
        void addExp(int exp);
        void addGold(int gold);
        void addMastery(int mastery);
        virtual void levelUp();
        void buyItem(Item& item);
        void sellItem(Item& item);
        void useItem(Item* item, Unit& target);
        void addEquipment(shared_ptr<Item> item);
        void reset();
        Inventory& getInventory();
        void learnSkillPath(int skillPathIdx, bool cheat);
        void showProfile();
        void showSkillPathTree() const;
        string getBaseSkill();
};
#endif