#include "../../include/core/Fighter.hpp"

// default constructor
Fighter::Fighter(std::string name) : Character(name), type("Fighter"), blockChance(0.1) {}
        
// user-defined constructor
Fighter::Fighter(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, 
int intelligence, int agility, float blockChance) : 
Character(name, maxHealth, healthRegen, maxMana, manaRegen, attackDamage, strength, intelligence, agility), type("Fighter"),
blockChance(blockChance) {}

// copy constructor
Fighter::Fighter(const Fighter& other) : Character(other), blockChance(other.blockChance) {}

// assignment operator
Fighter& Fighter::operator=(const Fighter& other) {
    if (this != &other) {
        Character::operator=(other);
        blockChance = other.blockChance;
    }
    return *this;
}

// destructor
Fighter::~Fighter() {}

// getters
float Fighter::getBlockChance() const {
    return blockChance;
}

// setters
void Fighter::setBlockChance(float blockChance) {
    this->blockChance = blockChance;
}

// other methods
void Fighter::attack(Unit& target) {
    target.takeDamage(getAttackDamage());
}
void Fighter::takeDamage(int damage) {
    if (RandomGenerator::getRandomValue() < blockChance) {
        // block the attack
        return;
    }
    // normal damage
    Character::takeDamage(damage);
}
void Fighter::useSkill(Skill skill, Character* target){
    Character::useSkill(skill, target);
    int healAmt = getMaxHealth() * 0.2;
    if (healAmt > 0.5 * getMaxHealth()) {
        healAmt = 0.5 * getMaxHealth();
    }
    if (getCurrentHealth() + healAmt > getMaxHealth()) {
        healAmt = getMaxHealth() - getCurrentHealth();
    }
    heal(healAmt);
}
void Fighter::levelUp() {
    Character::levelUp();
    setStrength(getStrength() + 2);
}