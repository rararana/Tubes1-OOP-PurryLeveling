#ifndef CHARACTER_HPP
#define CHARACTER_HPP
#include "Unit.hpp"

class Character : public Unit {
    protected:
        int exp;
        int mastery;
        int gold;
        std::vector<std::string> inventory; // temp, nanti vector of Item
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
        int getLevel() const;
        int getExp() const;
        int getMastery() const;
        int getGold() const;
        
        // setters
        void setExp(int exp);
        void setMastery(int mastery);
        void setGold(int gold);
        
        // other methods
        void useSkill(Skill skill, Character* target); 
        void addExp(int exp);
        void addGold(int gold);
        void addMastery(int mastery);
        virtual void levelUp();
        void buyItem(std::string item); // temp, nanti type Item
        void sellItem(std::string item); // temp, nanti type Item
};
#endif