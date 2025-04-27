#include "Character.hpp"
#include "UnitException.hpp"
#include <iostream>

using namespace std;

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
void Character::attack(Unit& target) {
    while (true) {
        try {
            cout << "Action List:\n 1. Attack\n 2. Use Skill\n 3. Use Item\n 4.Flee" << endl;
            cout << "Choose Action (number): ";
            int action;
            cin >> action;
            switch (action) {
                case 1 :
                    target.takeDamage(attackDamage);
                    return;
                case 2 :
                    while (true) {
                        try {
                            cout << "=== YOUR SKILLS ===" << endl;
                            int i = 1;
                            for (Skill& skill : skills) {
                                cout << "[" << i << "] " << skill.getSkillName() << endl;
                                i++;
                            }
                            cout << "[" << i << "] Back" << endl;
                            cout << "Choose Option (number): ";
                            cin >> action;
                            if (action > i || action < 1) throw AttackInvalidInput();
                            if (action == i) break;
                            useSkill(skills[action-1], target);
                            return;
                        } catch (exception& e) {
                            cout << e.what() << endl;
                        }
                    }
                case 3 :
                    cout << "=== YOUR INVENTORY ===" << endl;
                    // TO DO! Print Inventory
                    // will check wether exist or not in inventory
                    // useItem(item);
                    return;
                case 4 :
                    cout << "You flee from the battle." << endl;
                    return;
                default :
                    throw AttackInvalidInput();
            }
        } catch (exception& e) {
            cout << e.what() << endl;
        }
    }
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
void Character::buyItem(Item& item){ 
    if (gold >= item.getPrice()) {
        inventory.push_back(item);
        gold -= 100;
    } else {
        throw NotEnoughGold();
    }
} 
void Character::sellItem(Item& item){
    bool found = false;
    auto it = find(inventory.begin(), inventory.end(), item);
    if (found){
        inventory.erase(it);
        gold += item.getPrice();
    }
}

void Character::useItem(Item& item) {
    // TO DO: implement!
}