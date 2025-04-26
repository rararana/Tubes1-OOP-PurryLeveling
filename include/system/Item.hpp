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
        const string id;
        string name;
        Rarity rarity;
        int baseStat;
        int basePrice;
        vector<shared_ptr<Effect>> effects;
    public:
        Item(string _id);
        virtual ItemType getType() const = 0;
        void setRarity(Rarity _rarity);
        int getStat() const; // get scaled stat based on rarity
        int getPrice() const; // get scaled price based on rarity
        vector<shared_ptr<Effect>>& getEffects() const;
        static shared_ptr<Item> createItem(const string& id);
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