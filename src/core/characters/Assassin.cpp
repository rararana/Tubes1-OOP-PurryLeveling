#include "Assassin.hpp"
#include "Game.hpp"

// default constructor
Assassin::Assassin(std::string name) : Character(name), criticalChance(0.1), criticalMultiplier(1.5){
    type = "Assassin";
    addSkill(Game::getSkillsConfig()["Stab"]);
    addSkillPath(&Game::getSkillsPathConfig()["Assassin"].at(0));
    addSkillPath(&Game::getSkillsPathConfig()["Assassin"].at(1));
}

// user-defined constructor
Assassin::Assassin(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, 
int strength, int intelligence, int agility, float criticalChance, float criticalMultiplier)
    : Character(name, maxHealth, healthRegen, maxMana, manaRegen, attackDamage, strength, intelligence, agility),
    criticalChance(criticalChance), criticalMultiplier(criticalMultiplier){
    type = "Assassin";
}

// copy constructor
Assassin::Assassin(const Assassin& other) : Character(other), criticalChance(other.criticalChance), criticalMultiplier(other.criticalMultiplier){}

// assignment operator
Assassin& Assassin::operator=(const Assassin& other){
    if (this != &other) {
        Character::operator=(other);
        criticalChance = other.criticalChance;
        criticalMultiplier = other.criticalMultiplier;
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
    if (RandomGenerator::roll(criticalChance)) {
        // critical hit
        target.takeDamage(getAttackDamage() * getCriticalMultiplier());
    } else {
        // normal hit
        target.takeDamage(getAttackDamage());
    }
    Unit::handleEffects();
}
void Assassin::takeDamage(int damage){
    float agilityRatio = getAgility() / 100.0;
    float maxMissChance = 0.8;
    if (agilityRatio > maxMissChance) {
        agilityRatio = maxMissChance;
    }
    if (RandomGenerator::roll(agilityRatio)) {
        // missed attack
        return;
    } 
    // normal damage
    Character::takeDamage(damage);
}
void Assassin::levelUp(){
    Character::levelUp();
    setAgility(getAgility() + 2);
}   

void Assassin::reset(){
    Character::reset();
}

string Assassin::getBaseSkill(){
    return "Stab";
}