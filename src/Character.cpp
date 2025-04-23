#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "Unit.hpp"
#include "Character.hpp"
using namespace std;

// default constructor
Character::Character(string name) : Unit(name), level(0), exp(0), mastery(0), gold(0) {}

// user-defined constructor
Character::Character(string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, int intelligence, int agility) :
Unit(name, maxHealth, healthRegen, maxMana, manaRegen, attackDamage, strength, intelligence, agility), level(0), exp(0), mastery(0), gold(0) {}

// copy constructor
Character::Character(const Character& other) : Unit(other), level(other.level), exp(other.exp), mastery(other.mastery), gold(other.gold), inventory(other.inventory) {}

// assignment operator
Character& Character::operator=(const Character& other) {
    if (this != &other) {
        Unit::operator=(other);
        level = other.level;
        exp = other.exp;
        mastery = other.mastery;
        gold = other.gold;
        inventory = other.inventory;
    }
    return *this;
}

// destructor
Character::~Character() {}

// getters
int Character::getLevel() const {
    return level;
}
int Character::getExp() const{
    return exp;
}
int Character::getMastery() const{
    return mastery;
}
int Character::getGold() const{
    return gold;
}

// setters
void Character::setLevel(int level){
    this->level = level;
}
void Character::setExp(int exp){
    this->exp = exp;
}
void Character::setMastery(int mastery){
    this->mastery = mastery;
}
void Character::setGold(int gold){
    this->gold = gold;
}

// other methods
void Character::addExp(int exp){
    this->exp += exp;
    if (this->exp >= 100) { // assuming 100 exp to level up
        this->exp -= 100;
        levelUp();
    }
}
void Character::addGold(int gold){
    this->gold += gold;
}
void Character::addMastery(int mastery){
    this->mastery += mastery;
}
void Character::levelUp(){
    level++;
    cout << "Level up! Character " << name << " is now at level " << level << "!" << endl;
}
void Character::buyItem(string item){ // temp, nanti type Item
    if (gold >= 100) { // nanti change 100 to item.getPrice()
        inventory.push_back(item);
        gold -= 100;
    } else {
        cout << "Not enough gold!" << endl;
    }
} 
void Character::sellItem(string item){ // temp, nanti type Item
    bool found = false;
    // find the item in the inventory, not done
    auto it = find(inventory.begin(), inventory.end(), item);
    if (found){
        inventory.erase(it);
        gold += 100; // nanti change 100 to item.getPrice()
    } else {
        cout << "Item not found in inventory!" << endl;
    }
}