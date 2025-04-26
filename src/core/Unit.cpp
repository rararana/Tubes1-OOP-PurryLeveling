#include "../../include/core/Unit.hpp"
// attack hp segede 5 remeh, 10 mid
// nambah multiplier 0.2 
// stats awal semua 5
// multiplier default 1.5
// mana regen 5, health regen 5
// max health 100, max mana 100
// level up stat + 3, kalo speciality + 2 lagi
// efek stat ke method 0.3, damage + 0.3 * stats
// move attr level from character ke unit

// default constructor
Unit::Unit(std::string name): name(name), level(0), currentHealth(MAX_HEALTH), maxHealth(MAX_HEALTH), healthRegen(DEFAULT_HEALTH_REGEN), currentMana(MAX_MANA), 
maxMana(MAX_MANA), manaRegen(DEFAULT_MANA_REGEN), attackDamage(DEFAULT_ATTACK_DAMAGE){
    setStrength(DEFAULT_STRENGTH);
    setIntelligence(DEFAULT_INTELLIGENCE);
    setAgility(DEFAULT_AGILITY);
}

// user-defined constructor
Unit::Unit(std::string name, int level, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, int intelligence, int agility): 
name(name), level(level), currentHealth(maxHealth), maxHealth(maxHealth), healthRegen(healthRegen), currentMana(maxMana), maxMana(maxMana), manaRegen(manaRegen),
attackDamage(attackDamage){
    setStrength(strength);
    setIntelligence(intelligence);
    setAgility(agility);
}

// copy constructor
Unit::Unit(const Unit& other) : name(other.name), level(other.level), currentHealth(other.currentHealth), maxHealth(other.maxHealth), healthRegen(other.healthRegen),
currentMana(other.currentMana), maxMana(other.maxMana), manaRegen(other.manaRegen), attackDamage(other.attackDamage), skills(other.skills), 
skillPaths(other.skillPaths), activeEffects(other.activeEffects) {
    setStrength(other.getStrength());
    setIntelligence(other.getIntelligence());
    setAgility(other.getAgility());
}

// assignment operator
Unit& Unit::operator=(const Unit& other){
    if (this != &other) {
        name = other.name;
        level = other.level;
        currentHealth = other.currentHealth;
        maxHealth = other.maxHealth;
        healthRegen = other.healthRegen;
        currentMana = other.currentMana;
        maxMana = other.maxMana;
        manaRegen = other.manaRegen;
        attackDamage = other.attackDamage;
        skills = other.skills;
        skillPaths = other.skillPaths;
        activeEffects = other.activeEffects;
        setStrength(other.getStrength());
        setIntelligence(other.getIntelligence());
        setAgility(other.getAgility());
    }
    return *this;
}

// destructor
Unit::~Unit(){}

// getters
std::string Unit::getName() const {
    return name;
}
int Unit::getLevel() const {
    return level;
}
int Unit::getCurrentHealth() const{
    return currentHealth;
}
int Unit::getMaxHealth() const {
    return maxHealth;
}
int Unit::getCurrentMana() const {
    return currentMana;
}
int Unit::getMaxMana() const {
    return maxMana;
}
int Unit::getHealthRegen() const {
    return healthRegen;
}
int Unit::getManaRegen() const {
    return manaRegen;
}
int Unit::getAttackDamage() const {
    return attackDamage;
}
int Unit::getStrength() const {
    return stats[0];
}
int Unit::getIntelligence() const {
    return stats[1];
}
int Unit::getAgility() const {
    return stats[2];
}

// setters
void Unit::setName(std::string name){
    this->name = name;
}
void Unit::setLevel(int level){
    this->level = level;
}
void Unit::setCurrentHealth(int currentHealth){
    this->currentHealth = currentHealth;
}
void Unit::setMaxHealth(int maxHealth){
    this->maxHealth = maxHealth;
}
void Unit::setManaRegen(int manaRegen){
    this->manaRegen = manaRegen;
}
void Unit::setHealthRegen(int healthRegen){
    this->healthRegen = healthRegen;
}
void Unit::setCurrentMana(int currentMana){
    this->currentMana = currentMana;
}
void Unit::setMaxMana(int maxMana){
    this->maxMana = maxMana;
}
void Unit::setAttackDamage(int attackDamage){
    this->attackDamage = attackDamage;
}
void Unit::setStrength(int strength){
    stats[0] = strength;
}
void Unit::setIntelligence(int intelligence){
    stats[1] = intelligence;
}
void Unit::setAgility(int agility){
    stats[2] = agility;
}

// other methods
void Unit::attack(Unit& target){
    target.takeDamage(getAttackDamage());
}
void Unit::takeDamage(int damage){
    currentHealth -= damage;
    if (currentHealth < 0) {
        currentHealth = 0;
    }
}
void Unit::heal(int amount){
    currentHealth += amount;
    if (currentHealth > maxHealth) {
        currentHealth = maxHealth;
    }
}
void Unit::restoreMana(int amount){
    currentMana += amount;
    if (currentMana > maxMana) {
        currentMana = maxMana;
    }
}
void Unit::addSkill(std::string skill){ // temp, nanti vector of Skill
    skills.push_back(skill);
}
void Unit::removeSkill(std::string skill){ // temp, nanti cari nama skill di vector of Skill
    auto it = find(skills.begin(), skills.end(), skill);
    if (it != skills.end()) {
        skills.erase(it);
    }
}

void Unit::addSkillPath(std::string skillPath){ // temp, nanti vector of SkillPath
    skillPaths.push_back(skillPath);
}

void Unit::addEffect(std::string effect){ // temp, nanti vector of Effect
    activeEffects.push_back(effect);
}
void Unit::removeEffect(std::string effect){ // temp, nanti cari nama effect di vector of Effect
    auto it = find(activeEffects.begin(), activeEffects.end(), effect);
    if (it != activeEffects.end()) {
        activeEffects.erase(it);
    }
}
void Unit::reset(){ 
    currentHealth = maxHealth;
    currentMana = maxMana;
}
