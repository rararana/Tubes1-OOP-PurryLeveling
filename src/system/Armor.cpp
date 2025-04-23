#pragma once
#include "Items.hpp"

enum ArmorType { HEAD, BODY, LEG };

class Armor : public Items {
private:
    ArmorType type;

public:
    Armor(std::string id, std::string name, std::string rarity, int baseStat, ArmorType type, int level = 0);

    void use() const override;
    ArmorType getArmorType() const;
    std::string getType() const override { return "Armor"; }
};
