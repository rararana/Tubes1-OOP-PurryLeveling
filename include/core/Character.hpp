#ifndef CHARACTER_HPP
#define CHARACTER_HPP
#include "Unit.hpp"
#include "Item.hpp"

class Character : public Unit {
    protected:
        int level;
        int exp;
        int mastery;
        int gold;
        std::vector<std::string> inventory; // temp, nanti vector of Item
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
        virtual void attack(Unit& target);
        virtual void useSkill(Skill& skill, Unit& target); 
        void addExp(int exp);
        void addGold(int gold);
        void addMastery(int mastery);
        virtual void levelUp();
        void buyItem(std::string item); // temp, nanti type Item
        void sellItem(Item& item); // temp, nanti type Item
};
#endif