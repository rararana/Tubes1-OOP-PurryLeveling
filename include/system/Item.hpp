#ifndef ITEM_HPP
#define ITEM_HPP

#include <vector>
#include <string>
#include <memory>
#include "Effect.hpp"

using namespace std;

enum class ItemType { 
    Armor, 
    Weapon, 
    Potion, 
    Pendant 
};
enum class Rarity { 
    Common, 
    Uncommon, 
    Rare, 
    Epic, 
    Legendary, 
    Mythic 
};

class Item {
protected:
    string id;
    string name;
    int baseStat;
    int basePrice;
    Rarity rarity;
    vector<shared_ptr<Effect>> effects;

public:
    Item(string _id);
    virtual ~Item() = default;

    virtual ItemType getType() const = 0;
    
    int getStat() const;
    int getPrice() const;
    int getPriceFromItemName(string itemName) const;
    string getId() const;
    static string getId(const string& itemName);
    string getName() const;
    Rarity getRarity() const { return rarity; }

    // Operator Overloading untuk ==
    bool operator==(const Item& other) const {
        return id == other.id; // Item dianggap sama kalau id sama
    }
};

// Turunan Item
class Weapon : public Item {
public:
    Weapon(string _id);
    ItemType getType() const override;
};

class Potion : public Item {
public:
    Potion(string _id);
    ItemType getType() const override;
};

class Pendant : public Item {
public:
    Pendant(string _id);
    ItemType getType() const override;
};

class Armor : public Item {
private:
    string armorType;
public:
    Armor(string _id);
    ItemType getType() const override;
    void setArmorType(string& _armorType);
    string getArmorType();
};

#endif // !ITEM_HPP