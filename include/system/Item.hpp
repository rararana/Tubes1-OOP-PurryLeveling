#ifndef ITEM_HPP
#define ITEM_HPP

#include <string>
#include <vector>
#include <memory>
#include "Effect.hpp"

class Game;

using namespace std;

enum class Rarity {
    Common,
    Uncommon,
    Rare,
    Epic,
    Legendary,
    Mythic
};

enum class ItemType {
    Weapon,
    Armor,
    Potion,
    Pendant
};

/* TO DO */
// 1. scaled getEffects()
// 2. cctor, assignment operator, destructor
// 3. constructor exception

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
};

class Weapon : public Item {
    public:
        Weapon(string _id);
        ItemType getType() const;
};

class Potion : public Item {
    public:
        Potion(string _id);
        ItemType getType() const;
}; 

class Pendant : public Item {
    public:
        Pendant(string _id);
        ItemType getType() const;
};

class Armor : public Item {
    private:
        string armorType;
    public:
        Armor(string _id);
        ItemType getType() const;
        void setArmorType(string& _armorType);
        string getArmorType();
};

#endif // !ITEM_HPP