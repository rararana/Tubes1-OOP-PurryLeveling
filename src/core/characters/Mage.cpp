#include "Mage.hpp"
#include "Game.hpp"

// default constructor
Mage::Mage(std::string name) : Character(name), extraMana(3), magicDamage(0) {
    type = "Mage";
    addSkill(Game::getSkillsConfig()["Fireball"]);
    addSkillPath(&Game::getSkillsPathConfig()["Mage"].at(0));
    addSkillPath(&Game::getSkillsPathConfig()["Mage"].at(1));
}

// user-defined constructor
Mage::Mage(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, int intelligence, 
int agility, int extraMana) : Character(name, maxHealth, healthRegen, maxMana, manaRegen, attackDamage, strength, intelligence, agility),
extraMana(extraMana), magicDamage(0) {
    type = "Mage";
}

// copy constructor
Mage::Mage(const Mage& other) : Character(other), extraMana(other.extraMana), magicDamage(other.magicDamage) {
    type = "Mage";
}

// assignment operator
Mage& Mage::operator=(const Mage& other) {
    if (this != &other) {
        Character::operator=(other);
        extraMana = other.extraMana;
        magicDamage = other.magicDamage;
    }
    return *this;
}

// destructor
Mage::~Mage() {}

// getters
int Mage::getExtraMana() const {
    return extraMana;
}
int Mage::getMagicDamage() const {
    return magicDamage;
}

// setters
void Mage::setExtraMana(int extra) {
    extraMana = extra;
}
void Mage::setMagicDamage(int extraDamage) {
    magicDamage = extraDamage;
}

// other methods
void Mage::attack(Unit& target) {
    Unit::handleEffects();
    target.takeDamage(getAttackDamage() + getMagicDamage());
    setMagicDamage(0); 

    if (getCurrentMana() + extraMana > getMaxMana()) {
        setCurrentMana(getMaxMana());
    } else {
        setCurrentMana(getCurrentMana() + extraMana);
    }
}
void Mage::useSkill(Skill& skill, Unit& target) {
    skill.setManaCost(skill.getManaCost() - extraMana);
    Unit::useSkill(skill, &target);
    setMagicDamage(getMagicDamage() + 0.2 * getIntelligence());
}
void Mage::levelUp() {
    Character::levelUp();
    setIntelligence(getIntelligence() + 2);
}
void Mage::reset() {
    Character::reset();
    setMagicDamage(0);
}

string Mage::getBaseSkill(){
    return "Fireball";
}