#ifndef FIGHTER_HPP
#define FIGHTER_HPP
#include "Character.hpp"
#include "RandomGenerator.hpp"

#pragma once

class Fighter : public Character {
    private:
        float blockChance;
    public:
        // default constructor
        Fighter(std::string name);
        
        // user-defined constructor
        Fighter(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, 
        int intelligence, int agility, float blockChance);
        
        // copy constructor
        Fighter(const Fighter& other);
        
        // assignment operator
        Fighter& operator=(const Fighter& other);
        
        // destructor
        ~Fighter();
        
        // getters
        float getBlockChance() const;
        
        // setters
        void setBlockChance(float blockChance);
        
        // other methods
        void attack(Unit& target);
        void takeDamage(int damage) override;
        void useSkill(Skill& skillName, Unit& target) ;
        void levelUp() override;
        void reset() override;
        string getBaseSkill();
};
#endif