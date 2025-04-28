#include "Item.hpp"
#include "Game.hpp"

using namespace std;

static float rarityStatFactor(Rarity rarity) {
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

shared_ptr<Item> Item::createItem(const string& id) {
    auto& itemMap = Game::getItemsConfig();
    auto item = itemMap.find(id);
    if (item != itemMap.end()) {
        ItemType type = item->second.getType();
        switch (type) {
            case ItemType::Armor    : return make_shared<Armor>();
            case ItemType::Pendant  : return make_shared<Pendant>();
            case ItemType::Potion   : return make_shared<Potion>();
            case ItemType::Weapon   : return make_shared<Weapon>();
            default                 : return nullptr;
        }
        
    }
    return nullptr;
}

/* Item Implementation */

Item::Item(string _id) {
    auto& itemMap = Game::getItemsConfig();
    auto itemIt = itemMap.find(_id);
    if (itemIt != itemMap.end()) {
        ItemsConfig info = itemIt->second;
        name = info.getName();
        baseStat = info.getBaseStat();
        rarity = info.getRarity();
        for (string effectName : info.getEffectName()) {
            effects.push_back(Game::getEffectsConfig(effectName));
        }
    
        auto& shopMap = Game::getShopConfig();
        auto shopIt = shopMap.find(info.getName());
        if (shopIt != shopMap.end()) {
            basePrice = shopIt->second.getBasePrice();
        } else {
            basePrice = 0;
        }
    }
}

int Item::getStat() const {
    return baseStat * rarityStatFactor(rarity);
}

int Item::getPrice() const {
    return basePrice * rarityPriceFactor(rarity);
}

int Item::getPriceFromItemName(string itemName) const {
    auto& itemMap = Game::getItemsConfig();
    auto itemIt = itemMap.find(itemName);
    if (itemIt != itemMap.end()) {
        auto& shopMap = Game::getShopConfig();
        auto shopIt = shopMap.find(itemName);
        if (shopIt != shopMap.end()) {
            return shopIt->second.getBasePrice();
        }
    }
    return 0;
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

/* Weapon Implementation */

Weapon::Weapon(string _id) : Item(_id) {}

ItemType Weapon::getType() const { return ItemType::Weapon; }

/* Potion Implementation */

Potion::Potion(string _id) : Item(_id) {}

ItemType Potion::getType() const { return ItemType::Potion; }

/* Pendant Implementation */

Pendant::Pendant(string _id) : Item(_id) {}

ItemType Pendant::getType() const { return ItemType::Pendant; }

/* Armor Implementation */

Armor::Armor(string _id) : Item(_id) {
        armorType = "Body"; // default is body
    }

ItemType Armor::getType() const { return ItemType::Armor; }

void Armor::setArmorType(string& _armorType) {
    armorType = _armorType;
}

string Armor::getArmorType() {
    return armorType;
}