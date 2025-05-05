#ifndef ASSASSIN_HPP
#define ASSASSIN_HPP
#include "Character.hpp"
#include "RandomGenerator.hpp"

#pragma once

class Assassin : public Character {
    private:
        float criticalChance;
        float criticalMultiplier;
    
    public:
        // default constructor
        Assassin(std::string name);
        
        // user-defined constructor
        Assassin(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, 
        int strength, int intelligence, int agility, float criticalChance, float criticalMultiplier);
        
        // copy constructor
        Assassin(const Assassin& other);
        
        // assignment operator
        Assassin& operator=(const Assassin& other);
        
        // destructor
        ~Assassin();
        
        // getters
        float getCriticalChance() const;
        float getCriticalMultiplier() const;
        
        // setters
        void setCriticalChance(float chance);
        void setCriticalMultiplier(float multiplier);
        
        // other methods
        void attack(Unit& target) override;
        void takeDamage(int damage) override;
        void levelUp() override;
        void reset() override;
        string getBaseSkill();
};
#endif