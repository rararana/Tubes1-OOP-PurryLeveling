#ifndef ITEM_HPP
#define ITEM_HPP

#include <string>
#include <vector>
#include "Effect.hpp"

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

class Item {
    protected:
        const string id;
        const string name;
        Rarity rarity;
        int baseStat;
        int basePrice;
        vector<Effect> effects;
    public:
        Item(string _id, string _name, int _baseStat, int basePrice);
        // TO DO: cctor, assignment operator
        virtual ~Item();
        virtual ItemType getType() const = 0;
        void setRarity(Rarity _rarity);
        void setEffect(const Effect effect);
        int getStat() const; // get scaled stat based on rarity
        int getPrice() const; // get scaled price based on rarity
        vector<Effect> getEffects() const;
};

class Weapon : public Item {
    public:
        Weapon(string _id, string  _name, int _baseStat, int _basePrice);
        ItemType getType() const;
};

class Potion : public Item {
    public:
        Potion(string _id, string  _name, int _baseStat, int _basePrice);
        ItemType getType() const;
}; 

class Pendant : public Item {
    public:
        Pendant(string _id, string  _name, int _baseStat, int _basePrice);
        ItemType getType() const;
};

class Armor : public Item {
    private:
        string armorType;
    public:
        Armor(string _id, string  _name, int _baseStat, int _basePrice);
        ItemType getType() const;
        void setArmorType(string& _armorType);
};

#endif // !ITEM_HPP