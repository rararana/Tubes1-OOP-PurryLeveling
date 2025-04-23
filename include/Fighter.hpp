#ifndef FIGHTER_HPP
#define FIGHTER_HPP
#include "Character.hpp"

class Fighter : public Character {
    protected:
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
        void takeDamage(int damage) override;
        void useSkill(std::string skillName, Character& target) ;
        void levelUp() override;
        void reset() override;
};
#endif