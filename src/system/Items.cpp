#include "Items.hpp"

Items::Items(std::string id, std::string name, std::string rarity, int baseStat, int level)
    : id(id), name(name), rarity(rarity), baseStat(baseStat), level(level) {
    // Hitung price berdasarkan rarity
    int rarityFactor = 1;
    if (rarity == "D") rarityFactor = 2;
    else if (rarity == "C") rarityFactor = 5;
    else if (rarity == "B") rarityFactor = 10;
    else if (rarity == "A") rarityFactor = 20;
    else if (rarity == "S") rarityFactor = 50;
    price = baseStat * rarityFactor;
}

bool Items::operator==(const Items& other) const {
    return id == other.id && level == other.level && rarity == other.rarity;
}

std::string Items::getID() const { return id; }
std::string Items::getName() const { return name; }
std::string Items::getRarity() const { return rarity; }
int Items::getBaseStat() const { return baseStat; }
int Items::getLevel() const { return level; }
int Items::getPrice() const { return price; }
