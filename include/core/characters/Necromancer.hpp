#ifndef NECROMANCER_HPP
#define NECROMANCER_HPP
#include "Character.hpp"

#pragma once

class Necromancer : public Character {
    protected:
        int summon;
        float summonChance;
    
    public:
        // default constructor
        Necromancer(std::string name);
        
        // user-defined constructor
        Necromancer(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, 
        int intelligence, int agility, float summonChance);  
        
        // copy constructor
        Necromancer(const Necromancer& other);
        
        // assignment operator
        Necromancer& operator=(const Necromancer& other);
        
        // destructor
        ~Necromancer();
        
        // getters
        int getSummon() const;
        float getSummonChance() const;
        
        // setters
        void setSummon(int summon);
        void setSummonChance(float chance);
        
        // other methods
        void attack(Unit& target) override;
        void useSkill(Skill& skillName, Unit& target);
        void levelUp() override;
        void reset() override;
        string getBaseSkill();
};
#endif