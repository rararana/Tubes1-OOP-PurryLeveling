#ifndef CHARCTER_HPP
#define CHARCTER_HPP
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "Unit.hpp"
using namespace std;

class Character : public Unit {
    protected:
        int level;
        int exp;
        int mastery;
        int gold;
        vector<string> inventory; // temp, nanti vector of Item
    public:
        // default constructor
        Character(string name);
        
        // user-defined constructor
        Character(string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, int intelligence, int agility);
        
        // copy constructor
        Character(const Character& other);
        
        // assignment operator
        Character& operator=(const Character& other);
        
        // destructor
        ~Character();
        
        // getters
        int getLevel() const;
        int getExp() const;
        int getMastery() const;
        int getGold() const;
        
        // setters
        void setLevel(int level);
        void setExp(int exp);
        void setMastery(int mastery);
        void setGold(int gold);
        
        // other methods
        void addExp(int exp);
        void addGold(int gold);
        void addMastery(int mastery);
        virtual void levelUp();
        void buyItem(string item); // temp, nanti type Item
        void sellItem(string item); // temp, nanti type Item
};
#endif