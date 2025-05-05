#ifndef BERSERKER_HPP
#define BERSERKER_HPP
#include "Character.hpp"

#pragma once

class Berserker : public Character {
    private:
        float rageMultiplier;
    
    public:
        // default constructor
        Berserker(std::string name);
        
        // user-defined constructor
        Berserker(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, 
        int intelligence, int agility);  
        
        // copy constructor
        Berserker(const Berserker& other);
        
        // assignment operator
        Berserker& operator=(const Berserker& other);
        
        // destructor
        ~Berserker();
        
        // getters
        float getRageMultiplier() const;
        
        // setters
        void setRageMultiplier(float multiplier);
        
        // other methods
        void attack(Unit& target) override;
        void useSkill(Skill& skillName, Unit& target);
        void levelUp() override;
        void reset() override;
        string getBaseSkill();
};
#endif