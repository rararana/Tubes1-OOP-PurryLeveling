#include <vector>
#include <map>
#include <memory>
#include <string>
#include <iostream>
#include <utility>
#include "Item.hpp"
#include "InventoryException.hpp"

#pragma once

#define BACKPACK_ROWS 8
#define BACKPACK_COLS 4
#define MAX_STACK 64

using ItemPtr = std::shared_ptr<Item>;
using BackpackSlot = std::tuple<ItemPtr, int, int, int>; // <item, stack, row, col>

class Inventory {
private:
    std::vector<std::vector<BackpackSlot>> backpack;
    std::map<std::string, ItemPtr> quickAccessItems; // Using map

    std::shared_ptr<Weapon> equippedWeapon;
    std::shared_ptr<Armor> equippedArmorHead;
    std::shared_ptr<Armor> equippedArmorBody;
    std::shared_ptr<Armor> equippedArmorLegs;
    std::shared_ptr<Pendant> equippedPendant;

public:
    Inventory();

    bool hasItem(const BackpackSlot& slot) const;
    string getItemId(const BackpackSlot& slot) const;
    string getItemName(const BackpackSlot& slot) const;
    int getItemCount(const BackpackSlot& slot) const;
    int getItemCount(const string& idItem);

    bool addItem(std::shared_ptr<Item> item, int qty);
    void useItem(const std::string& itemId);
    int countPotion() const;
    void printBackpack() const;
    void printEquipped() const;
    void menuEquipment();

    void equipWeapon(std::shared_ptr<Weapon> weapon);
    void equipArmor(std::shared_ptr<Armor> armor, string type);
    void equipPendant(std::shared_ptr<Pendant> pendant);

    vector<tuple<bool, string, string>> getInfoEquipped() const;
    vector<std::vector<BackpackSlot>> getBackpack() const;

    // Operator Overloading
    Inventory& operator+=(std::shared_ptr<Item> item);
    Inventory operator+(std::shared_ptr<Item> item) const;
    bool operator==(const Inventory& other) const;           // Inventory == Inventory

    void insertItemAt(std::shared_ptr<Item> item, int amount, int row, int col);
    bool isValidSlot(int row, int col) const;
    void showItems() const;
    void removeItem(string itemId, int quantity);
    bool isPotion() const;
    void showPotion() const;
    vector<shared_ptr<Item>> getEquipped() const;

    void setArmorHead(std::shared_ptr<Armor> item);
    void setArmorBody(std::shared_ptr<Armor> item);
    void setArmorFoot(std::shared_ptr<Armor> item);
    void setPendant(std::shared_ptr<Pendant> item);
    void setWeapon(std::shared_ptr<Weapon> item);

    template<typename T>
    T findItem(const std::string& id) const;

    void useEquipmentOption();
    void handleEquip(string type, ItemType typeChosen, shared_ptr<Item> item);
    shared_ptr<Item> getItemFromBackpack(int row, int col);
    int slotFilled();
    void removeEquipmentOption();
    void handleRemoveEquipped(string type);
    pair<int,int> getRowCol(string id);
};

// Template Generic untuk mencari item
template<typename T>
T Inventory::findItem(const std::string& id) const {
    for (const auto& row : backpack) {
        for (const auto& slot : row) {
            if (std::get<0>(slot) && std::get<0>(slot)->getId() == id) {
                return std::dynamic_pointer_cast<typename T::element_type>(std::get<0>(slot));
            }
        }
    }
    throw ItemNotFoundException();
}