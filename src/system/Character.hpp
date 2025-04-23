#pragma once
#include "Inventory.hpp"
#include "Items.hpp"
#include <string>
#include <memory>

class Character {
protected:
    std::string name;
    int level;
    int gold;
    Inventory<Items> inventory;

public:
    Character(std::string name) : name(name), level(1), gold(1000) {}

    virtual void useItem(const std::shared_ptr<Items>& item) {
        item->use();
    }

    Inventory<Items>& getInventory() { return inventory; }

    void earnGold(int amount) { gold += amount; }
    bool spendGold(int amount) {
        if (gold < amount) return false;
        gold -= amount;
        return true;
    }
    int getGold() const { return gold; }
    virtual ~Character() = default;

};
// #include "Inventory.hpp"
// #include "Items.hpp"
// #include <string>
// #include <memory>

// class Character {
//     protected:
//         std::string name;
//         int level;
//         int gold;
//         Inventory<Items> inventory;
    
//     public:
//         Character(std::string name) : name(name), level(1), gold(1000) {}
    
//         virtual void useItem(const std::shared_ptr<Items>& item) {
//             item->use();
//         }
    
//         Inventory<Items>& getInventory() { return inventory; }
    
//         void earnGold(int amount) { gold += amount; }
//         bool spendGold(int amount) {
//             if (gold < amount) return false;
//             gold -= amount;
//             return true;
//         }
    
//         int getGold() const { return gold; }
    
//         virtual ~Character() = default;
//     };
    
//     int getGold() const { 
//         return gold; 
//     }

//     virtual ~Character() = default;
// };
