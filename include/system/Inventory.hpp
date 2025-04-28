#include <vector>
#include <map>
#include <memory>
#include <string>
#include <iostream>
#include <stdexcept>
#include "Item.hpp"

const int BACKPACK_ROWS = 8;
const int BACKPACK_COLS = 4;
const int MAX_STACK = 64;

using ItemPtr = std::shared_ptr<Item>;
using BackpackSlot = std::tuple<ItemPtr, int, int, int>; // <item, stack, row, col>

// Custom Exception
class InventoryFullException : public std::runtime_error {
public:
    InventoryFullException() : std::runtime_error("Backpack is full!") {}
};

class ItemNotFoundException : public std::runtime_error {
public:
    ItemNotFoundException() : std::runtime_error("Item not found in Inventory!") {}
};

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

    bool addItem(std::shared_ptr<Item> item);
    void useItem(const std::string& itemId);
    void printBackpack() const;
    void printEquipped() const;

    void equipWeapon(std::shared_ptr<Weapon> weapon);
    void equipArmor(std::shared_ptr<Armor> armor);
    void equipPendant(std::shared_ptr<Pendant> pendant);

    vector<pair<bool, string>> getInfoEquipped();

    vector<std::vector<BackpackSlot>> getBackpack() const;

    // Operator Overloading
    Inventory& operator+(const std::shared_ptr<Item>& item); // Inventory + Item
    bool operator==(const Inventory& other) const;           // Inventory == Inventory

    // Generic function untuk mencari Item
    template<typename T>
    T findItem(const std::string& id) const;

    void insertItemAt(std::shared_ptr<Item> item, int amount, int row, int col);
    bool isValidSlot(int row, int col) const;
};