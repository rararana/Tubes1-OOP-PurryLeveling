#include "Berserker.hpp"
#include "Character.hpp"
#include "Game.hpp"

// default constructor
Berserker::Berserker(std::string name) : Character(name), rageMultiplier(1.0) {
    type = "Berserker";
    addSkill(Game::getSkillsConfig()["Heavy Swing"]);
    addSkillPath(&Game::getSkillsPathConfig()["Berserker"].at(0));
    addSkillPath(&Game::getSkillsPathConfig()["Berserker"].at(1));
}

// user-defined constructor
Berserker::Berserker(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, 
int intelligence, int agility) : Character(name, maxHealth, healthRegen, maxMana, manaRegen, attackDamage, strength, intelligence, agility), 
rageMultiplier(1.0) {
    type = "Berserker";
}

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
    Unit::handleEffects();
    target.takeDamage(getAttackDamage() * rageMultiplier);
    setRageMultiplier(getRageMultiplier() + 0.2); 
}
void Berserker::useSkill(Skill& skill, Unit& target) {
    Unit::useSkill(skill, &target);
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

string Berserker::getBaseSkill(){
    return "Heavy Swing";
}