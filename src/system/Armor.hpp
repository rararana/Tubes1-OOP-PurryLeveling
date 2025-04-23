// Armor.hpp
#pragma once
#include "Items.hpp"

enum ArmorType { HEAD, BODY, LEG };

class Armor : public Items {
private:
    ArmorType type;

public:
    Armor(std::string id, std::string name, char rarity, int baseStat, ArmorType type);
    void use() const override;
    ArmorType getArmorType() const;
};