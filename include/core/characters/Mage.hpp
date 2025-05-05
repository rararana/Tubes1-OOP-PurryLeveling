#ifndef MAGE_HPP
#define MAGE_HPP
#include "Character.hpp"

#pragma once

class Mage : public Character {
    private:
        int extraMana;
        int magicDamage;
    public:
        // default constructor
        Mage(std::string name);
        
        // user-defined constructor
        Mage(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, int intelligence, 
        int agility, int extraMana);
        
        // copy constructor
        Mage(const Mage& other);
        
        // assignment operator
        Mage& operator=(const Mage& other);
        
        // destructor
        ~Mage();
        
        // getters
        int getExtraMana() const;
        int getMagicDamage() const;
        
        // setters
        void setExtraMana(int extra);
        void setMagicDamage(int extra);
        
        // other methods
        void attack(Unit& target) override;
        void useSkill(Skill& skillName, Unit& target);
        void levelUp() override;
        void reset() override;
        string getBaseSkill();
};
#endif