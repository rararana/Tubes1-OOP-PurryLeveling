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
        vector<Effect*> effects;
    public:
        Item(string _id);
        virtual ~Item();
        static float rarityStatFactor(Rarity rarity);
        virtual ItemType getType() const = 0;
        void setRarity(Rarity _rarity);
        string getId() const;
        int getStat() const; // get scaled stat based on rarity
        int getPrice() const; // get scaled price based on rarity
        const vector<Effect*>& getEffects() const;
        string getName() const;
        Rarity getRarity() const { return rarity; }
        
        // Operator Overloading untuk ==
        bool operator==(const Item& other) const {
            return id == other.id && rarity == other.rarity; // Item dianggap sama kalau id n rarity sama 
                    }
        static string getId(const string& itemName);
        bool toTarget();
};

// Turunan Item
class Weapon : public Item {
public:
    Weapon(string _id);
    ~Weapon();
    ItemType getType() const override;
};

class Potion : public Item {
public:
    Potion(string _id);
    ~Potion();
    ItemType getType() const override;
};

class Pendant : public Item {
public:
    Pendant(string _id);
    ~Pendant();
    ItemType getType() const override;
};

class Armor : public Item {
private:
    string armorType;
public:
    Armor(string _id);
    ~Armor();
    ItemType getType() const override;
    void setArmorType(const std::string _armorType);
    string getArmorType();
};

#endif // !ITEM_HPP