#include "Config.hpp"

/* Implementasi ItemsConfig */

ItemsConfig::ItemsConfig(string _id, string _name, ItemType _type, Rarity _rarity, int _baseStat)
    : id(_id), name(_name), type(_type), rarity(_rarity), baseStat(_baseStat) {}

void ItemsConfig::addEffect(string eff) {
    effectsName.push_back(eff);
}
string ItemsConfig::getId() const {
    return id;
}
string ItemsConfig::getName() const {
    return name;
}
ItemType ItemsConfig::getType() const {
    return type;
}
Rarity ItemsConfig::getRarity() const {
    return rarity;
}
int ItemsConfig::getBaseStat() const {
    return baseStat;
}
vector<string>& ItemsConfig::getEffectName() {
    return effectsName;
}

/* Implementasi ShopConfig */
ShopConfig::ShopConfig(): itemName("noname"), rarity(Rarity::Common), basePrice(0) {}
ShopConfig::ShopConfig(string _itemName, Rarity _rarity, int _basePrice, int _stock)
    : itemName(_itemName), rarity(_rarity), basePrice(_basePrice), stock(_stock) {}
string ShopConfig::getItemName() const {
    return itemName;
}
Rarity ShopConfig::getRarity() const {
    return rarity;
}
int ShopConfig::getBasePrice() const {
    return basePrice;
}
int ShopConfig::getStock() const {
    return stock;
}
void ShopConfig::addStock(int add) {
    stock += add;
}
void ShopConfig::setStock(int _stock) {
    stock = _stock;
}
void ShopConfig::minusStock(int min) {
    stock -= min;
}

SecretCodeConfig::SecretCodeConfig(int _code, bool _claimed) : code(_code), claimed(_claimed) {}
SecretCodeConfig::SecretCodeConfig() : code(0), claimed(false) {}
int SecretCodeConfig::getCode() const { 
    return code; 
}
bool SecretCodeConfig::isClaimed() const { 
    return claimed; 
}
void SecretCodeConfig::setClaimed(bool status) { 
    claimed = status; 
}
