#pragma once
#include "Items.hpp"
#include <iostream>
using namespace std;

class Weapon : public Items {
    int damage;

public:
    Weapon(string id, string name, string rarity, int level, int price, int damage)
        : Items(id, name, rarity, level, price), damage(damage) {}

    string getType() const override { return "Weapon"; }

    void use() const override {
        cout << "Swinging " << name << " with damage " << damage << "\n";
    }
};
