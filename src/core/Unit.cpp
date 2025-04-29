#include "Unit.hpp"
#include "RandomGenerator.hpp"
#include "UnitException.hpp"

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
Unit::~Unit(){
    for (Effect* effect : activeEffects) {
        delete effect;
    }
    activeEffects.clear();
}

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
std::vector<Skill> Unit::getSkills() const{
    return skills;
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
void Unit::setStunned(bool isStunned){
    this->isStunned = isStunned;
}

// other methods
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
void Unit::useSkill(Skill& skill, Unit& target){ 
    // TO DO -- PERLU DICEK LAGII BENER GINI GAAAAAAAA
    int newMana = currentMana - skill.getManaCost();
    if (newMana < 0) throw ManaCostNotEnough();
    setCurrentMana(newMana);
    target.takeDamage(skill.getDamage());
    handleEffects(target);
    int i = 0;
    for (Effect* eff : skill.getEffects()) {
        if (RandomGenerator::roll(skill.getEffectChance(i))) {
            if(!eff->getTarget()){ // targetnya lawan
                target.addEffect(eff); 
                eff->apply(&target);
            } else { // targetnya diri sendiri atau target lawan tapi melibatkan self
                addEffect(eff); 
                eff->apply(this, &target);
            }
        }
        i++;
    }
}
void Unit::addSkill(Skill skill){
    skills.push_back(skill);
}
void Unit::removeSkill(Skill& skill){
    auto it = find(skills.begin(), skills.end(), skill);
    if (it == skills.end()) {
        throw SkillNotFound();
    }
    skills.erase(it);
}

void Unit::addSkillPath(SkillPath skillPath){
    skillPaths.push_back(skillPath);
}

void Unit::addEffect(Effect* effect){
    activeEffects.push_back(effect);
}

void Unit::removeEffect(Effect& effect, Unit& target){
    auto it = find(activeEffects.begin(), activeEffects.end(), &effect);
    if (it == activeEffects.end()) {
        throw EffectNotFound();
    }
    // TO DOOOOOOOOOOOOOOOO: CEK YAAAAAAAAA BENER GAKS
    (*it)->remove(this); 
    activeEffects.erase(it);
}

void Unit::removeEffect(Effect& effect, Unit& target){
    auto it = find(activeEffects.begin(), activeEffects.end(), &effect);
    if (it == activeEffects.end()) {
        throw EffectNotFound();
    }
    // TO DOOOOOOOOOOOOOOOO: CEK YAAAAAAAAA BENER GAKS
    if(!effect.getTarget()){ //ini effectnya cuma di lawan
        (*it)->remove(this); 
    }else{ //effectnya cuma di diri sendiri atau di keduanya
        (*it)->remove(this, &target);
    }
    activeEffects.erase(it);
}

void Unit::handleEffects(Unit& target){
    for (Effect* eff : activeEffects) {
        eff->setRemainingDuration(eff->getDuration()-1);
        if (eff->getRemainingDuration() == 0) {
            removeEffect(*eff, target);
        }
    }
}

void Unit::reset(){ 
    currentHealth = maxHealth;
    currentMana = maxMana;
}

const SkillPath& Unit::getSkillPaths(int idx) const {
    return skillPaths[idx];
}