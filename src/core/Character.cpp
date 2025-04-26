#include "../../include/core/Character.hpp"

// default constructor
Character::Character(std::string name) : Unit(name), exp(0), mastery(0), gold(0) {}

// user-defined constructor
Character::Character(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, int intelligence, int agility) :
Unit(name, 0, maxHealth, healthRegen, maxMana, manaRegen, attackDamage, strength, intelligence, agility), exp(0), mastery(0), gold(0) {}

// copy constructor
Character::Character(const Character& other) : Unit(other), type(other.type), exp(other.exp), mastery(other.mastery), gold(other.gold), 
inventory(other.inventory) {}

// assignment operator
Character& Character::operator=(const Character& other) {
    if (this != &other) {
        Unit::operator=(other);
        type = other.type;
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
std::string Character::getType() const{
    return type;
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
void Character::setType(std::string type){
    this->type = type;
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
void Character::useSkill(std::string skillName, Character& target){
    // temp, nanti cari nama Skill di vector of Skill
}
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
    setLevel(getLevel() + 1);
    setAgility(getAgility() + 3);
    setStrength(getStrength() + 3);
    setIntelligence(getIntelligence() + 3); 
    level++;
    std::cout << "Level up! Character " << name << " is now at level " << level << "!" << std::endl;
}
void Character::buyItem(std::string item){ // temp, nanti type Item
    if (gold >= 100) { // nanti change 100 to item.getPrice()
        inventory.push_back(item);
        gold -= 100;
    } else {
        std::cout << "Not enough gold!" << std::endl;
    }
} 
void Character::sellItem(std::string item){ // temp, nanti type Item
    bool found = false;
    // find the item in the inventory, not done
    auto it = find(inventory.begin(), inventory.end(), item);
    if (found){
        inventory.erase(it);
        gold += 100; // nanti change 100 to item.getPrice()
    } else {
        std::cout << "Item not found in inventory!" << std::endl;
    }
}