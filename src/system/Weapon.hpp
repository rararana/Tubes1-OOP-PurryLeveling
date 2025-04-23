#include "Items.hpp"
#include <iostream>

class Weapon : public Items {
    int damage;

public:
    Weapon(std::string id, std::string name, std::string rarity, int level, int price, int damage)
        : Items(id, name, rarity, level, price), damage(damage) {}

    std::string getType() const override { return "Weapon"; }

    void use() const override {
        std::cout << "Swinging " << name << " with damage " << damage << "\n";
    }
};
