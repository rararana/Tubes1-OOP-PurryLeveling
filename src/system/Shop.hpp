#pragma once
#include <vector>
#include <map>
#include <memory>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include "Items.hpp"
#include "Character.hpp"
#include "Inventory.hpp"
#include "Weapon.hpp"
#include "Armor.hpp"
#include "Potion.hpp"
#include "Pendant.hpp"

class Shop {
private:
    std::vector<std::shared_ptr<Items>> items;

public:
    // === RESTOCK ===
    void restock(const std::string& filename = "shop.txt") {
        items.clear();

        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Gagal membuka file shop: " << filename << "\n";
            return;
        }

        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;

            std::stringstream ss(line);
            std::string name, rarity;
            int price, stock;
            ss >> name >> rarity >> price >> stock;

            for (int i = 0; i < stock; ++i) {
                std::shared_ptr<Items> item;

                if (name.find("Sword") != std::string::npos || name.find("Excalibur") != std::string::npos) {
                    item = std::make_shared<Weapon>(name.substr(0,3), name, rarity[0], price);
                } else if (name.find("Potion") != std::string::npos) {
                    item = std::make_shared<Potion>(name.substr(0,3), name, rarity[0], price);
                } else if (name.find("Pendant") != std::string::npos) {
                    item = std::make_shared<Pendant>(name.substr(0,3), name, rarity[0], price);
                } else if (name.find("Armor") != std::string::npos) {
                    ArmorType type = BODY;
                    if (name.find("Head") != std::string::npos) type = HEAD;
                    else if (name.find("Leg") != std::string::npos) type = LEG;
                    item = std::make_shared<Armor>(name.substr(0,3), name, rarity[0], price, type);
                }

                if (item) items.push_back(item);
            }
        }

        file.close();
    }

    // === DISPLAY SHOP CONTENT ===
    void displayItems() const {
        std::cout << "\n=== Shop Items ===\n";
        for (size_t i = 0; i < items.size(); ++i) {
            std::cout << i << ". " << items[i]->getName() 
                      << " | Rarity: " << items[i]->getRarity() 
                      << " | Price: " << items[i]->getPrice() << "\n";
        }
    }

    // === PLAYER BUYS FROM SHOP ===
    bool sellToPlayer(int index, Character& player) {
        if (index < 0 || index >= static_cast<int>(items.size())) {
            std::cerr << "Index invalid\n";
            return false;
        }

        std::shared_ptr<Items> item = items[index];
        if (player.spendGold(item->getPrice())) {
            player.getInventory() + item;
            std::cout << "Membeli " << item->getName() << " seharga " << item->getPrice() << "\n";
            items.erase(items.begin() + index);
            return true;
        } else {
            std::cout << "Gold tidak cukup!\n";
            return false;
        }
    }

    // === PLAYER MENJUAL ITEM KE SHOP ===
    void buyFromPlayer(std::shared_ptr<Items> item, Character& player) {
        int sellPrice = item->getPrice() * 70 / 100;
        player.earnGold(sellPrice);
        items.push_back(item);
        std::cout << "Menjual " << item->getName() << " seharga " << sellPrice << "\n";
    }

    // === GROUP ITEMS BY TYPE ===
    void groupItemsByType() {
        std::map<std::string, std::vector<std::shared_ptr<Items>>> groupedItems;
        for (const auto& item : items) {
            groupedItems[item->getType()].push_back(item);
        }

        std::cout << "\n=== Grouped Items ===\n";
        for (const auto& pair : groupedItems) {
            std::cout << "Type: " << pair.first << "\n";
            for (const auto& item : pair.second) {
                std::cout << " - " << item->getName() << "\n";
            }
        }
    }
};
