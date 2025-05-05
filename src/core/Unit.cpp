#include "Unit.hpp"
#include "RandomGenerator.hpp"
#include "UnitException.hpp"

// default constructor
Unit::Unit(std::string name): name(name), level(0), currentHealth(MAX_HEALTH), maxHealth(MAX_HEALTH), healthRegen(DEFAULT_HEALTH_REGEN), currentMana(MAX_MANA), 
maxMana(MAX_MANA), manaRegen(DEFAULT_MANA_REGEN), attackDamage(DEFAULT_ATTACK_DAMAGE){
    setStrength(DEFAULT_STRENGTH);
    setIntelligence(DEFAULT_INTELLIGENCE);
    setAgility(DEFAULT_AGILITY);
    this->isStunned = false;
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
activeEffects(other.activeEffects), skillPaths(other.skillPaths){
    setStrength(other.getStrength());
    setIntelligence(other.getIntelligence());
    setAgility(other.getAgility());
    isStunned = other.isStunned;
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
        isStunned = other.isStunned;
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
std::vector<Skill*> Unit::getSkills() const{
    return skills;
}
std::vector<Effect*> Unit::getActiveEffects() const{
    return activeEffects;
}
bool Unit::getIsGod() const{
    return isGod;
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
void Unit::setIsGod(bool isGod){
    this->isGod = isGod;
}
void Unit::removeBaseSkill(SkillPath* skillPath) {
    if (skillPath->getAdvancedSkills().empty()) {
        auto it = std::find_if(skills.begin(), skills.end(), [&](Skill* s) {
            return s->getSkillName() == skillPath->getBaseSkill();
        });
        if (it != skills.end()) {
            skills.erase(it);
        }
    }
}

// other methods
void Unit::takeDamage(int damage){
    if(!this->isGod){
        currentHealth -= damage;
        if (currentHealth < 0) {
            currentHealth = 0;
        }
    }else cout << "No harm can touch you. You are the embodiment of power." << endl;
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
void Unit::useSkill(Skill& skill, Unit* target){ 
    // TO DO -- PERLU DICEK LAGII BENER GINI GAAAAAAAA
    int newMana = currentMana - skill.getManaCost();
    if (newMana < 0) throw ManaCostNotEnough();
    setCurrentMana(newMana);
    if(target != nullptr){
        if(skill.getDamage() > 0) std::cout << target->getName() << " received " << skill.getDamage() << " damages from " << skill.getSkillName() << '.' << endl; 
        target->takeDamage(skill.getDamage());
    } 
    handleEffects();
    int i = 0;
    for (Effect* eff : skill.getEffects()) {
        if (RandomGenerator::roll(skill.getEffectChance(i))) {
            if(!eff->getTarget()){ // targetnya lawan
                if(!target->getIsGod()){
                    auto it = find(target->getActiveEffects().begin(), target->getActiveEffects().end(), eff);
                    if(it != target->getActiveEffects().end()){
                        Effect* eff = *it;
                        eff->setRemainingDuration(eff->getDuration());
                    }else{
                        Effect* clone = Factory::cloneEffect(eff);
                        target->addEffect(clone); 
                        clone->apply(target);
                    }
                    if(skill.getDamage() > 0) cout << "You hit " << target->getName() << " for " << skill.getDamage() << " damage." << endl;
                }else cout << "No harm can touch you. You are the embodiment of power." << endl;
            } else { // targetnya diri sendiri atau target lawan tapi melibatkan self
                if(!getIsGod() && !(target->getIsGod() && eff->getDoubleTarget())){
                    auto it = find(activeEffects.begin(), activeEffects.end(), eff);
                    if(it != activeEffects.end()){
                        Effect* eff = *it;
                        eff->setRemainingDuration(eff->getDuration());
                    }else{
                        Effect* clone = Factory::cloneEffect(eff);
                        addEffect(clone); 
                        if(eff->getDoubleTarget()) clone->apply(this, target);
                        else clone->apply(this);
                    }
                    if(skill.getDamage() > 0) cout << "You hit " << target->getName() << " for " << skill.getDamage()+(5*getLevel())+getIntelligence() << " damage." << endl;
                }else cout << "No harm can touch your target. Your target is the embodiment of power." << endl;
            }
        }
        i++;
    }
}
void Unit::addSkill(Skill* skill){
    skills.push_back(skill);
}
void Unit::removeSkill(Skill* skill){
    auto it = find(skills.begin(), skills.end(), skill);
    if (it == skills.end()) {
        throw SkillNotFound();
    }
    skills.erase(it);
}

void Unit::addSkillPath(SkillPath* skillPath){
    skillPaths.push_back(skillPath);
}

void Unit::addEffect(Effect* effect){
    if(effect != nullptr) activeEffects.push_back(effect);
}

void Unit::removeEffect(Effect& effect, Unit* target){
    auto it = find(activeEffects.begin(), activeEffects.end(), &effect);
    if (it == activeEffects.end()) {
        throw EffectNotFound();
    }
    // TO DOOOOOOOOOOOOOOOO: CEK YAAAAAAAAA BENER GAKS
    if(!effect.getTarget() || target == nullptr){ //ini effectnya cuma di lawan atau diri sendiri
        (*it)->remove(this); 
    }else{ //effectnya keduanya
        (*it)->remove(this, target);
    }
    activeEffects.erase(it);
}

void Unit::handleEffects(){
    for (Effect* eff : activeEffects) {
        eff->setRemainingDuration(eff->getDuration()-1);
        if (eff->getRemainingDuration() == 0) {
            cout << eff->getEffectName() << " has worn off." << endl;
            removeEffect(*eff, eff->getTargetPtr());
        }else{
            cout << eff->getEffectName() << " will remain active for " << eff->getRemainingDuration() << " more turn(s)." << endl;
        }
    }
}

void Unit::reset(){ 
    currentHealth = maxHealth;
    currentMana = maxMana;
}

const SkillPath& Unit::getSkillPaths(int idx) const {
    return *skillPaths[idx];
}

std::vector<SkillPath*> Unit::getSkillTree() const{
    return skillPaths;
}