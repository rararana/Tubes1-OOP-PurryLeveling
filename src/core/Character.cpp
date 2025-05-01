#include "Character.hpp"
#include "UnitException.hpp"
#include "Game.hpp"
#include <iostream>

using namespace std;

// default constructor
Character::Character(std::string name) : Unit(name), exp(0), mastery(0), gold(0) {}

// user-defined constructor
Character::Character(std::string name, int maxHealth, int healthRegen, int maxMana, int manaRegen, int attackDamage, int strength, int intelligence, int agility) :
Unit(name, 0, maxHealth, healthRegen, maxMana, manaRegen, attackDamage, strength, intelligence, agility), exp(0), mastery(0), gold(0) {}

// copy constructor
Character::Character(const Character& other) : Unit(other), exp(other.exp), mastery(other.mastery), gold(other.gold), 
inventory(other.inventory), type(other.type) {}

// assignment operator
Character& Character::operator=(const Character& other) {
    if (this != &other) {
        Unit::operator=(other);
        type = other.type;
        exp = other.exp;
        mastery = other.mastery;
        gold = other.gold;
        inventory = other.inventory;
    }
    return *this;
}

// destructor
Character::~Character() {}

// getters
std::string Character::getType() const{
    return type;
}
int Character::getExp() const{
    return exp;
}
int Character::getMastery() const{
    return mastery;
}
int Character::getGold() const{
    return gold;
}

// setters
void Character::setType(std::string type){
    this->type = type;
}
void Character::setExp(int exp){
    this->exp = exp;
}
void Character::setMastery(int mastery){
    this->mastery = mastery;
}
void Character::setGold(int gold){
    this->gold = gold;
}

// other methods
void Character::attack(Unit& target) {
    target.takeDamage(attackDamage);
    Unit::handleEffects(&target);
}

void Character::addExp(int exp){
    this->exp += exp;
    while (this->exp >= 100) { // 100 exp to level up
        this->exp -= 100;
        levelUp();
    }
}
void Character::addGold(int gold){
    this->gold += gold;
}
void Character::addMastery(int mastery){
    this->mastery += mastery;
}
void Character::levelUp(){
    setLevel(getLevel() + 1);
    setAgility(getAgility() + 3);
    setStrength(getStrength() + 3);
    setIntelligence(getIntelligence() + 3); 
    std::cout << "Level up! Character " << name << " is now at level " << level << "!" << std::endl;
}
void Character::buyItem(Item& item){ 
    if (gold >= item.getPrice()) {
        inventory.addItem(Factory::createItem(item.getId()), 1); // INI AKU UBAH TAPI GATAU YA BENER APA SALAH SOALNYA GAPAHAM BGT
        gold -= item.getPrice(); 
    } else {
        throw NotEnoughGold();
    }
} 
void Character::sellItem(Item& item){
    //bool found = false;
    inventory.removeItem(item.getName(),1);
    gold += item.getPrice();
    cout << "You have successfully sold 1 "<< item.getName() << "." << endl;
    cout << "You get " << item.getPrice() << " gold!" << endl;
}

void Character::useItem(Item& item, Unit& target) {
    //TO DO: CEK YAA PLS PLS
    Unit::handleEffects(&target);
    inventory.useItem(item.getId());
    for (const auto& eff : item.getEffects()) {
        eff->setRarity(Item::rarityStatFactor(item.getRarity()));
        if(!eff->getTarget()){ // targetnya lawan
            target.addEffect(eff); 
            eff->apply(&target);
        } else { // targetnya diri sendiri atau target lawan tapi melibatkan self
            addEffect(eff); 
            eff->apply(this, &target);
        }
    }
}

void Character::addEquipment(shared_ptr<Item> item) {
    if (auto weapon = dynamic_pointer_cast<Weapon>(item)) {
        inventory.equipWeapon(weapon);
    } else if (auto armor = dynamic_pointer_cast<Armor>(item)) {
        inventory.equipArmor(armor);
    } else if (auto pendant = dynamic_pointer_cast<Pendant>(item)) {
        inventory.equipPendant(pendant);
    }
    
    for (const Effect* eff : item->getEffects()) {
        Effect* effect = Factory::cloneEffect(eff).get();
        effect->setDuration(MAX_BATTLE_TURN);
        addEffect(effect);
    }
}

void Character::reset() {
    Unit::reset();
    // reset effect and add effect from equipment
    for (auto& eff : activeEffects) {
        removeEffect(*eff);
    }
    for (auto& equip : inventory.getEquipped()){
        for (const Effect* eff : equip->getEffects()) {
            Effect* effect = Factory::cloneEffect(eff).get();
            effect->setDuration(MAX_BATTLE_TURN);
            addEffect(effect);
        }
    }
}

void Character::learnSkillPath(int idx) {
    skillPaths[idx].learn();
}

void Character::showProfile(){
    std::cout << "Name: " << getName() << std::endl;
    std::cout << "Level: " << getLevel() << std::endl;
    std::cout << "Type: " << getType() << std::endl;
    std::cout << "Exp: " << getExp() << std::endl;
    std::cout << "Mastery: " << getMastery() << std::endl;
    std::cout << "Gold: " << getGold() << std::endl;
    inventory.printEquipped();
}

void Character::showSkillPathTree() const {
    for (const auto& path : skillPaths) {
        std::cout << "Skill Path: " << path.getBaseSkill() << "\n";

        std::queue<Skill*> q = path.getAdvancedSkills();
        int count = q.size();

        for (int i = 0; i < count; ++i) {
            Skill* skill = q.front();
            q.pop();
            std::string prefix = (i == count - 1) ? "└── " : "├── ";
            std::cout << prefix << skill->getSkillName() << "\n";
        }
        std::cout << std::endl;
    }
}