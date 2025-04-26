#include "../../include/core/Berserker.hpp"
// default constructor
Berserker::Berserker(std::string name) : Character(name), type("Berserker"), rageMultiplier(1.0) {}

// user-defined constructor
Berserker::Berserker(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, 
int intelligence, int agility) : Character(name, maxHealth, healthRegen, maxMana, manaRegen, attackDamage, strength, intelligence, agility), 
type("Berserker"), rageMultiplier(1.0) {}

// copy constructor
Berserker::Berserker(const Berserker& other) : Character(other), rageMultiplier(other.rageMultiplier) {}

// assignment operator
Berserker& Berserker::operator=(const Berserker& other) {
    if (this != &other) {
        Character::operator=(other);
        rageMultiplier = other.rageMultiplier;
    }
    return *this;
}

// destructor
Berserker::~Berserker() {}

// getters
float Berserker::getRageMultiplier() const {
    return rageMultiplier;
}

// setters
void Berserker::setRageMultiplier(float multiplier) {
    rageMultiplier = multiplier;
}

// other methods
void Berserker::attack(Unit& target) {
    target.takeDamage(getAttackDamage() * rageMultiplier);
    setRageMultiplier(getRageMultiplier() + 0.2); 
}
void Berserker::useSkill(Skill skill, Character* target) {
    Character::useSkill(skill, target);
    setRageMultiplier(getRageMultiplier() + 0.5);
}
void Berserker::levelUp() {
    Character::levelUp();
    setStrength(getStrength() + 2);
}

void Berserker::reset() {
    Character::reset();
    setRageMultiplier(1.0);
}