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
    Unit::handleEffects();
}

void Character::addExp(int exp){
    this->exp += exp;
    while (this->exp >= 100) { // 100 exp to level up
        this->exp -= 100;
        levelUp();
    }
}
void Character::addGold(int gold){
    if (this->gold + gold < 0) {
        this->gold = 0;
    } else if (this->gold + gold > INT_MAX) {
        this->gold = INT_MAX;
    } else {
        this->gold += gold;
    }
}
void Character::addMastery(int mastery){
    this->mastery += mastery;
}
void Character::levelUp(){
    setLevel(getLevel() + 1);
    setAgility(getAgility() + 3);
    setStrength(getStrength() + 3);
    setIntelligence(getIntelligence() + 3); 
    setAttackDamage(getAttackDamage() + 5);
    setMastery(getMastery()+2);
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
    inventory.removeItem(item.getId(),1);
    gold += item.getPrice();
    cout << "You have successfully sold 1 "<< item.getName() << "." << endl;
    cout << "You get " << item.getPrice() << " gold!" << endl;
}

void Character::useItem(Item* item, Unit& target) {
    //TO DO: CEK YAA PLS PLS
    Unit::handleEffects();
    inventory.useItem(item->getId());
    for (const auto& eff : item->getEffects()) {
        eff->setRarity(Item::rarityStatFactor(item->getRarity()));
        if(!eff->getTarget()){ // targetnya lawan
            auto it = find(target.getActiveEffects().begin(), target.getActiveEffects().end(), eff);
            if(it != target.getActiveEffects().end()){
                Effect* eff = *it;
                eff->setRemainingDuration(eff->getDuration());
            }else{
                Effect* clone = Factory::cloneEffect(eff);
                target.addEffect(clone); 
                clone->apply(&target);
            }
        } else { // targetnya diri sendiri atau target lawan tapi melibatkan self
            auto it = find(activeEffects.begin(), activeEffects.end(), eff);
            if(it != activeEffects.end()){
                Effect* eff = *it;
                eff->setRemainingDuration(eff->getDuration());
            }else{
                Effect* clone = Factory::cloneEffect(eff);
                addEffect(clone); 
                if(eff->getDoubleTarget()) clone->apply(this, &target);
                else clone->apply(this);
            }
        }
    }
}

void Character::addEquipment(shared_ptr<Item> item) {
    // if (flag == 1) {
    //     if (auto weapon = dynamic_pointer_cast<Weapon>(item)) {
    //         inventory.equipWeapon(weapon);
    //     } else if (auto armor = dynamic_pointer_cast<Armor>(item)) {
    //         inventory.equipArmor(armor);
    //     } else if (auto pendant = dynamic_pointer_cast<Pendant>(item)) {
    //         inventory.equipPendant(pendant);
    //     }
    // }
    
    for (Effect* eff : item->getEffects()) {
        if (eff) {
            Effect* effect = Factory::cloneEffect(eff);
            effect->setDuration(MAX_BATTLE_TURN);
            addEffect(effect);
        }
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
            // TO DO: change from factory
            Effect* effect = Factory::cloneEffect(eff);
            effect->setDuration(MAX_BATTLE_TURN);
            addEffect(effect);
        }
    }
}

void Character::learnSkillPath(int idx, bool cheat) {
    if(skillPaths[idx]->getAdvancedSkills().front()->getMasteryCost() > mastery && !cheat){
        cout << "You have insufficient mastery!" << endl; //bisa exception;
        return;
    }
    if(!cheat) setMastery(getMastery()-skillPaths[idx]->getAdvancedSkills().front()->getMasteryCost());
    Skill* newSkill = skillPaths[idx]->learn();
    // if(skillPaths[idx]->getAdvancedSkills().empty()) removeBaseSkill(skillPaths[idx]);
    addSkill(newSkill);
    cout << "Well done, hero! You have mastered the skill of " << newSkill->getSkillName() << "." << endl;
}

Inventory& Character::getInventory() {
    return inventory;
}

string Character::getBaseSkill(){
    return "";
}

void Character::showProfile(){
    cout << "===================[    Profile    ]====================" << endl;
    cout << "Name          :  " << name << endl;
    cout << "Level         :  " << level << endl;
    cout << "Type          :  " << type << endl;
    cout << "Exp           :  " << exp << endl;
    cout << "Mastery       :  " << mastery << endl;
    cout << "Gold          :  " << gold << endl;
    cout << "Skills        :  ";
    int cnt = 0;
    int size = skills.size();
    for (Skill* skill : skills) {
        if(skill == nullptr) continue;
        cout << skill->getSkillName();
        cnt++;
        if (cnt < size) {
            cout << ", ";
        } else {
            cout << endl;
        }
    }
    inventory.printEquipped();

    cout << "Note: use and remove equipment through Backpack menu." << endl;
}

void Character::showSkillPathTree() const {
    for (const auto& path : skillPaths) {
        std::cout << "Skill Path: " << path->getBaseSkill() << "\n";

        std::queue<Skill*> q = path->getAdvancedSkills();
        int count = q.size();

        for (int i = 0; i < count; ++i) {
            Skill* skill = q.front();
            q.pop();
            std::string prefix = (i == count - 1) ? "└── " : "├── ";
            if(skill != nullptr) std::cout << prefix << skill->getSkillName() << "\n";
        }
        std::cout << std::endl;
    }
}