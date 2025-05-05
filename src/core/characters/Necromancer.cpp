#include "Necromancer.hpp"
#include "RandomGenerator.hpp"
#include "Game.hpp"

// default constructor
Necromancer::Necromancer(std::string name) : Character(name), summon(0), summonChance(0.1) {
    type = "Necromancer";
    addSkill(Game::getSkillsConfig()["Profane Touch"]);
    addSkillPath(&Game::getSkillsPathConfig()["Necromancer"].at(0));
    addSkillPath(&Game::getSkillsPathConfig()["Necromancer"].at(1));
}

// user-defined constructor
Necromancer::Necromancer(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, 
int intelligence, int agility, float summonChance) 
: Character(name, maxHealth, healthRegen, maxMana, manaRegen, attackDamage, strength, intelligence, agility),
summon(0), summonChance(summonChance) {
    type = "Necromancer";
}

// copy constructor
Necromancer::Necromancer(const Necromancer& other) : Character(other), summon(other.summon), summonChance(other.summonChance) {}

// assignment operator
Necromancer& Necromancer::operator=(const Necromancer& other) {
    if (this != &other) {
        Character::operator=(other);
        summon = other.summon;
        summonChance = other.summonChance;
    }
    return *this;
}

// destructor
Necromancer::~Necromancer() {}

// getters
int Necromancer::getSummon() const {
    return summon;
}
float Necromancer::getSummonChance() const {
    return summonChance;
}

// setters
void Necromancer::setSummon(int summon) {
    this->summon = summon;
}
void Necromancer::setSummonChance(float chance) {
    summonChance = chance;
}

// other methods
void Necromancer::attack(Unit& target) {
    Unit::handleEffects();
    target.takeDamage(getAttackDamage() + summon * 0.2 * getIntelligence());
    if (RandomGenerator::roll(summonChance)) {
        // summon a minion
        summon++;
    }
}
void Necromancer::useSkill(Skill& skill, Unit&  target) {
    Unit::useSkill(skill, &target);
    int lifeSteal = 0.2 * getIntelligence();
    if (getCurrentHealth() + lifeSteal > getMaxHealth()) {
        lifeSteal = getMaxHealth() - getCurrentHealth();
    }
    heal(lifeSteal);
    target.takeDamage(lifeSteal);
}
void Necromancer::levelUp() {
    Character::levelUp();
    setIntelligence(getIntelligence() + 2);
}
void Necromancer::reset() {
    Character::reset();
    setSummon(0);
}

string Necromancer::getBaseSkill(){
    return "Profane Touch";
}