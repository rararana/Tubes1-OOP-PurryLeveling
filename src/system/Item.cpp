#include "Item.hpp"
#include "Game.hpp"

using namespace std;

float Item::rarityStatFactor(Rarity rarity) {
    switch (rarity) {
        case Rarity::Common     : return 1.0f;
        case Rarity::Uncommon   : return 1.2f;
        case Rarity::Rare       : return 1.5f;
        case Rarity::Epic       : return 2.0f;
        case Rarity::Legendary  : return 3.0f;
        case Rarity::Mythic     : return 6.0f;
        default                 : return 1.0f;
    }
}

static int rarityPriceFactor(Rarity rarity) {
    switch (rarity) {
        case Rarity::Common     : return 1;
        case Rarity::Uncommon   : return 2;
        case Rarity::Rare       : return 5;
        case Rarity::Epic       : return 10;
        case Rarity::Legendary  : return 20;
        case Rarity::Mythic     : return 50;
        default                 : return 1;
    }
}

/* Item Implementation */

Item::Item(string _id) : id(_id) {
    auto& itemMap = Game::getItemsConfig();
    auto itemIt = itemMap.find(_id);
    if (itemIt != itemMap.end()) {
        ItemsConfig info = itemIt->second;
        name = info.getName();
        baseStat = info.getBaseStat();
        rarity = info.getRarity();
        for (string effectName : info.getEffectName()) {
            Effect* effect = Factory::cloneEffect(Game::getEffectsConfig(effectName));
            effect->setRarity(rarityStatFactor(rarity));
            effects.push_back(effect);
        }
    
        auto shopMap = Game::getShopConfig();
        auto shopIt = shopMap.find(info.getName());
        if (shopIt != shopMap.end()) {
            basePrice = shopIt->second.getBasePrice();
        } else {
            basePrice = 0;
        }
    }
}

Item::~Item(){
    for(auto eff : effects) {
        delete eff;
    }
}

int Item::getStat() const {
    return baseStat * rarityStatFactor(rarity);
}

int Item::getPrice() const {
    return basePrice * rarityPriceFactor(rarity);
}

string Item::getId() const {
    return id;
}

string Item::getId(const string& itemName) {
    auto& itemMap = Game::getItemsConfig();
    for (const auto& [id, info] : itemMap) {
        if (info.getName() == itemName) {
            return id;
        }
    }
    return "";
}

string Item::getName() const {
    return name;
}

const vector<Effect*>& Item::getEffects() const{
    return effects;
}

void Item::setRarity(Rarity _rarity){
    rarity = _rarity;
}

bool Item::toTarget(){
    for(auto effect : effects){
        if (!effect->getTarget()){
            return true;
        }
    }
    return false;
}
/* Weapon Implementation */

Weapon::Weapon(string _id) : Item(_id) {}
Weapon::~Weapon() {Item::~Item();}
ItemType Weapon::getType() const { return ItemType::Weapon; }

/* Potion Implementation */

Potion::Potion(string _id) : Item(_id) {}
Potion::~Potion() {Item::~Item();}
ItemType Potion::getType() const { return ItemType::Potion; }

/* Pendant Implementation */

Pendant::Pendant(string _id) : Item(_id) {}
Pendant::~Pendant() {Item::~Item();}
ItemType Pendant::getType() const { return ItemType::Pendant; }

/* Armor Implementation */

Armor::Armor(string _id) : Item(_id) {
        armorType = "Body"; // default is body
    }
Armor::~Armor() {Item::~Item();}
ItemType Armor::getType() const { return ItemType::Armor; }

void Armor::setArmorType(const std::string _armorType) {
    armorType = _armorType;
}

string Armor::getArmorType() {
    return armorType;
}