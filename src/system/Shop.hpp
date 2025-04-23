#pragma once
#include "Items.hpp"
#include "Character.hpp"
#include "Inventory.hpp"
#include "Weapon.hpp"
#include <vector>
#include <map>
#include <random>
#include <memory>
#include <iostream>
using namespace std;

class Shop {
private:
    vector<shared_ptr<Items>> items;

public:
    void restock() {
        items.clear();
        // Simulasi restock item (dummy)
        for (int i = 0; i < 10; ++i) {
            items.push_back(make_shared<Weapon>("W" + to_string(i), "Sword" + to_string(i), "Common", 1, 100, 10));
        }
    }

    void printShopItems() {
        cout << "=== Shop Items ===\n";
        for (auto& item : items) {
            cout << item->getName() << " | " << item->getRarity() << " | Price: " << item->getPrice() << "\n";
        }
    }

    bool sellToPlayer(Character& player, int index) {
        if (index < 0 || index >= items.size()) return false;
        auto item = items[index];
        if (player.spendGold(item->getPrice())) {
            player.getInventory() + item;
            items.erase(items.begin() + index);
            return true;
        }
        return false;
    }
};
