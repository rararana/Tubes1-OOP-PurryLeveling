#include "Item.hpp"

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
    }
}

/* Item Implementation */

Item::Item(string _id, string _name, int _baseStat, int basePrice)
    : id(_id), name(_name), baseStat(_baseStat), basePrice(_baseStat), rarity(Rarity::Common) {}

void Item::setRarity(Rarity _rarity) {
    rarity = _rarity;
}

void Item::setEffect(const Effect effect) {
    effects.push_back(effect);
}

int Item::getStat() const {
    return baseStat * rarityStatFactor(rarity);
}

int Item::getPrice() const {
    return basePrice * rarityPriceFactor(rarity);
}

/* Weapon Implementation */

Weapon::Weapon(string _id, string  _name, int _baseStat, int _basePrice)
    : Item(_id, _name, _baseStat, _basePrice) {}

ItemType Weapon::getType() const { return ItemType::Weapon; }

/* Potion Implementation */

Potion::Potion(string _id, string  _name, int _baseStat, int _basePrice)
    : Potion(_id, _name, _baseStat, _basePrice) {}

ItemType Potion::getType() const { return ItemType::Potion; }

/* Pendant Implementation */

Pendant::Pendant(string _id, string  _name, int _baseStat, int _basePrice)
    : Pendant(_id, _name, _baseStat, _basePrice) {}

ItemType Pendant::getType() const { return ItemType::Pendant; }

/* Armor Implementation */

Armor::Armor(string _id, string  _name, int _baseStat, int _basePrice)
    : Armor(_id, _name, _baseStat, _basePrice) {
        armorType = "Body"; // default is body
    }

ItemType Armor::getType() const { return ItemType::Armor; }

void Armor::setArmorType(string& _armorType) {
    armorType = _armorType;
}