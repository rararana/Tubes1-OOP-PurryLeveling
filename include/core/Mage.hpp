#ifndef MAGE_HPP
#define MAGE_HPP
#include "Character.hpp"

class Mage : public Character {
    protected:
        int extraMana;
        int magicDamage;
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
        int getExtraMana() const;
        int getMagicDamage() const;
        
        // setters
        void setExtraMana(int extra);
        void setMagicDamage(int extraDamage);
        
        // other methods
        void attack(Unit& target) override;
        void useSkill(Skill skill, Character* target);
        void levelUp() override;
};
#endif