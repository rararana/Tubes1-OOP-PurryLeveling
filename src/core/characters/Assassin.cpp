#include "Assassin.hpp"

// default constructor
Assassin::Assassin(std::string name) : Character(name), criticalChance(0.1), criticalMultiplier(1){}

// user-defined constructor
Assassin::Assassin(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, 
int strength, int intelligence, int agility, float criticalChance)
: Character(name, maxHealth, healthRegen, maxMana, manaRegen, attackDamage, strength, intelligence, agility), 
criticalChance(criticalChance), criticalMultiplier(1){}

// copy constructor
Assassin::Assassin(const Assassin& other) : Character(other), criticalChance(other.criticalChance), criticalMultiplier(1){}

// assignment operator
Assassin& Assassin::operator=(const Assassin& other){
    if (this != &other) {
        Character::operator=(other);
        criticalChance = other.criticalChance;
        criticalMultiplier = 1;
    }
    return *this;
}

// destructor
Assassin::~Assassin(){}

// getters
float Assassin::getCriticalChance() const{
    return criticalChance;
}
float Assassin::getCriticalMultiplier() const{
    return criticalMultiplier;
}

// setters
void Assassin::setCriticalChance(float chance){
    criticalChance = chance;
}
void Assassin::setCriticalMultiplier(float multiplier){
    criticalMultiplier = multiplier;
}

// other methods
void Assassin::attack(Unit& target){
    float randomValue = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
    if (randomValue < criticalChance) {
        // Critical hit
        target.takeDamage(getAttackDamage() * criticalMultiplier);
    } else {
        // Normal hit
        target.takeDamage(getAttackDamage());
    }
}
void Assassin::takeDamage(int damage){
    // miss chance based on agility
    currentHealth -= damage;
}
void Assassin::levelUp(){
    Character::levelUp();
    setAgility(getAgility() + 5); // temp dulu soalnya rumus pake agility etc blm dibikin 
    setStrength(getStrength() + 3);
    setIntelligence(getIntelligence() + 3);
}   
