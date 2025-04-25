#ifndef MAGE_HPP
#define MAGE_HPP
#include "Character.hpp"

class Mage : public Character {
    protected:
        int extraMana;
    public:
        // default constructor
        Mage(std::string name);
        
        // user-defined constructor
        Mage(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, int intelligence, 
        int agility, float blockChance, int extraMana);
        
        // copy constructor
        Mage(const Mage& other);
        
        // assignment operator
        Mage& operator=(const Mage& other);
        
        // destructor
        ~Mage();
        
        // getters
        int extraMana() const;
        
        // setters
        void setExtraMana(int extra);
        
        // other methods
        void attack(Unit& target) override;
        void useSkill(std::string skillName, Character& target);
        void levelUp() override;
        void reset() override;
};
#endif